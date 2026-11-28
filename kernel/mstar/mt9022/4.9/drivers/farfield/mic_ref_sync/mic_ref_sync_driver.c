#include <linux/version.h>
#if LINUX_VERSION_CODE > KERNEL_VERSION(4, 14, 53)
#define PI_BUILD
#endif

#include <linux/cdev.h>
#include <linux/circ_buf.h>
#include <linux/delay.h>
#include <linux/device.h>
#include <linux/fs.h>
#include <linux/io.h>
#include <linux/kdev_t.h>
#include <linux/kernel.h>
#include <linux/kthread.h>
#include <linux/ktime.h>
#include <linux/module.h>
#include <linux/of.h>
#include <linux/platform_device.h>
#include <linux/poll.h>
#include <linux/sched.h>
#include <linux/slab.h>
#include <linux/types.h>
#include <linux/uaccess.h>

#include "mic_ref_sync_driver.h"
#include "mhal_dmic.h"
#include "mhal_audio.h"

#if defined(CONFIG_IDME)
extern char *idme_get_config_name(void);
#define DTS_STRING_LENGTH 64
#endif

#define DRIVER_NAME "mic_ref_sync"

#define MIN_SAMPLE_POLL_RATE_MS 8
#define DEFAULT_SAMPLE_POLL_RATE_MS 32

// Each frame is 8ms.  The frame queue size need to be adjusted to account for
// latency between mic and ref and for read delay from user space.
#define FRAME_QUEUE_SIZE_BITS 6
#define FRAME_QUEUE_SIZE (1 << FRAME_QUEUE_SIZE_BITS)  // Must be power of 2
#define FRAME_QUEUE_SIZE_MASK (FRAME_QUEUE_SIZE - 1)

#define QUEUE_ID_MIC 0
#define QUEUE_ID_REF 1
#define QUEUE_COUNT 2

#define BYTES_PER_SAMPLE 2

#define REF_COPY_COUNT 6
#define FRAME_REF_COPY_SAMPLE_COUNT \
        (FRAME_REF_SAMPLE_COUNT / REF_COUNT * REF_COPY_COUNT)

enum MIC_SET_CMD {
  /* Capture */
  E_DMIC_SET_CHANNEL_MODE,
  E_DMIC_CAPTURE_SET_SAMPLE_RATE,
  E_DMIC_CAPTURE_SET_BUFFER_SIZE,
  E_DMIC_CAPTURE_SET_BIT_WIDTH,

  E_DMIC_CAPTURE_SET_DMIC_ENABLE,
  E_DMIC_CAPTURE_SET_DMIC_NUM,
  E_DMIC_CAPTURE_SET_DMIC_REF_NUM,
  E_DMIC_CAPTURE_SET_DMIC_HPF_SWITCH,
  E_DMIC_CAPTURE_SET_DMIC_HPF_CONFIG,
  E_DMIC_CAPTURE_SET_DMIC_SINE_GEN,
  E_DMIC_CAPTURE_SET_DMIC_GAIN,
};

struct frame_queue {
  int head;
  int tail;
  struct mic_ref_frame *frames;
};

struct sample_queue {
  int head;
  int tail;
  size_t samples_per_frame;
  int fill_offset;
};

struct device_data {
  struct frame_queue fq;
  struct sample_queue sq[QUEUE_COUNT];

  wait_queue_head_t w_queue;
  uint8_t status;
  uint8_t current_sequence;

  struct device *dev;
  struct cdev cdev;
  int registered;
  int dev_number;
  struct class *dev_class;
  int dev_created;

  int poll_rate_ms;
  int ref_mode;
  struct task_struct *read_sample_task;

  int debug_mode_on;
  uint16_t ref_debug_count;
  uint16_t mic_debug_count;
  uint32_t last_ref_poll_jiffies;
  uint32_t last_mic_poll_jiffies;
  uint16_t ref_copy[FRAME_REF_COPY_SAMPLE_COUNT];
};

static struct device_data *dev_data = NULL;

