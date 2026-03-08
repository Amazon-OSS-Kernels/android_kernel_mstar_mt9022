/* SPDX-License-Identifier: (GPL-2.0-only OR BSD-3-Clause) */
/*
 * Copyright (c) 2020 MediaTek Inc.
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
