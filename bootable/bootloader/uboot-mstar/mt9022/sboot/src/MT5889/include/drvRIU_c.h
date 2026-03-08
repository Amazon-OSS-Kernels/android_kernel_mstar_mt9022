/*
 * Copyright (c) [2020], MediaTek Inc. All rights reserved.
 *
 * This software/firmware and related documentation ("MediaTek Software") are
 * protected under relevant copyright laws.
 * The information contained herein is confidential and proprietary to
 * MediaTek Inc. and/or its licensors.
 * Except as otherwise provided in the applicable licensing terms with
 * MediaTek Inc. and/or its licensors, any reproduction, modification, use or
 * disclosure of MediaTek Software, and information contained herein, in whole
 * or in part, shall be strictly prohibited.
*/

#ifndef __DRV_RIU_C_H__
#define __DRV_RIU_C_H__

#define CMD_UNKNOWN         0x00
#define CMD_WREG_16         0x01
#define CMD_WREG_16_MASK_1  0x02
#define CMD_WREG_16_MASK_2  0x03
#define CMD_WREG_8          0x04
#define CMD_WREG_8_MASK_1   0x05
#define CMD_WREG_8_MASK_2   0x06

#define CMD_POLL_1          0x0a
#define CMD_POLL_2          0x0b
#define CMD_DELAYUS         0x0c
#define CMD_END             0x0f

#define E_AC                0x00
#define E_DC                0x01

#define REG_MIU             0x00
#define REG_DQS             0x01

typedef struct {
    unsigned long bank: 8;
    unsigned long reg : 8;
    unsigned long dat : 16;
} __attribute__ ((packed)) wreg;

typedef struct {
    unsigned long mask : 16;
} __attribute__ ((packed)) mask;

typedef struct {
    unsigned long mask   : 16;
    unsigned long status : 16;
} __attribute__ ((packed)) poll;

typedef struct {
    unsigned long us : 32;
} __attribute__ ((packed)) delay;
        
typedef struct
{
    unsigned long  cmd  : 6;
    unsigned long  str  : 1;
    unsigned long  type : 1;
    union {
        wreg wreg;
        mask mask;
        poll poll;
        delay delay;
    };

} __attribute__ ((packed)) reg_tbl;

typedef struct
{
    unsigned long addr : 24;
    unsigned long data : 16;
} __attribute__ ((packed)) reg_tbl_old_1;

typedef struct
{
    unsigned long addr : 16;
    unsigned long data : 16;
} __attribute__ ((packed)) reg_tbl_old_2;


#endif /* __DRV_RIU_C_H__ */
