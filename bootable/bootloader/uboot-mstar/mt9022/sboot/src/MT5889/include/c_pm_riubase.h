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

//************************************************************
//***             RIU Base address of each IP              ***
//***                (2 Byte address [23:0])               ***
//************************************************************

#ifndef _C_PM_RIUBASE_H_
#define _C_PM_RIUBASE_H_

#define RIUBASE_PM_RIU_DBG          0x000100    //0x000100 ~ 0x0001ff
#define RIUBASE_MENULOAD            0x000200    //0x000200 ~ 0x00021f
#define RIUBASE_GDMA                0x000300    //0x000300 ~ 0x0003ff
#define RIUBASE_DDC                 0x000400    //0x000400 ~ 0x0004ff
#define RIUBASE_ISP                 0x000800    //0x000800 ~ 0x0008bf
#define RIUBASE_FSP                 0x0008c0    //0x0008c0 ~ 0x0008df
#define RIUBASE_QSPI                0x0008e0    //0x0008e0 ~ 0x0008ff
#define RIUBASE_PM_SLEEP            0x000e00    //0x000e00 ~ 0x000eff
#define RIUBASE_MCU                 0x001000    //0x001000 ~ 0x0010ff
#define RIUBASE_PM_CEC              0x001100    //0x001100 ~ 0x0011ff
#define RIUBASE_PM_RTC              0x001200    //0x001200 ~ 0x0012ff
#define RIUBASE_PM_RTC2             0x001300    //0x001300 ~ 0x0013ff
#define RIUBASE_PM_SAR              0x001400    //0x001400 ~ 0x0014ff
#define RIUBASE_PM_AV_LNK           0x001500    //0x001500 ~ 0x0015ff
#define RIUBASE_PM_TOP              0x001e00    //0x001e00 ~ 0x001eff
#define RIUBASE_MHL_CBUS            0x001f00    //0x001f00 ~ 0x001fff
#define RIUBASE_EFUSE               0x002000    //0x002000 ~ 0x0020ff
#define RIUBASE_IRQ                 0x002b00    //0x002b00 ~ 0x002b7f
#define RIUBASE_CACHE               0x002b80    //0x002b80 ~ 0x002bbf
#define RIUBASE_XDMIU               0x002bc0    //0x002bc0 ~ 0x002bff
#define RIUBASE_PM_MISC             0x002e00    //0x002e00 ~ 0x002eff
#define RIUBASE_PM_MHL_CBUS         0x002f00    //0x002f00 ~ 0x002fff
#define RIUBASE_WDT                 0x003000    //0x003000 ~ 0x00301f
#define RIUBASE_TIMER0              0x003020    //0x003020 ~ 0x00303f
#define RIUBASE_TIMER1              0x003040    //0x003040 ~ 0x00305f
#define RIUBASE_SEC_KEY             0x003100    //0x003100 ~ 0x0031ff
#define RIUBASE_ALBANY0             0x003200    //0x003200 ~ 0x0032ff
#define RIUBASE_ALBANY1             0x003300    //0x003300 ~ 0x0033ff
#define RIUBASE_ALBANY2             0x003400    //0x003400 ~ 0x0034ff
#define RIUBASE_DID_KEY             0x003800    //0x003800 ~ 0x0038ff
#define RIUBASE_TZPC_PM             0x003900    //0x003900 ~ 0x0039ff
#define RIUBASE_REG_PIU_MISC_0      0x003c00    //0x003c00 ~ 0x003cff
#define RIUBASE_IR                  0x003d00    //0x003d00 ~ 0x003dff

#endif  //_C_PM_RIUBASE_H_