// Push samples into the specified queue.
// Returns number of available frames on success
// Returns -EINVAL if parameters are bad
// Returns -ENOMEM if there is an overflow
static inline int device_push_samples(unsigned int queue_id,
                                      int (*get_samples)(uint16_t *buffer,
                                                         size_t sample_count),
                                      size_t sample_count) {
  struct sample_queue *sq;
  volatile uint32_t head;
  volatile uint32_t tail;
  volatile uint32_t frames_available;

  if (queue_id >= QUEUE_COUNT) {
    pr_err(DRIVER_NAME
           ":"
           "Invalid queue id: %d\n",
           queue_id);
    return -EINVAL;
  }

  if (!get_samples) {
    pr_err(DRIVER_NAME
           ":"
           "Invalid paramter!\n");
    return -EINVAL;
  }

  sq = &dev_data->sq[queue_id];
  head = sq->head;
  tail = READ_ONCE(sq->tail);
  frames_available = CIRC_CNT(head, tail, FRAME_QUEUE_SIZE);

  while (sample_count) {
    int samples_copied;
    struct mic_ref_frame *f = &dev_data->fq.frames[head];
    uint32_t chunk = sample_count;

    if (frames_available >= FRAME_QUEUE_SIZE) {
      pr_err(DRIVER_NAME
             ":"
             "queue overflow!\n");
      return -ENOMEM;
    }

    // Check head pointer rollover
    if (sq->fill_offset + chunk > sq->samples_per_frame) {
      chunk = sq->samples_per_frame - sq->fill_offset;
    }

    if (queue_id == QUEUE_ID_MIC) {
      samples_copied = get_samples(&f->mic[sq->fill_offset], chunk);
      f->mic_time_us = jiffies_to_usecs(jiffies);
      if (samples_copied < 0) {
        return samples_copied;
      }
    } else {
      samples_copied = get_samples(&f->ref[sq->fill_offset], chunk);
      f->ref_time_us = jiffies_to_usecs(jiffies);
      if (samples_copied < 0) {
        return samples_copied;
      }
    }

    // Something bad happened.
    if (samples_copied < 0) return samples_copied;

    // We did not copy anything for some reason.  May not be fatal.
    if (!samples_copied) break;

    sample_count -= samples_copied;
    sq->fill_offset =
        (sq->fill_offset + samples_copied) % sq->samples_per_frame;

    if (sq->fill_offset == 0) {
      // Only move to the next frame if we filled to current one completely.
      ++frames_available;

      // Mark mic / ref frame completion.
      f->flags |= (queue_id == QUEUE_ID_MIC) ? 0x01 : 0x02;
      if (f->flags & 0x3 == 0x3) {
        // This frame now has both mic and ref samples.  Set the sequence and
        // status.
        f->sequence = dev_data->current_sequence++;
        f->status = MR_STATUS_NORMAL;
        // Reset the flags for the next time this frame is reused.
        f->flags = 0;
      }
      head = (head + 1) & FRAME_QUEUE_SIZE_MASK;
    }
  }

  // Update the queue
  smp_store_release(&sq->head, head);
  tail = READ_ONCE(sq->tail);
  frames_available = CIRC_CNT(head, tail, FRAME_QUEUE_SIZE);
  return frames_available;
}

// Returns the number of samples based on the elapsed jiffies.
static int jiffies_to_samples(uint32_t jiffies_delta, int sample_rate,
                              size_t channel_count) {
  uint64_t ms = jiffies_to_msecs(jiffies_delta);
  uint64_t sample_count = channel_count * ms * sample_rate / 1000;
  if (sample_count & 0xFFFFFFFF00000000ull) {
    return -1;
  }
  return (int)sample_count;
}

static int adjust_sample_jiffies(uint32_t sample_count, int sample_rate,
                                 size_t channel_count, uint32_t *poll_jiffies) {
  uint32_t ms;

  // Sanity check.
  if (!sample_rate || !channel_count || !poll_jiffies) {
    return -1;
  }

  ms = 1000 * sample_count / channel_count / sample_rate;
  // Alignment check.
  if (sample_count != ms * channel_count * sample_rate / 1000) {
    return -1;
  }
  *poll_jiffies += msecs_to_jiffies(ms);
  return 0;
}

// Returns the total number of samples.  Should be a multiple of channel count *
// bytes per sample
static int get_mic_sample_count(void) {
  int sample_count = 0;
  if (dev_data->debug_mode_on) {
    uint32_t delta = jiffies - dev_data->last_mic_poll_jiffies;
    sample_count = jiffies_to_samples(delta, MIC_SAMPLE_RATE, MIC_COUNT);
  } else {
    int avail_bytes = 0;
    // Update DMA write pointer
    mic_capture_get_new_avail_bytes();
    // Get available bytes from DMA
    avail_bytes = mic_capture_get_total_avail_bytes();
    sample_count = avail_bytes / BYTES_PER_SAMPLE;
  }

  if (sample_count < 0) {
    return -1;
  }

  return sample_count;
}

