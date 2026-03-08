/*
 * Copyright (c) 2022 Amazon.com, Inc. or its affiliates.  All rights reserved.
 */

#ifndef _AMZON_TEMP_UNLOCK_H_
#define _AMZON_TEMP_UNLOCK_H_

#include <stddef.h>
#include <sys/types.h>

// SBOOT_SUPPORT_TEMP_UNLOCK_MAX_REBOOT_CNT is max support count from sboot,
// the real temp unlock count is defined by CFG_AMZN_TEMP_UNLOCK_REBOOT_CNT
// in UFBL project makefile
#define SBOOT_SUPPORT_TEMP_UNLOCK_MAX_REBOOT_CNT    15
#define AMZN_TEMP_UNLOCK_MAGIC                 0x414d5455
#define AMZN_TEMP_UNLOCK_BOOT_TAG_MAGIC        0x42545455
#define AMZN_TEMP_UNLOCK_HMAC_KEY_SIZE         16
#define AMZN_TEMP_UNLOCK_HMAC_HASH_SIZE        32
#define AMZN_TEMP_UNLOCK_HMAC_BUFFER_SIZE      (SBOOT_SUPPORT_TEMP_UNLOCK_MAX_REBOOT_CNT * AMZN_TEMP_UNLOCK_HMAC_HASH_SIZE)

// AMZN_BOOT_DATA_RESERVED_MEMORY_ADDR must confirmed with MTK owner, the total reversed size is 1M
#define AMZN_BOOT_DATA_RESERVED_MEMORY_ADDR    0x20002000

// Data saved on rpmb block, be careful to change its size because it may be inside reserved memory
struct amzn_temp_unlock_rpmb {
    U32 magic;
    U32 boot_count;
    U8 hmac_key[AMZN_TEMP_UNLOCK_HMAC_KEY_SIZE];
} __attribute__((packed));

struct boot_tag_temp_unlock {
    U32 magic;
    U32 temp_unlock_reboot_cnt;
    U8 temp_unlock_hmac[AMZN_TEMP_UNLOCK_HMAC_BUFFER_SIZE];
} __attribute__ ((packed));

// sizeof(struct amzn_boot_data) == 1024, MTK reversed 1M memory at AMZN_BOOT_DATA_RESERVED_MEMORY_ADDR
struct amzn_boot_data {
    struct boot_tag_temp_unlock temp_unlock_data;
    U8 reserved[536];
} __attribute__ ((packed));

#endif
