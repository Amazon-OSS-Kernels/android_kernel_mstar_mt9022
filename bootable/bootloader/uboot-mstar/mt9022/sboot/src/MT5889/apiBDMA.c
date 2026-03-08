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

#define RIU_MAP                         0x1F200000
#define LOCAL_BDMA_REG_BASE             0x900
#define RIU                             ((unsigned short volatile *) RIU_MAP)
#define RIU8                            ((unsigned char volatile *) RIU_MAP)
#define __loader_2nd
#define __loader_2nd_bss

typedef unsigned char                   U8;
typedef unsigned int                    U16;
typedef unsigned long                   U32;
#ifndef BOOL
typedef unsigned int                    BOOL;
#endif

void __BDMA_FlashCopy2MIU0(U32 FlashPA, U32 DRAMPA, U32 Len);
void __loader_2nd __BDMA_FlashCopy2MIU0(U32 FlashPA, U32 DRAMPA, U32 Len)
{
    while (RIU8[(LOCAL_BDMA_REG_BASE + 0x02)*2] & 0x01)
    {
        // do nothing
    }
    //set source address
    RIU[(LOCAL_BDMA_REG_BASE + 0x08 )] = (U16)(FlashPA & 0x0000ffff);
    RIU[(LOCAL_BDMA_REG_BASE + 0x0A )] = (U16)(FlashPA >> 16);
    //set destination address
    RIU[(LOCAL_BDMA_REG_BASE + 0x0C )] = (U16)(DRAMPA & 0x0000ffff);
    RIU[(LOCAL_BDMA_REG_BASE + 0x0E )] = (U16)(DRAMPA >> 16);
    // set length
    RIU[(LOCAL_BDMA_REG_BASE + 0x10 )] = (U16)(Len & 0x0000ffff);
    RIU[(LOCAL_BDMA_REG_BASE + 0x12 )] = (U16)(Len >> 16);
    //increasing
    RIU8[(LOCAL_BDMA_REG_BASE + 0x06)*2] = 0x0;   //increasing

    //((DstDataWidth|Dsttype)  <<8) |(SrcDataWidth|srctype)
    RIU[(LOCAL_BDMA_REG_BASE+0x04)] = 0x4045;

    //clear status
    RIU8[(LOCAL_BDMA_REG_BASE+0x02)*2] = RIU8[(LOCAL_BDMA_REG_BASE+0x02)*2] | 0x1c;
    //fire once
    RIU8[ (LOCAL_BDMA_REG_BASE*2)] = 0x01 ;
    while(1)
    {
        if((RIU8[(LOCAL_BDMA_REG_BASE+0x02)*2] & 0x08) == 0x08)
            break;
    }
}

void __loader_2nd __BDMA_MIU0Copy2MIU0(U32 SRCPA, U32 DSTPA, U32 Len)
{
    while (RIU8[(LOCAL_BDMA_REG_BASE + 0x02)*2] & 0x01)
    {
        // do nothing
    }
    //set source address
    RIU[(LOCAL_BDMA_REG_BASE + 0x08 )] = (U16)(SRCPA & 0x0000ffff);
    RIU[(LOCAL_BDMA_REG_BASE + 0x0A )] = (U16)(SRCPA >> 16);

    //set destination address
    RIU[(LOCAL_BDMA_REG_BASE + 0x0C )] = (U16)(DSTPA & 0x0000ffff);
    RIU[(LOCAL_BDMA_REG_BASE + 0x0E )] = (U16)(DSTPA >> 16);

    // set length
    RIU[(LOCAL_BDMA_REG_BASE + 0x10 )] = (U16)(Len & 0x0000ffff);
    RIU[(LOCAL_BDMA_REG_BASE + 0x12 )] = (U16)(Len >> 16);
    //increasing
    RIU8[(LOCAL_BDMA_REG_BASE + 0x06)*2] = 0x0;   //increasing

    //((DstDataWidth|Dsttype)  <<8) |(SrcDataWidth|srctype)
    RIU[(LOCAL_BDMA_REG_BASE+0x04)] = 0x4040;

    //clear status
    RIU8[(LOCAL_BDMA_REG_BASE+0x02)*2] = RIU8[(LOCAL_BDMA_REG_BASE+0x02)*2] | 0x1c;
    //fire once
    RIU8[ (LOCAL_BDMA_REG_BASE*2)] = 0x01 ;
    while(1)
    {
        if((RIU8[(LOCAL_BDMA_REG_BASE+0x02)*2] & 0x08) == 0x08)
            break;
    }
}