// Copies the samples into the supplied buffer up to sample_count.
// Returns the actual number of samples copied.
static int get_mic_samples(uint16_t *buffer, size_t sample_count) {
  if (!buffer) return -1;
  if (!sample_count) return 0;

    int i = 0;
    int available = get_mic_sample_count();

    if (available <= 0) return available;

    if (available > sample_count) {
      available = sample_count;
    }

  if (dev_data->debug_mode_on) {
    if (adjust_sample_jiffies(available, MIC_SAMPLE_RATE, MIC_COUNT,
                              &dev_data->last_mic_poll_jiffies) < 0) {
      return -1;
    }

    for (i = 0; i < available; ++i) {
      buffer[i] = dev_data->mic_debug_count++;
    }
  } else {
    mic_capture_read((void *)buffer, available * BYTES_PER_SAMPLE);
  }

  return available;
}

// Returns the total number of samples.  Should be a multiple of channel count *
// bytes per sample
static int get_ref_sample_count(void) {
  int sample_count = 0;
  if (dev_data->debug_mode_on) {
    uint32_t delta = jiffies - dev_data->last_ref_poll_jiffies;
    sample_count = jiffies_to_samples(delta, REF_SAMPLE_RATE, REF_COUNT);
  } else {
    int avail_bytes = ref_capture_get_total_avail_bytes();
    sample_count = avail_bytes / BYTES_PER_SAMPLE;
    if (sample_count % REF_COPY_COUNT) {
      pr_err(DRIVER_NAME
             ":"
             "ref sample_count %d is not correct for %dch capture!\n",
             sample_count, REF_COPY_COUNT);
      return -1;
    }
    sample_count = sample_count / REF_COPY_COUNT * REF_COUNT;
  }

  if (sample_count < 0) {
    return -1;
  }

  return sample_count;
}

// Copies the samples into the supplied buffer up to sample_count.
// Returns the actual number of samples copied.
int get_ref_samples(uint16_t *buffer, size_t sample_count) {
  if (!buffer) return -1;
  if (!sample_count) return 0;

  size_t read_samples = 0;
  int i = 0;
  int j = 0;
  int available = get_ref_sample_count();
  if (available <= 0) return available;

  if (available > sample_count) {
    available = sample_count;
  }

  if (dev_data->debug_mode_on) {

    if (adjust_sample_jiffies(available, REF_SAMPLE_RATE, REF_COUNT,
                              &dev_data->last_ref_poll_jiffies) < 0) {
      return -1;
    }
    for (i = 0; i < available; ++i) {
      buffer[i] = dev_data->ref_debug_count++;
    }
  } else {
    // copy first REF_COUNT channels from REF_COPY_COUNT channels capture
    size_t copy = available / REF_COUNT * REF_COPY_COUNT * BYTES_PER_SAMPLE;
    size_t read = ref_capture_read((void *)dev_data->ref_copy, copy);
    read_samples = read / (REF_COPY_COUNT * BYTES_PER_SAMPLE);
    // Uplevel reads REF_COUNT channels while driver captures REF_COPY_COUNT channels
    if (dev_data->ref_mode == 0 || REF_COUNT + 2 > REF_COPY_COUNT) {
      // 2ch ref capture - Copy first 2 channels from REF_COPY_COUNT channel capture,
      // and append silence on the rest channels.
      for (i = 0; i < read_samples; i++) {
        for (j = 0; j < REF_COUNT; j++) {
          buffer[i * REF_COUNT + j] = dev_data->ref_copy[i * REF_COPY_COUNT + j];
          if (j >= 2) buffer[i * REF_COUNT + j] = 0;
        }
      }
    } else {
      // multi-channel ref - Copy channel#2 to channel#(REF_COUNT+2)
      // REF_COUNT + 2 cannot be greater than REF_COPY_COUNT
      for (i = 0; i < read_samples; i++) {
        for (j = 0; j < REF_COUNT; j++) {
          buffer[i * REF_COUNT + j] = dev_data->ref_copy[i * REF_COPY_COUNT + j + 2];
        }
      }
    }
  }
  return read_samples * REF_COUNT;
}

