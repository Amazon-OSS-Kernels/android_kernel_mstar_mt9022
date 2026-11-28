// SPDX-License-Identifier: (GPL-2.0-only OR BSD-3-Clause)
/*
 * Copyright (c) 2020 MediaTek Inc.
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

