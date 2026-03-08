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
#include "../../drvDSCMB.h"
#include "halDSCMB.h"
#endif

void HAL_DSCMB_Clk_Ctrl(void)
{
    if(RIU[(TSP_CLK_BASE_ADDR+(0x2A<<1))] & CLK_TSP_DISABLE)
    {
        RIU[(TSP_CLK_BASE_ADDR+(0x2A<<1))] =( RIU[(TSP_CLK_BASE_ADDR+(0x2A<<1))] & ~(CLK_TSP_DISABLE|CLK_TSP_INVERT|CLK_TSP_CLK_MASK)) \
                                             | CLK_TSP_CLK_216M;
    }
}

void HAL_DSCMB_KeyReset(U32 u32EngId,
                     U32 u32SlotPidFltId,
                     U32 eKeyType)
{


    RIU[(REG_DSCMB_base+(0x22<<1))] = ((1<< REG_ACPU_DSCMB_VALID) |
                                (eKeyType<< REG_ACPU_DSCMB_TYPE_SHFT) |
                                (u32SlotPidFltId << REG_ACPU_PIDFLTID_SHFT)|
                                REG_ACPU_CMD_WRITE | REG_ACPU_CMD_CLEAR)  ;


   RIU[(REG_DSCMB_base+(0x20<<1))] =  REG_ACPU_CMD_START |
                                  (u32EngId << REG_ACPU_CMD_ENG_SHIFT);

   while(((REG_DSCMB_base+(0x20<<1)) &0x1) != 0 );

}

void HAL_DSCMB_Eng_Reset(void)
{
    RIU[(REG_DSCMB_base+(0x0<<1))] &=(~(REG_DSCMB_CTRL_SW_RST));//reset DSCMB engine
    RIU[(REG_DSCMB_base+(0x0<<1))] |=(REG_DSCMB_CTRL_SW_RST);
}

void HAL_DSCMB_Key_Reset(void)
{
    U16 i, j;
    // Invalidate first tier index
    for (j = 0; j < ENG_NUM; j++)
    {
        // key reset
        for (i = 0; i < MAX_KEY; i++)
        {
            HAL_DSCMB_KeyReset(j,  i,  REG_DSCMB_KEY_TYPE_ODD);
            HAL_DSCMB_KeyReset(j,  i,  REG_DSCMB_KEY_TYPE_EVEN);
        }
    }
}

