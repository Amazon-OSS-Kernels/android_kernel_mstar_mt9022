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
#ifndef _DRV_DSCMB_H_
#include "drvDSCMB.h"
#endif

void DSCMB_ClearSRAM(void)
{
    HAL_DSCMB_Clk_Ctrl();
    HAL_DSCMB_Eng_Reset();
    HAL_DSCMB_Key_Reset();
}

