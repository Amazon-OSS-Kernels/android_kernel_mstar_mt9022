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

#ifndef _HAL_MIU_H_
#define _HAL_MIU_H_

//-------------------------------------------------------------------------------------------------
//  Macro and Define
//-------------------------------------------------------------------------------------------------
#ifndef U64
#define U64  unsigned long long
#endif
#ifndef U32
#define U32  unsigned int
#endif
#ifndef U16
#define U16  unsigned short
#endif
#ifndef U8
#define U8   unsigned char
#endif
#ifndef S32
#define S32  signed int
#endif
#ifndef S16
#define S16  signed short
#endif
#ifndef S8
#define S8   signed char
#endif

typedef U8   BOOLEAN;

#ifndef BOOL
#define BOOL BOOLEAN
#endif
#ifndef DISABLE
#define DISABLE     (0)
#endif
#ifndef ENABLE
#define ENABLE      (1)
#endif

#define BIT0  0x0001
#define BIT1  0x0002
#define BIT2  0x0004
#define BIT3  0x0008
#define BIT4  0x0010
#define BIT5  0x0020
#define BIT6  0x0040
#define BIT7  0x0080
#define BIT8  0x0100
#define BIT9  0x0200
#define BIT10 0x0400
#define BIT11 0x0800
#define BIT12 0x1000
#define BIT13 0x2000
#define BIT14 0x4000
#define BIT15 0x8000

// Array Number
#define MIU_PROTECT_ENABLE_NUMBER       (2)
#define MIU_PROTECT_ID_GP_Select_NUMBER (1)
#define MIU_PROTECT_ADDR_NUMBER         (4 * 8)
#define MIU_PROTECT_ID_ENABLE_NUMBER    (8)
#define MIU_PROTECT_ID_NUMBER           (16 / 2)
#define MIU_PROTECT_ID_GP1_NUMBER       (16 / 2)
#define MIU_PROTECT_DRAM_SIZE_NUMBER    (4)
#define MIU_PROTECT_INVERSE             (1)
#define MIU_Total_Array_NUMBER          (MIU_PROTECT_ENABLE_NUMBER + \
                                         MIU_PROTECT_ID_GP_Select_NUMBER + \
                                         MIU_PROTECT_ADDR_NUMBER + \
                                         MIU_PROTECT_ID_ENABLE_NUMBER + \
                                         MIU_PROTECT_ID_NUMBER + \
                                         MIU_PROTECT_ID_GP1_NUMBER + \
                                         MIU_PROTECT_DRAM_SIZE_NUMBER + \
                                         MIU_PROTECT_INVERSE)

#define CONFIG_RIU_BASE_ADDRESS     (0x1F000000)
#define CONFIG_XIU_BASE_ADDRESS     (0x1F600000)

#define MIU_PM_PROTECT_BASE         (0x000E00UL)
#define MIU_PROTECT_BASE            (0x301A00UL)
#define MIU1_PROTECT_BASE           (0x301B00UL)

#define RIU     ((unsigned short volatile *) CONFIG_RIU_BASE_ADDRESS)
#define RIU8    ((unsigned char  volatile *) CONFIG_RIU_BASE_ADDRESS)
#define XIU     ((unsigned short volatile *) CONFIG_XIU_BASE_ADDRESS)
#define XIU8    ((unsigned char  volatile *) CONFIG_XIU_BASE_ADDRESS)

#define REG_MIU_PM_PROTECT_ARRAY_ADDR   (MIU_PM_PROTECT_BASE + 0x9C)

#define REG_MIU_PROTECT_EN              (MIU_PROTECT_BASE)
#define REG_MIU_PROTECT_INVERSE         (MIU_PROTECT_BASE+0x4)
#define REG_MIU_PROTECT_DDR_BOUND       (MIU_PROTECT_BASE+0xC2)
#define REG_MIU_PROTECT0_ID0            (MIU_PROTECT_BASE+0xA0)
#define REG_MIU_PROTECT0_GROUP1_ID0     (MIU_PROTECT_BASE+0xB0)
#define REG_MIU_PROTECT_GROUP_SEL       (MIU_PROTECT_BASE+0x0C)
#define REG_MIU_PROTECT0_START          (MIU_PROTECT_BASE+0x20)
#define REG_MIU_PROTECT0_ID_ENABLE      (MIU_PROTECT_BASE+0x80)
#define REG_MIU_PROTECT_HIE_LOG         (MIU_PROTECT_BASE+0xFE)

#define REG_MIU1_PROTECT_EN             (MIU1_PROTECT_BASE)
#define REG_MIU1_PROTECT_DDR_BOUND      (MIU1_PROTECT_BASE+0xC2)
#define REG_MIU1_PROTECT0_ID0           (MIU1_PROTECT_BASE+0xA0)
#define REG_MIU1_PROTECT0_GROUP1_ID0    (MIU1_PROTECT_BASE+0xB0)
#define REG_MIU1_PROTECT_GROUP_SEL      (MIU1_PROTECT_BASE+0x0C)
#define REG_MIU1_PROTECT0_START         (MIU1_PROTECT_BASE+0x20)
#define REG_MIU1_PROTECT0_ID_ENABLE     (MIU1_PROTECT_BASE+0x80)
#define REG_MIU1_PROTECT_HIE_LOG        (MIU1_PROTECT_BASE+0xFE)

#define REG_MIU_PROTECT_LOG_CLR         (BIT0)
//-------------------------------------------------------------------------------------------------
//  Function and Variable
//-------------------------------------------------------------------------------------------------
void HAL_MIU_RestoreProtect(void);
#endif
