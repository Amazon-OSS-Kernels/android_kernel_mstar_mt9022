#ifndef MIC_REF_SYNC_DRIVER_H
#define MIC_REF_SYNC_DRIVER_H

#ifdef __KERNEL__
#include <linux/types.h>
#else
#include <stdint.h>
#endif

#ifdef __cplusplus
extern "C" {
#endif

//----------------------------
// Note that these parameters are used by the driver and the user mode app.  Any
// changes to these parameters will require both sides to be updated.
#define MRS_SENTINEL 0x415A  // 'A' 'Z'
#define BASE_SAMPLE_RATE 16000
#define REF_SAMPLES_PER_BASE_SAMPLE 3
#define MIC_COUNT 4
#define REF_COUNT 3
#define FRAME_LENGTH_MS 8
//----------------------------

#define MIC_SAMPLE_RATE BASE_SAMPLE_RATE
#define REF_SAMPLE_RATE ((BASE_SAMPLE_RATE)*REF_SAMPLES_PER_BASE_SAMPLE)

#define FRAME_LENGTH_SAMPLES ((FRAME_LENGTH_MS) * (BASE_SAMPLE_RATE) / 1000)

#define FRAME_REF_SAMPLE_COUNT \
  ((FRAME_LENGTH_SAMPLES) * (REF_COUNT) * (REF_SAMPLES_PER_BASE_SAMPLE))
#define FRAME_MIC_SAMPLE_COUNT ((FRAME_LENGTH_SAMPLES) * (MIC_COUNT))

enum {
  MR_STATUS_NORMAL = 0,
  MR_STATUS_REF_SAMPLE_ERROR = 0x01,
  MR_STATUS_MIC_SAMPLE_ERROR = 0x02,
  MR_STATUS_RESUMED = 0x04,
};

enum {
  MR_CMD_NONE = 0,
  MR_CMD_UPDATE_POLL_RATE = 0x01,
  MR_CMD_RESET = 0x02,
  MR_CMD_START = 0x04,
  MR_CMD_DEBUG_MODE = 0x08,
  MR_CMD_UPDATE_REF_MODE = 0x10,
};

#pragma pack(1)

struct mic_ref_frame {
  uint16_t sentinel;
  uint8_t sequence;
  uint8_t status;
  uint32_t ref_time_us;
  uint32_t mic_time_us;
  uint8_t flags;
  uint8_t reserved[3];
  uint16_t ref[FRAME_REF_SAMPLE_COUNT];
  uint16_t mic[FRAME_MIC_SAMPLE_COUNT];
};

struct mic_ref_command {
  uint16_t sentinel;
  uint8_t poll_rate_ms;
  uint8_t ref_mode;
  uint8_t reserved[3];
  uint8_t cmd;
};

#pragma pack()

#ifdef __cplusplus
}
#endif

#endif  // MIC_REF_SYNC_DRIVER_H
