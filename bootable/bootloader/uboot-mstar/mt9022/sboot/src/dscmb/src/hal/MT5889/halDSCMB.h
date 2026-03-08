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


#ifndef _HAL_DSCMB_H_
#define _HAL_DSCMB_H_

#ifndef TRUE
#define TRUE                        1
#endif

#ifndef FALSE
#define FALSE                       0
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


#define CONFIG_RIU_BASE_ADDRESS     0x1F000000
#define ENG_NUM     2
#define MAX_KEY     16

#define REG(Reg_Addr)           (*(volatile unsigned short *)(Reg_Addr))
#define SECURE_DEBUG(reg_addr, val)      REG((reg_addr)) = (val)
#define SECURE_DEBUG_REG        (CONFIG_RIU_BASE_ADDRESS + (0x100518 << 1))
#define ROM_AUTHEN_REG          (CONFIG_RIU_BASE_ADDRESS + (0x0038E0 << 1))

#define RIU     ((unsigned short volatile *) CONFIG_RIU_BASE_ADDRESS)
#define RIU8    ((unsigned char  volatile *) CONFIG_RIU_BASE_ADDRESS)
#define REG_DSCMB_KEY_TYPE_ODD          3UL
#define REG_DSCMB_KEY_TYPE_EVEN         2UL

#define REG_DSCMB_base (0x100c00UL)
#define REG_DSCMB_CTRL (0x100c00UL)
    #define REG_DSCMB_CTRL_SW_RST               0x8000UL

#define REG_DSCMB_ACPU_START (0x100c20UL)
    #define REG_ACPU_CMD_START                  0x0001UL
    #define REG_ACPU_CMD_ENG_SHIFT              0x8UL

#define REG_DSCMB_ACPU_CMD   (0x100c22UL)
    #define REG_ACPU_CMD_READ                   0x0000UL
    #define REG_ACPU_CMD_WRITE                  0x0001UL
    #define REG_ACPU_CMD_CLEAR                  0x0002UL
    #define REG_ACPU_PIDFLTID_SHFT              8UL
    #define REG_ACPU_DSCMB_TYPE_SHFT            12UL
    #define REG_ACPU_DSCMB_VALID                14UL

#define TSP_CLK_BASE_ADDR     (0x100B00)
    #define CLK_TSP_DISABLE          0x0001UL // tsp clk
    #define CLK_TSP_INVERT           0x0002UL
    #define CLK_TSP_CLK_MASK         0x000CUL
    #define CLK_TSP_CLK_216M         0x000CUL



void HAL_DSCMB_Key_Reset(void);
void HAL_DSCMB_Clk_Ctrl(void);
void HAL_DSCMB_Eng_Reset(void);
#endif
