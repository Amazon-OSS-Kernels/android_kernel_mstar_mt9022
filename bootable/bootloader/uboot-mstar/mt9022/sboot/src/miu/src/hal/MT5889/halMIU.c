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
#include "halMIU.h"
#include "../../drv/drvMIU.h"


U16 HAL_MIU_Read2Byte( U32 u32Reg)
{
    return RIU[u32Reg];
}

U32 HAL_MIU_Read4Byte( U32 u32Reg)
{
    return ( (RIU[u32Reg] & 0xFFFF) + (RIU[(u32Reg + 0x2)] << 16) );
}

void HAL_MIU_Write2Byte( U32 u32Reg, U16 u16Value)
{
    RIU[u32Reg] = u16Value;
}

void HAL_MIU_Write2ByteBit(U32 u32Reg, BOOL bEnable, U16 u16Mask)
{
    U16 val = HAL_MIU_Read2Byte(u32Reg);
    if(val >= 0x0 && val <= 0xFFFF)
    {
        val = (bEnable) ? (val | u16Mask) : (val & ~u16Mask);
        HAL_MIU_Write2Byte(u32Reg, val);
    }
}

void HAL_MIU_Write4Byte( U32 u32Reg, U32 u32Value)
{
    RIU[u32Reg] = u32Value;
    RIU[u32Reg + 2] = (u32Value >> 16);
}

void HAL_MIU_RestoreProtect(void)
{
//TODO : chip back verify
#if 1
    U16 u16count;
    U16 u16count_all = 0;
    //Read PM Domain
    U32 volatile address = 0x0;
    U16 volatile *pdata = 0x0;
    U16 data = 0x0;

    address = HAL_MIU_Read4Byte(REG_MIU_PM_PROTECT_ARRAY_ADDR);
// IMPORTANT!!! DO NOT CHANGE SEQUENCE OF RESTORE MIU PROTECT!!!
    if( address != 0x0)
    {
        pdata = (U32 volatile *)address;
        //check data
        if(pdata[u16count_all] != 0x1234)
        {
            //DRAM Data or DRAM address has been change
            return;
        }
        u16count_all += 1;

        // Disable Protect
        HAL_MIU_Write4Byte(REG_MIU_PROTECT_EN, DISABLE);

        // Protect Dram Size
        for(u16count = 0; u16count < MIU_PROTECT_DRAM_SIZE_NUMBER; u16count++)
        {
            data = pdata[u16count + u16count_all];
            HAL_MIU_Write2Byte(REG_MIU_PROTECT_DDR_BOUND + (u16count * 2), data);
        }
        u16count_all += u16count;

        // Protect ID
        for(u16count = 0; u16count < MIU_PROTECT_ID_NUMBER; u16count++)
        {
            data = pdata[u16count + u16count_all];
            HAL_MIU_Write2Byte(REG_MIU_PROTECT0_ID0 + (u16count * 2), data);
        }
        u16count_all += u16count;
        for(u16count = 0; u16count < MIU_PROTECT_ID_GP1_NUMBER; u16count++)
        {
            data = pdata[u16count + u16count_all];
            HAL_MIU_Write2Byte(REG_MIU_PROTECT0_GROUP1_ID0 + (u16count * 2), data);
        }
        u16count_all += u16count;
        // Enable IDs
        for(u16count = 0; u16count < MIU_PROTECT_ID_ENABLE_NUMBER; u16count++)
        {
            data = pdata[u16count + u16count_all];
            HAL_MIU_Write2Byte(REG_MIU_PROTECT0_ID_ENABLE + (u16count * 2), data);
        }
        u16count_all += u16count;
        // Select ID Group
        for(u16count = 0; u16count < MIU_PROTECT_ID_GP_Select_NUMBER; u16count++)
        {
            data = pdata[u16count + u16count_all];
            HAL_MIU_Write2Byte(REG_MIU_PROTECT_GROUP_SEL + (u16count * 2), data);
        }
        u16count_all += u16count;
        // Protect Address
        for(u16count = 0; u16count < MIU_PROTECT_ADDR_NUMBER; u16count++)
        {
            data = pdata[u16count + u16count_all];
            HAL_MIU_Write2Byte(REG_MIU_PROTECT0_START + (u16count * 2), data);
        }
        u16count_all += u16count;
        //inverse
        for(u16count = 0; u16count < MIU_PROTECT_INVERSE; u16count++)
        {
            data = pdata[u16count + u16count_all];
            HAL_MIU_Write2Byte(REG_MIU_PROTECT_INVERSE + (u16count * 2), data);
        }
        u16count_all += u16count;
        // Enable Protect
        for(u16count = 0; u16count < MIU_PROTECT_ENABLE_NUMBER; u16count++)
        {
            data = pdata[u16count + u16count_all];
            HAL_MIU_Write2Byte(REG_MIU_PROTECT_EN + (u16count * 2), data);
        }
        // Clean Protect Hit Log
        HAL_MIU_Write2ByteBit(REG_MIU_PROTECT_HIE_LOG, ENABLE, REG_MIU_PROTECT_LOG_CLR);
        HAL_MIU_Write2ByteBit(REG_MIU_PROTECT_HIE_LOG, DISABLE, REG_MIU_PROTECT_LOG_CLR);
    }
#endif
    return;
}
