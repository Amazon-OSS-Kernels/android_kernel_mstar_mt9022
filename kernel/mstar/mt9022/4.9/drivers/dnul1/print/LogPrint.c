/*************************************************************************************************************/
/**
 \file			LogPrint.c
 \brief			Driver that takes serial logs into a buffer and passes them to user space
 \author		Copyright 2021 FUNAI ELECTRIC CO., LTD.
*/
/*************************************************************************************************************/
#include <linux/version.h>
#include <linux/module.h>
#include <linux/proc_fs.h>
#include <asm/uaccess.h>
#include <linux/errno.h>
#include <linux/kernel.h>
#include <linux/stat.h>
#include <linux/vmalloc.h>
#include <linux/file.h>


#if LINUX_VERSION_CODE >= KERNEL_VERSION(3,10,20)
#include <linux/seq_file.h>
#endif

#define F_PRINT_DEBUG

#if defined(F_PRINT_DEBUG)
	#define	F_PRINT	printk
#else
	#define	F_PRINT(x...)
#endif

#define	NAME	"dnul1_print"
#define F_MAXBUF	(1024 * 128 - 1)		/* Log buffer size */

#define DNUL_PRINTK		/* Collecting printk logs */
#define DNUL_TTYIO		/* Collecting logs in ttyio */

static char *name = "dnul1_print";
static int read_pos;	/* User read position */

static	int major= 235;

static int f_init_flg;
static unsigned char f_devbuf[F_MAXBUF + 1];	/* Module buffer */
static int f_write_pos;
static int f_free_data;

int f_print_dump_kernel_buf(void);

/**
 * @brief Read from user space. Returns the contents of the buffer.
 * @retval read size
 * @note  It is never called by more than one process.
 */
static ssize_t f_print_read(struct file *filp, char __user *buf, size_t count, loff_t *pos)
{
	int read_data = 0;
	int normal_buf = 0;
	int copy_len = 0;

	if(f_init_flg != 1){
		return 0;
	}

	if(count >=F_MAXBUF){	/* The readout is too large. */
		return 0;
	}
	read_data = (F_MAXBUF - f_free_data); /* Amount that can be read */
	if(read_data <= 0){	/* No need to read out */
		return 0;
	}
	
	normal_buf = F_MAXBUF - read_pos;	/* Quantity to termination */
	/* Decide how much to copy */
	if(count <= read_data){
		copy_len = count;
	}else{
		copy_len = read_data;	/* Less than required amount */
	}
	/* Can you simply read the read portion? */
	if(normal_buf >= copy_len){
		if(copy_to_user(buf , f_devbuf + read_pos , copy_len)){
			return -EFAULT;
		}
		read_pos += copy_len;
		if(read_pos > F_MAXBUF){
			read_pos = 0;	/* safty */
		}
	}else{
		/* First, read to the end */
		if(copy_to_user(buf , f_devbuf + read_pos , normal_buf)){
			return -EFAULT;
		}
		read_pos = 0; /* top */
		if(copy_to_user((buf + normal_buf) , f_devbuf + read_pos , (copy_len - normal_buf))){	/* next copy */
			return -EFAULT;
		}
		read_pos = (copy_len - normal_buf); /* pos set */
	}
	*pos += copy_len;
	f_free_data += copy_len;	/* increase the available quantity */
	if(f_free_data > F_MAXBUF){
		f_free_data = F_MAXBUF;	/* safty */
	}

	if(f_free_data == F_MAXBUF){	/* Completely empty */
		if(read_pos != f_write_pos){	/* Read and write positions are different */
			read_pos = f_write_pos;	/* Correct the read position to the write position */
		}
	}
	
	return copy_len;
}

/**
 * @brief buffer acquisition control
 * @note  It is never called by more than one process.
 */
static long f_print_ioctl(struct file *file, unsigned int cmd, unsigned long arg)
{
	int ret = 0;
	switch(cmd){
	case 1:	/* init */
		f_init_flg = 1;
		f_write_pos = 0;
		read_pos = 0;
		f_free_data = F_MAXBUF;
		memset(f_devbuf,0,sizeof(f_devbuf));
		F_PRINT(KERN_INFO "%s:ioctl init\n",name);
		break;
	case 3:
		f_init_flg = 0; /* stop */
		F_PRINT(KERN_INFO "%s:ioctl close\n",name);
		break;
	case 0x700f:	/* dump */
		ret = 1;
		printk( "dnul1 %s:ioctl latest %d\n",name,f_init_flg);
		if(f_init_flg){	/* already open */
			f_print_dump_kernel_buf();
			ret = 0;
		}
		break;
	default:
		break;
	}
	
	return ret;
}

