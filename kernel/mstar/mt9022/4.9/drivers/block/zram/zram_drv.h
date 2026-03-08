/*
 * Compressed RAM block device
 *
 * Copyright (C) 2008, 2009, 2010  Nitin Gupta
 *               2012, 2013 Minchan Kim
 *
 * This code is released using a dual license strategy: BSD/GPL
 * You can choose the licence that better fits your requirements.
 *
 * Released under the terms of 3-clause BSD License
 * Released under the terms of GNU General Public License Version 2.0
 *
 */

#ifndef _ZRAM_DRV_H_
#define _ZRAM_DRV_H_

#include <linux/rwsem.h>
#include <linux/zsmalloc.h>
#include <linux/crypto.h>
#ifdef CONFIG_MP_ZSM
#include "idx_rbtree.h"
#endif
#ifdef CONFIG_MP_ZSM_DEBUG
#include "linux/sched.h"
#define ZSM_DEBUG_HISTORY_CNT 10
#define ZSM_DEBUG_HISTROY_MSG_SIZE 16
#endif
#include "zcomp.h"

/*-- Configurable parameters */

/*
 * Pages that compress to size greater than this are stored
 * uncompressed in memory.
 */
#ifdef CONFIG_MP_MZCCMDQ_HW
static const size_t max_zpage_size = 3248; // less wastage due to unusable space left at end of each zspage
#else
static const size_t max_zpage_size = PAGE_SIZE / 4 * 3;
#endif

/*
 * NOTE: max_zpage_size must be less than or equal to:
 *   ZS_MAX_ALLOC_SIZE. Otherwise, zs_malloc() would
 * always return failure.
 */

/*-- End of configurable params */

#define SECTOR_SHIFT		9
#define SECTORS_PER_PAGE_SHIFT	(PAGE_SHIFT - SECTOR_SHIFT)
#define SECTORS_PER_PAGE	(1 << SECTORS_PER_PAGE_SHIFT)
#define ZRAM_LOGICAL_BLOCK_SHIFT 12
#define ZRAM_LOGICAL_BLOCK_SIZE	(1 << ZRAM_LOGICAL_BLOCK_SHIFT)
#define ZRAM_SECTOR_PER_LOGICAL_BLOCK	\
	(1 << (ZRAM_LOGICAL_BLOCK_SHIFT - SECTOR_SHIFT))

#ifdef CONFIG_MP_ZSM
/* Bits for 1024 MB, the maximum swap size of current ZSM design */
#define ZRAM_1024MB_PAGE_BITS   IDX_RB_1024MB_MAX_BITS
#endif

/*
 * The lower ZRAM_FLAG_SHIFT bits of table.value is for
 * object size (excluding header), the higher bits is for
 * zram_pageflags.
 *
 * zram is mainly used for memory efficiency so we want to keep memory
 * footprint small so we can squeeze size and flags into a field.
 * The lower ZRAM_FLAG_SHIFT bits is for object size (excluding header),
 * the higher bits is for zram_pageflags.
 */
#ifdef CONFIG_MP_ZSM
/* PAGE_SHIFT+1 bits for PAGE_SIZE */
#define ZRAM_FLAG_SHIFT (PAGE_SHIFT+1)
#else
#define ZRAM_FLAG_SHIFT 24
#endif

/* Flags for zram pages (table[page_no].value) */
enum zram_pageflags {
	/* Page consists entirely of zeros */
	ZRAM_ZERO = ZRAM_FLAG_SHIFT,
	ZRAM_ACCESS,	/* page is now accessed */
#ifdef CONFIG_MP_MZCCMDQ_HYBRID_HW
    ZRAM_IS_MZC,
#endif

	__NR_ZRAM_PAGEFLAGS,
};

#ifdef CONFIG_MP_ZSM
enum zsm_flags {
    /* Use the rest space in same_checksum_link */
    ZRAM_FIRST_NODE = 0, /* page is the representative of same content */
    ZRAM_RB_NODE,
    ZRAM_ZSM_DONE_NODE,
	__NR_ZSM_FLAGS,
};

struct zsm_connect {
	u32 found_in_tree_idx;
	u32 found_in_list_idx;
	u32 parent_idx;
	int new_is_left;
};
#endif

/*-- Data structures */
#ifdef CONFIG_MP_ZSM
/* This depends on PAGE_SIZE and zsm_select_tree_non4K(). */
#define ZSM_NON4KB_TREE_COUNT 16
/* 3 bytes */
typedef struct {
    u32 same_crc_next: ZRAM_1024MB_PAGE_BITS;
    u8 flags_current: __NR_ZSM_FLAGS;
} __attribute__((packed)) list_node_link;
#endif