// Called periodically to collect mic and ref samples.
// Returns current status.
static uint8_t device_read_samples(void) {
  int ret = 0;
  int ref_frame_count = 0;
  int mic_frame_count = 0;
  int sample_count;
  uint8_t status = MR_STATUS_NORMAL;

  sample_count = get_mic_sample_count();
  /*
  pr_info(DRIVER_NAME
          ":"
          "mic sample count %d\n",
          sample_count);
  */
  if (sample_count < 0) {
    pr_err(DRIVER_NAME
           ":"
           "Cannot get mic sample count -- err: %d\n",
           sample_count);
    status |= MR_STATUS_MIC_SAMPLE_ERROR;
  } else if (sample_count) {
    ret = device_push_samples(QUEUE_ID_MIC, get_mic_samples, sample_count);
    if (ret < 0) {
      pr_err(DRIVER_NAME
             ":"
             "Cannot push mic samples -- err: %d\n",
             ret);
      status |= MR_STATUS_MIC_SAMPLE_ERROR;
    } else {
      mic_frame_count = ret;
    }
  } else {
    pr_warn(DRIVER_NAME
            ":"
            "Did not read any mic samples!\n");
  }

  sample_count = get_ref_sample_count();
  /*
  pr_info(DRIVER_NAME
         ":"
         "ref sample count %d\n",
         sample_count);
  */
  if (sample_count < 0) {
    pr_err(DRIVER_NAME
           ":"
           "Cannot get ref sample count -- err: %d\n",
           sample_count);
    status |= MR_STATUS_REF_SAMPLE_ERROR;
  } else if (sample_count) {
    ret = device_push_samples(QUEUE_ID_REF, get_ref_samples, sample_count);
    if (ret < 0) {
      pr_err(DRIVER_NAME
             ":"
             "Cannot push ref samples -- err: %d\n",
             ret);
      status |= MR_STATUS_REF_SAMPLE_ERROR;
    } else {
      ref_frame_count = ret;
    }
  } else {
    pr_warn(DRIVER_NAME
            ":"
            "Did not read any ref samples!\n");
  }

  if (status != MR_STATUS_NORMAL) {
    return status;
  }

  // Figure out if we have more full frames.
  {
    volatile uint32_t head;
    volatile uint32_t tail;
    volatile uint32_t frames_available;
    uint32_t min_frame_count = FRAME_QUEUE_SIZE;

    struct frame_queue *fq = &dev_data->fq;
    head = fq->head;
    tail = READ_ONCE(fq->tail);
    frames_available = CIRC_CNT(head, tail, FRAME_QUEUE_SIZE);

    if (min_frame_count > ref_frame_count) min_frame_count = ref_frame_count;
    if (min_frame_count > mic_frame_count) min_frame_count = mic_frame_count;
    /*
    pr_info(DRIVER_NAME
            ":"
            "min_frame_count %d, ref_frame_count %d, mic_frame_count %d frames_avail %d\n",
            min_frame_count, ref_frame_count, mic_frame_count, frames_available);
    */
    // Did we add any more full frames?
    if (min_frame_count > frames_available) {
      head =
          (head + min_frame_count - frames_available) & FRAME_QUEUE_SIZE_MASK;
      smp_store_release(&fq->head, head);
      wake_up_interruptible(&dev_data->w_queue);
    }
  }
  return status;
}

// Thread for reading audio samples from min and reference.
static int sample_thread_run(void *data) {
  ktime_t t0;
  volatile int64_t count = 0;
  volatile int min_ms = 1000000;
  volatile int max_ms = 0;
  volatile int64_t total = 0;
  pr_info(DRIVER_NAME
          ":"
          "sample_thread_run started\n");

  dev_data->last_mic_poll_jiffies = jiffies;
  dev_data->last_ref_poll_jiffies = jiffies;

  t0 = ktime_get();

  while (!kthread_should_stop()) {
    volatile uint8_t status;
    {
      s64 delta;
      ktime_t t1;
      t1 = ktime_get();
      delta = ktime_to_ms(ktime_sub(t1, t0));
      if (delta < dev_data->poll_rate_ms) {
        /*
        set_current_state(TASK_INTERRUPTIBLE);
        schedule_timeout_interruptible(
            msecs_to_jiffies(dev_data->poll_rate_ms - delta));
        set_current_state(TASK_RUNNING);
        */
        s64 wait_time = dev_data->poll_rate_ms - delta;
        usleep_range(wait_time * 1000, (wait_time + 1) * 1000);
        if (kthread_should_stop()) break;
      }
      // Adjust the time for next wake.
      t0 = ktime_add(ms_to_ktime(dev_data->poll_rate_ms), t0);

      if (count > 10) {
        if (min_ms > delta) min_ms = delta;
        if (max_ms < delta) max_ms = delta;
      }
      ++count;
      total += delta;
    }

    status = device_read_samples();

    if (status == MR_STATUS_NORMAL) continue;

    // Something went wrong.
    smp_store_release(&dev_data->status, status);
    pr_info(DRIVER_NAME
            ":"
            "%d:%s -- status: %02X\n",
            __LINE__, __func__, dev_data->status);
    wake_up_interruptible(&dev_data->w_queue);
    break;
  }

  pr_info(
      DRIVER_NAME
      ":"
      "sample_thread_run done -- count: %lld, min_ms: %d, max_ms: %d, avg = "
      "%lld\n",
      count, min_ms, max_ms, count ? (total / count) : 0);

  set_current_state(TASK_RUNNING);
  while (!kthread_should_stop()) {
    set_current_state(TASK_INTERRUPTIBLE);
    schedule();
  }

  return 0;
}

