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

#ifndef _C_M2_RIUBASE_H_
#define _C_M2_RIUBASE_H_

#define RIUBASE_M2_RIU_DBG          0x000100    //0x000100 ~ 0x0001ff
#define RIUBASE_VDMCU51             0x001000    //0x001000 ~ 0x0010ff
#define RIUBASE_VD0                 0x001100    //0x001100 ~ 0x0011ff
#define RIUBASE_VD1                 0x001200    //0x001200 ~ 0x0012ff
#define RIUBASE_VDMCU51_IRQ         0x001b00    //0x001b00 ~ 0x001bff

#endif  //_C_M2_RIUBASE_H_