static int f_print_open(struct inode *inode, struct file *file)
{
	return 0;
}
static int f_print_release(struct inode *inode, struct file *file)
{
	f_init_flg = 0;
	printk(KERN_INFO "%s: close\n",name);
	return 0;
}

/*
* file_operations 
*/

static struct file_operations f_print_fops = {
	.owner  = THIS_MODULE,
	.unlocked_ioctl	= f_print_ioctl,
	/* .write  = f_print_write, */
	.read   = f_print_read,
	.open   = f_print_open,
	.release= f_print_release,
};

/**
 * @brief Write from printk, one byte at a time.
 * @note
 */
void f_print_writeb(unsigned char value)
{
#if defined(DNUL_PRINTK)
	if(f_init_flg == 1){	/* Module is already initialized */
		if(f_free_data < 1){ /* having no vacancy */
			return ;
		}
		/* special character removal */
		if(value == '\0' || value == '\x05' || value == '\a'){
			return;
		}

		/* buffer write */
		if(f_write_pos > F_MAXBUF){
			f_write_pos = F_MAXBUF;	/* safty */
		}
		f_devbuf[f_write_pos] = value;
		f_write_pos ++;
		if(f_write_pos > F_MAXBUF){	/* Buffer Termination */
			f_write_pos = 0;
		}
		f_free_data --;
		if(f_free_data < 0){
			f_free_data = 0;	/* safty */
		}
	}
#endif
}
EXPORT_SYMBOL(f_print_writeb);

/**
 * @brief Written by tty_io
 * @note	Enabled only for serial log devices
 * @note	It has already been copied into the kernel space.
 */
void f_print_write_buf(const char __user * buf, size_t count)
{

#if defined(DNUL_TTYIO)
	int normal_buf = 0;
	static int buf_max_flg  = 0;

	if(f_init_flg == 1){	/* Module is already initialized */
		if(f_free_data < count){ /* having no vacancy */
			if(!buf_max_flg){
				/* printk(KERN_INFO "%s: write buf max\n",name); */
			}
			buf_max_flg = 1;
			return;
		}
		if(count >= F_MAXBUF){/* The amount of writing is too large. */
			return;
		}
		/* Check if it can be copied as is. */
		buf_max_flg = 0;
		normal_buf = F_MAXBUF - f_write_pos;	/* Quantity to termination */

		if(normal_buf >= count){
			memcpy((f_devbuf + f_write_pos) , buf , count);	/* Copy as is */
			f_write_pos += count;
			if(f_write_pos > F_MAXBUF){	/* exceeded the maximum. */
				f_write_pos = 0;	/* safty */
			}
		}else{
			memcpy((f_devbuf + f_write_pos) , buf , normal_buf);
			/* Write the rest */
			memcpy(f_devbuf , (buf + normal_buf) , (count - normal_buf));
			f_write_pos = (count - normal_buf);
			if(f_write_pos < 0){
				f_write_pos = 0;	/* safty */
			}
		}
		f_free_data -= count;
		if(f_free_data < 0){
			f_free_data = 0;	/* safty */
		}
	}
#endif
}
EXPORT_SYMBOL(f_print_write_buf);

/**
 * @brief test function
 * @param 
 * @date 
 * @retval 
 */
int f_print_dump_kernel_buf(void)
{
	int ret = 0;

	return ret;
}
EXPORT_SYMBOL(f_print_dump_kernel_buf);



/**
 * @brief init module
 * @date 
 * @retval 
 */
static int __init
fPrint_init(void)
{
	int r;

	r = register_chrdev(major, NAME, &f_print_fops);

	printk(KERN_INFO "%s: init\n",name);

	return 0;
}

/**
 * @brief End of module
 * @date 
 * @retval 
 */
static void __exit
fPrint_exit(void)
{
	unregister_chrdev(major, NAME);
	
	printk(KERN_INFO "%s: finalized\n",name);
}


module_init (fPrint_init);
module_exit (fPrint_exit);