static void device_reset(void) {
  int i;

  pr_info(DRIVER_NAME
          ":"
          "%d:%s\n",
          __LINE__, __func__);

  if (dev_data->read_sample_task) {
    kthread_stop(dev_data->read_sample_task);
    dev_data->read_sample_task = NULL;
  }

  pr_info(DRIVER_NAME
          ":"
          "%d:%s\n",
          __LINE__, __func__);

  dev_data->status = MR_STATUS_NORMAL;

  pr_info(DRIVER_NAME
          ":"
          "%d:%s -- status: %02X\n",
          __LINE__, __func__, dev_data->status);

  // Reset the queues
  dev_data->fq.head = 0;
  dev_data->fq.tail = 0;
  for (i = 0; i < QUEUE_COUNT; ++i) {
    dev_data->sq[i].head = 0;
    dev_data->sq[i].tail = 0;
    dev_data->sq[i].fill_offset = 0;
  }

  dev_data->current_sequence = 0;

  dev_data->sq[QUEUE_ID_MIC].samples_per_frame = FRAME_MIC_SAMPLE_COUNT;
  dev_data->sq[QUEUE_ID_REF].samples_per_frame = FRAME_REF_SAMPLE_COUNT;

  dev_data->debug_mode_on = 0;
  dev_data->ref_debug_count = 0;
  dev_data->mic_debug_count = 0;

  {
    int i;
    for (i = 0; i < FRAME_QUEUE_SIZE; ++i) {
      dev_data->fq.frames[i].sentinel = MRS_SENTINEL;
      dev_data->fq.frames[i].flags = 0;
    }
  }
}

static int device_open(struct inode *inode, struct file *file) {
  unsigned int device_used = 0;
  unsigned int mic_enable = 1;
  unsigned int mic_channel_number = MIC_COUNT;
  unsigned int ref_channel_number = REF_COPY_COUNT;
  unsigned int bit_width = BYTES_PER_SAMPLE * 8;
  unsigned int sample_rate = BASE_SAMPLE_RATE;
  unsigned int mic_gain = 100; // Dmic gain range 0-100, 0.125db per step.
  unsigned int hpf_switch = 2; // 0 - hpf off, 1 - 1-stage, 2- 2-stage
  unsigned int hpf_config = 9; // HPF range 1~12
  device_reset();

  // prepare dmic capture
  mic_capture_set(E_DMIC_CAPTURE_SET_DMIC_ENABLE, &mic_enable);
  mic_capture_set(E_DMIC_SET_CHANNEL_MODE, &mic_channel_number);
  mic_capture_set(E_DMIC_CAPTURE_SET_BIT_WIDTH, &bit_width);
  mic_capture_set(E_DMIC_CAPTURE_SET_SAMPLE_RATE, &sample_rate);
  mic_capture_set(E_DMIC_CAPTURE_SET_DMIC_GAIN, &mic_gain);
  mic_capture_set(E_DMIC_CAPTURE_SET_DMIC_HPF_SWITCH, &hpf_switch);
  mic_capture_set(E_DMIC_CAPTURE_SET_DMIC_HPF_CONFIG, &hpf_config);
  mic_capture_init();
  mic_capture_start();

  // prepare ref capture
  // check if DMA caputre is being used
  if (ref_capture_get(E_PCM_CAPTURE_GET_DEVICE_USED, &device_used) || device_used == 1) {
    pr_err(DRIVER_NAME
           ":"
           "DMA Capture 3 is busy %u!\n", device_used);
    return -EBUSY;
  }
  device_used = 1;
  ref_capture_set(E_PCM_CAPTURE_SET_DEVICE_USED, &device_used);
  ref_capture_set(E_PCM_CAPTURE_SET_CHANNEL_MODE, &ref_channel_number);
  ref_capture_init();
  return 0;
}