/* Allocated for each disk page */
struct zram_table_entry {
    unsigned long handle;
#ifndef CONFIG_MP_ZSM
	unsigned long value;
#else
	/* 
	 * value used for lock, it must be aligned.
	 * 16 bits is enough for TV, check "enum zram_pageflags"
	 * e.g.
	 * bits  0 - 12 for PAGE_SHIFT as compressed object size in byte.
	 * bit  13 for ZERO_PAGE
	 * bit  14 for bit_spin_lock() and bit_spin_unlock()
	 * bit  15 for MZC_HYBRID to indicate which compr. algo. is used.
	 */
    u16 value;
    u32 checksum;
    list_node_link crc_link_node;
	struct idx_rb_node _idx_rb_node;
#ifdef CONFIG_MP_ZSM_DEBUG
    /* Record how many pages are as same as the page */
    int copy_count;
	/* history_* are used for flag_stack tracking for debugging */
	u32 history_flags[ZSM_DEBUG_HISTORY_CNT];
	pid_t history_pid[ZSM_DEBUG_HISTORY_CNT];
	char history_msg[ZSM_DEBUG_HISTORY_CNT][ZSM_DEBUG_HISTROY_MSG_SIZE];
#endif
#endif
#ifdef CONFIG_MP_ZSM
} __attribute__((packed, aligned(sizeof(unsigned long))));
#else
};
#endif

#ifdef CONFIG_MP_ZRAM_PERFORMANCE
#define MAX_COLLISION   (10)
#endif



struct zram_stats {
#ifdef CONFIG_MP_ZRAM_PERFORMANCE
	atomic64_t write_time;
	atomic64_t read_time;
	atomic64_t notify_free_time;
	atomic64_t num_compression;
	atomic64_t num_decompression;
	atomic64_t compression_time;
	atomic64_t compression_time_wo_collision;
	atomic64_t decompression_time;
	atomic64_t decompression_time_wo_collision;
	atomic64_t rw_collision[MAX_COLLISION][MAX_COLLISION];
	atomic64_t collision[MAX_COLLISION];
	atomic64_t num_kswapd;
#ifdef CONFIG_MP_MZCCMDQ_HYBRID_HW
	atomic64_t num_hybrid_hw;
#endif
#endif
	atomic64_t compr_data_size;	/* compressed size of pages stored */
	atomic64_t num_reads;	/* failed + successful */
	atomic64_t num_writes;	/* --do-- */
	atomic64_t failed_reads;	/* can happen when memory is too low */
	atomic64_t failed_writes;	/* can happen when memory is too low */
	atomic64_t invalid_io;	/* non-page-aligned I/O requests */
	atomic64_t notify_free;	/* no. of swap slot free notifications */
	atomic64_t zero_pages;		/* no. of zero filled pages */
	atomic64_t pages_stored;	/* no. of pages currently stored */
	atomic_long_t max_used_pages;	/* no. of maximum pages stored */
	atomic64_t writestall;		/* no. of write slow paths */
#ifdef CONFIG_MP_ZSM_STAT
	atomic64_t orig_non4KB_page_cnt;
	atomic64_t orig_4KB_page_cnt;
#endif
#ifdef CONFIG_MP_ZSM
    atomic64_t zsm_saved_non4KB_size;     /* saved non-4KB size*/
    atomic64_t zsm_saved_4KB_size;        /* saved 4KB size*/
    atomic64_t zsm_saved_non4KB_page_cnt; /* no. of saved non-4KB pages */
    atomic64_t zsm_saved_4KB_page_cnt;    /* no. of saved 4KB pages*/
#endif
};

#ifdef CONFIG_MP_ZSM
typedef spinlock_t zsm_tree_lock;
#endif


struct zram_meta {
	struct zram_table_entry *table;
	struct zs_pool *mem_pool;
#ifdef CONFIG_MP_ZSM
	struct idx_rb_root tree_root_non4KB[ZSM_NON4KB_TREE_COUNT];
	struct idx_rb_root tree_root_4KB;
	zsm_tree_lock tree_lock_non4KB[ZSM_NON4KB_TREE_COUNT];
	zsm_tree_lock tree_lock_4KB;
#endif
};

struct zram {
	struct zram_meta *meta;
	struct zcomp *comp;
	struct gendisk *disk;
	/* Prevent concurrent execution of device init */
	struct rw_semaphore init_lock;
	/*
	 * the number of pages zram can consume for storing compressed data
	 */
	unsigned long limit_pages;

	struct zram_stats stats;
	atomic_t refcount; /* refcount for zram_meta */
	/* wait all IO under all of cpu are done */
	wait_queue_head_t io_done;
	/*
	 * This is the limit on amount of *uncompressed* worth of data
	 * we can store in a disk.
	 */
	u64 disksize;	/* bytes */
	char compressor[CRYPTO_MAX_ALG_NAME];
	/*
	 * zram is claimed so open request will be failed
	 */
	bool claim; /* Protected by bdev->bd_mutex */
#ifdef CONFIG_MP_ZSM
	bool zsm_on; /* zsm cannot be turned off after turned on */
#endif
};
#endif