static int device_release(struct inode *inode, struct file *file) {
  device_reset();
  mic_capture_stop();
  ref_capture_exit();
  mic_capture_exit();
  return 0;
}

static ssize_t device_read(struct file *file, char __user *user_buffer,
                           size_t count, loff_t *offset) {
  ssize_t bytes_copied = 0;
  size_t frame_count;

  volatile uint32_t fq_head;
  volatile uint32_t fq_tail;
  struct frame_queue *fq;

  volatile uint32_t frames_available;
  volatile uint8_t status;

  if (!dev_data) {
    pr_err(DRIVER_NAME
           ":"
           "Invalid driver data!\n");
    return -ENOMEM;
  }

  // Count must be aligned to frame size.
  if (count % sizeof(struct mic_ref_frame)) {
    pr_err(DRIVER_NAME
           ":"
           "Invalid read count! %lu must be multiple of: %lu\n",
           count, sizeof(struct mic_ref_frame));
    return -EINVAL;
  }

  if (!count) return 0;
  frame_count = count / sizeof(struct mic_ref_frame);

  fq = &dev_data->fq;
  // Read index before reading contents at that index.
  fq_head = smp_load_acquire(&fq->head);
  fq_tail = fq->tail;
  frames_available = CIRC_CNT(fq_head, fq_tail, FRAME_QUEUE_SIZE);

  // If we ran into an error, report it no matter what. User space needs to send
  // a MR_CMD_RESET to get out of this.
  status = smp_load_acquire(&dev_data->status);
  if (status != MR_STATUS_NORMAL) {
    pr_info(DRIVER_NAME
            ":"
            "%d:%s\n",
            __LINE__, __func__);
    frames_available = 1;
    // Mark the current frame that will be copied with the current status.
    fq->frames[fq_tail].status = status;
  }

  while (!frames_available) {
    // We don't have enough data.

    // We are in non-blocking mode, try again.
    if (file->f_flags & O_NONBLOCK) return -EAGAIN;

    // Wait for messages to be received.
    if (wait_event_interruptible(
            dev_data->w_queue,
            fq->head != fq_head || dev_data->status != status)) {
      return -ERESTARTSYS;
    }

    fq_head = smp_load_acquire(&fq->head);
    // The only place tail changes is later in this function, so no need to
    // refresh it.
    frames_available = CIRC_CNT(fq_head, fq_tail, FRAME_QUEUE_SIZE);

    // If we ran into an error, report it no matter what. User space needs to
    // send a MR_CMD_RESET to get out of this.
    status = smp_load_acquire(&dev_data->status);
    if (status != MR_STATUS_NORMAL) {
      pr_info(DRIVER_NAME
              ":"
              "%d:%s\n",
              __LINE__, __func__);
      frames_available = 1;
      // Mark the current frame that will be copied with the current status.
      fq->frames[fq_tail].status = status;
    }
  }

  if (frame_count > frames_available) {
    frame_count = frames_available;
  }

  // At this point, frame_count contains the max count of frames that can be
  // copied.

  while (frame_count) {
    int i;

    if (copy_to_user(user_buffer, &fq->frames[fq_tail],
                     sizeof(fq->frames[0]))) {
      return -EFAULT;
    }

    --frame_count;
    user_buffer += sizeof(fq->frames[0]);
    bytes_copied += sizeof(fq->frames[0]);
    fq_tail = (fq_tail + 1) & FRAME_QUEUE_SIZE_MASK;

    // Advance the mic and ref queues.
    for (i = 0; i < QUEUE_COUNT; ++i) {
      volatile uint32_t sq_tail;
      sq_tail = dev_data->sq[i].tail;
      sq_tail = (sq_tail + 1) & FRAME_QUEUE_SIZE_MASK;
      smp_store_release(&dev_data->sq[i].tail, sq_tail);
    }

    // Note that if we get preempted here, there is a (small) window where the
    // ref and mic queues may have space, but the frame queue is full until the
    // next line executes.  The mitigate this, the queue size can be adjusted to
    // add an extra n ms (in this case 8ms) to account for this small window. If
    // we get preempted for longer than that delay, we will have bigger issues
    // to worry about. Alternatively, all the queues could be updated under
    // lock, but that would unnecessarily impact scheduling.
    smp_store_release(&fq->tail, fq_tail);
  }

  return bytes_copied;
}

ssize_t device_write(struct file *file, const char __user *user_buffer,
                     size_t count, loff_t *offset) {
  struct mic_ref_command cmd;

  if (count != sizeof(cmd)) return -EINVAL;

  if (copy_from_user(&cmd, user_buffer, sizeof(cmd))) {
    return -EFAULT;
  }

  // This is not for us apparently.
  if (cmd.sentinel != MRS_SENTINEL) return -EINVAL;

  if ((cmd.cmd & MR_CMD_RESET) || (cmd.cmd & MR_CMD_START)) {
    device_reset();
  }

  if (cmd.cmd & MR_CMD_UPDATE_POLL_RATE) {
    if (cmd.poll_rate_ms < MIN_SAMPLE_POLL_RATE_MS) {
      pr_err(DRIVER_NAME
             ":"
             "Invalid poll rate: %d\n",
             cmd.poll_rate_ms);
      return -EINVAL;
    }

    pr_info(DRIVER_NAME
            ":"
            "Updated poll rate to: %dms\n",
            cmd.poll_rate_ms);
    dev_data->poll_rate_ms = cmd.poll_rate_ms;
  }

  if (cmd.cmd & MR_CMD_DEBUG_MODE) {
    dev_data->debug_mode_on = 1;
  } else {
    dev_data->debug_mode_on = 0;
  }

  if (cmd.cmd & MR_CMD_UPDATE_REF_MODE) {
    dev_data->ref_mode = cmd.ref_mode;
    pr_err(DRIVER_NAME
           ":"
           "ref_mode switch to %d!\n", cmd.ref_mode);
  }

  if (cmd.cmd & MR_CMD_START) {
    if (!dev_data->read_sample_task) {
      struct task_struct *ts =
          kthread_run(sample_thread_run, NULL, "%s", "mic_ref_sync");
      if (IS_ERR(ts)) {
        pr_err(DRIVER_NAME
               ":"
               "Cannot start sample reader thread!\n");
        return PTR_ERR(ts);
      }
#ifndef PI_BUILD
      {
        const struct sched_param param = {.sched_priority =
                                              MAX_RT_PRIO / 2 + 1};
        sched_setscheduler(ts, SCHED_FIFO, &param);
      }
#endif
      dev_data->read_sample_task = ts;
    }
  }

  pr_info(DRIVER_NAME
          ":"
          "Wrote command: %02X\n",
          cmd.cmd);

  return sizeof(cmd);
}

static unsigned int device_poll(struct file *file, poll_table *wait) {
  struct device_data *dev_data = file->private_data;
  volatile struct frame_queue *fq = &dev_data->fq;
  unsigned int mask = 0;
  volatile uint32_t head;
  volatile uint32_t tail;
  volatile uint8_t status;

  poll_wait(file, &dev_data->w_queue, wait);

  status = smp_load_acquire(&dev_data->status);
  head = smp_load_acquire(&fq->head);
  tail = fq->tail;
  if (CIRC_CNT(head, tail, FRAME_QUEUE_SIZE) || dev_data->status != status)
    mask |= POLLIN | POLLRDNORM;

  return mask;
}

static struct platform_device mic_ref_sync_device = {
  .name = DRIVER_NAME,
};

static int mic_ref_sync_pm_suspend(struct device *device)
{
  pr_info(DRIVER_NAME
         ":"
         "Suspend\n");
  device_reset();
  return 0;
}

static int mic_ref_sync_pm_resume(struct device *device)
{
  pr_info(DRIVER_NAME
         ":"
         "Resume\n");
  mic_capture_resume();
  if (dev_data) {
    smp_store_release(&dev_data->status, MR_STATUS_RESUMED);
  }
  return 0;
}

struct dev_pm_ops const mic_ref_sync_pm_ops = {
  .suspend = mic_ref_sync_pm_suspend,
  .resume = mic_ref_sync_pm_resume,
};

static struct file_operations fops = {
  .owner = THIS_MODULE,
  .open = device_open,
  .release = device_release,
  .read = device_read,
  .write = device_write,
  .poll = device_poll,
};

static void device_cleanup(void) {
  if (!dev_data) return;

  device_reset();

  if (dev_data->dev_created) {
    device_destroy(dev_data->dev_class, dev_data->dev_number);
  }

  if (dev_data->dev_class) {
    class_destroy(dev_data->dev_class);
  }

  if (dev_data->registered) {
    cdev_del(&dev_data->cdev);
  }

  if (dev_data->dev_number) {
    unregister_chrdev_region(dev_data->dev_number, 1);
  }

  if (dev_data->fq.frames) {
    kfree(dev_data->fq.frames);
  }

  kfree(dev_data);
  dev_data = NULL;
}

static int mic_ref_sync_probe(struct platform_device *pdev) {
  int ret = 0;

  static const char device_name[] = DRIVER_NAME;

  dev_data = kzalloc(sizeof(*dev_data), GFP_KERNEL);
  if (!dev_data) {
    pr_err(DRIVER_NAME
           ":"
           "Cannot allocate device data!\n");
    return -ENOMEM;
  }

  dev_data->fq.frames =
      kzalloc(sizeof(struct mic_ref_frame) * FRAME_QUEUE_SIZE, GFP_KERNEL);
  if (!dev_data->fq.frames) {
    pr_err(DRIVER_NAME
           ":"
           "Cannot allocate audio frame buffers!\n");
    device_cleanup();
    return -ENOMEM;
  }

  {
    int i;
    for (i = 0; i < FRAME_QUEUE_SIZE; ++i) {
      dev_data->fq.frames[i].sentinel = MRS_SENTINEL;
    }
  }

  dev_data->status = MR_STATUS_NORMAL;
  dev_data->poll_rate_ms = DEFAULT_SAMPLE_POLL_RATE_MS;
  dev_data->ref_mode = 0;

  {
    int dev_number;
    ret = alloc_chrdev_region(&dev_number, 0, 1, device_name);
    if (ret) {
      pr_err(DRIVER_NAME
             ":"
             "Failed to allocate device number. Error:%d\n",
             ret);
      device_cleanup();
      return ret;
    }

    dev_data->dev_number = dev_number;

    dev_data->dev_class = class_create(THIS_MODULE, device_name);

    if (!dev_data->dev_class) {
      pr_err(DRIVER_NAME
             ":"
             "Failed to create device class!\n");
      device_cleanup();
      return -ENOMEM;
    }

    if (device_create(dev_data->dev_class, NULL, dev_data->dev_number, NULL,
                      device_name) == NULL) {
      pr_err(DRIVER_NAME
             ":"
             "Failed to create the device node!\n");
      device_cleanup();
      return -ENOMEM;
    }
    dev_data->dev_created = 1;
  }

  cdev_init(&dev_data->cdev, &fops);
  ret = cdev_add(&dev_data->cdev, dev_data->dev_number, 1);
  if (ret) {
    pr_err(DRIVER_NAME
           ":"
           "Failed in adding cdev to subsystem. retval:%d\n",
           ret);
    device_cleanup();
    return ret;
  }
  dev_data->registered = 1;

  init_waitqueue_head(&dev_data->w_queue);

  pr_info(DRIVER_NAME
          ":"
          "%s done.\n", __func__);

  return ret;
}

static int mic_ref_sync_remove(struct platform_device *pdev) {
  device_cleanup();
  return 0;
}

static struct platform_driver mic_ref_sync_driver = {
  .probe = mic_ref_sync_probe,
  .remove = mic_ref_sync_remove,
  .driver = {
    .name = DRIVER_NAME,
    .pm = &mic_ref_sync_pm_ops,
  },
};

static int device_init(void) {
  int ret = 0;

  if (!strstr(idme_get_config_name(), "nevada")) {
    pr_err(DRIVER_NAME
           ":"
           "Not supported on this device!\n");
    return -EINVAL;
  }

  ret = platform_driver_register(&mic_ref_sync_driver);
  if (ret < 0) {
    pr_err(DRIVER_NAME
           ":"
           "Platform driver register failed!\n");
    return ret;
  }

  ret = platform_device_register(&mic_ref_sync_device);
  if (ret < 0) {
    pr_err(DRIVER_NAME
           ":"
           "platform device register failed\n");
    platform_driver_unregister(&mic_ref_sync_driver);
    return ret;
  }

  pr_info(DRIVER_NAME
          ":"
          "device_init\n");

  return ret;
}

static void device_exit(void) {
  pr_info(DRIVER_NAME
          ":"
          "device_exit\n");
  platform_device_unregister(&mic_ref_sync_device);
  platform_driver_unregister(&mic_ref_sync_driver);
}

module_init(device_init);
module_exit(device_exit);

MODULE_DESCRIPTION("Mic + Ref Sync Driver");
MODULE_AUTHOR("Jamal Benbrahim");
MODULE_LICENSE("GPL");
