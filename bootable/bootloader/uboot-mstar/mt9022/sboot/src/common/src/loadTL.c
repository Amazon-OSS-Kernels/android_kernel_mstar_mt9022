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

#include "common.h"
#include "loadTL.h"
#include "../seal/src/drvSEAL.h"
#include "../aesdma/src/drvAESDMA.h"
#if defined(CONFIG_MSTAR_ROM_BOOT_WITH_EMMC_FLASH)
#include "../mmc/inc/common/eMMC.h"
#elif defined(CONFIG_MSTAR_ROM_BOOT_WITH_NAND_FLASH)
#include "../nand/inc/common/drvNAND.h"
extern U32 drvNAND_LoadBLOffsetDma(U8* pu8DMAAddr, U32 u32_Offset, U32 u32_Size);
#endif
#define TL_HEADER_MAGIC "TLDR"
ST_HEADER_t gTLHeader;
ST_HEADER_t* gTLHeaderAddr=&gTLHeader;

static void *_memcpy(void *d, void *s, unsigned int n)
{
    int *dest = (int*)d;
    int *src = (int*)s;
    char *source_char = NULL;
    char *dst_char = NULL;
    int wordnum = n >> 2;
    int slice = n & 0x03;

    if(((unsigned int)s & 0x00000003)==0 && ((unsigned int)d & 0x00000003)==0)//Check if both of d and s are aligned to 4byte
    {
        while (wordnum-- > 0)
        {
            *dest++ = *src++;
        }
    }
    else//either d or s is not aligned to 4byte
    {
        slice = n;
    }

    source_char = (char*)src;
    dst_char = (char*)dest;
    while (slice-- > 0)
    {
        *(dst_char++) = *(source_char++);
    }
    return d;
}

static int _memcmp(const void * cs,const void * ct, unsigned int count)
{
    const unsigned char *su1, *su2;
    int res = 0;

    for( su1 = cs, su2 = ct; 0 < count; ++su1, ++su2, count--)
        res |= (*su1 ^ *su2);
    return res;
}

unsigned int LoadTLHeader(ST_HEADER_t *addr, unsigned int byteCount, unsigned int blk_offset)
{

    U32 * key = NULL;

#if defined(CONFIG_MSTAR_ROM_BOOT_WITH_EMMC_FLASH)
    if(eMMC_ST_SUCCESS != eMMC_LoadImages(addr, byteCount, blk_offset))
    {
        return FALSE;
    }
#elif defined(CONFIG_MSTAR_ROM_BOOT_WITH_NAND_FLASH)
    if(UNFD_ST_SUCCESS != drvNAND_Load2ndBL(addr, byteCount))
    {
        return FALSE;
    }
#endif
    _memcpy(&gTLHeader, addr, sizeof(ST_HEADER_t));
#if defined(CONFIG_SHA384)
    if(!MDrv_AESDMA_SecureMain_SHA384_SWKey((unsigned int)&gTLHeader, sizeof(ST_HEADER_t)-SIGNATURE_LEN, (unsigned int)gTLHeader.charSignature, 1, key))
#else
    if(!MDrv_AESDMA_SecureMain((unsigned int)&gTLHeader, sizeof(ST_HEADER_t)-SIGNATURE_LEN, (unsigned int)gTLHeader.charSignature, 1))
#endif
    {
        return FALSE;
    }
#if (TL_FORMATVER==2)
#if defined(CONFIG_DECRYPT_BY_TLAESKEY)
    extern unsigned char AES_TLENC[];
    extern unsigned char* gInitialVec[];
    unsigned char* Buff = gTLHeaderAddr;
    LDR_REVERSE(AES_TLENC,TL_KEYLEN);
    if(!MDrv_AESDMA_Decrypt_Ext(((unsigned int)Buff)+TL_ADDVERLEN, ((unsigned int)Buff)+TL_ADDVERLEN, sizeof(ST_HEADER)-TL_ADDVERLEN ,AESDMA_ENGINE_CBC, TL_KEYLEN == 16?E_AESDMA_SWKEY:E_AESDMA_SW256KEY, AES_TLENC, gInitialVec))
    {
        return FALSE;
    }
#else
    #error "CONFIG_DECRYPT_BY_TLAESKEY has to be enabled."
#endif
#endif
    // make sure binary is really TL header
    if ( 0 != _memcmp( gTLHeader.header.magicID, TL_HEADER_MAGIC, 4) )
    {
        return FALSE;
    }
    //Check if addr is after secure_range_start
    if(gTLHeader.header.loadAddrL < gTLHeader.header.secureRangeAddrL)
    {
        return FALSE;
    }
    //Check if body_size is less than secureRangeSize
    if(gTLHeader.header.body_size + sizeof(ST_HEADER_t) + 0x400 > gTLHeader.header.secureRangeSize)
    {
        return FALSE;
    }
    return TRUE;
}

void SetTLHeaderAddr(void *addr)
{
    gTLHeaderAddr=addr;
}

unsigned int GetSecureRangeAddrLFromTLHeader(void)
{
    return gTLHeaderAddr->header.secureRangeAddrL;
}

unsigned int GetSecureRangeAddrHFromTLHeader(void)
{
    return gTLHeaderAddr->header.secureRangeAddrH;
}

unsigned int GetSecureRangeSizeFromTLHeader(void)
{
    return gTLHeaderAddr->header.secureRangeSize;
}

unsigned int GetLoadAddrLFromTLHeader(void)
{
    return gTLHeaderAddr->header.loadAddrL;
}

unsigned int GetRunAddrFromTLHeader(void)
{
    return gTLHeaderAddr->header.loadAddrL+gTLHeaderAddr->header.runAddrOffset;
}

unsigned int GetBody_sizeFromTLHeader(void)
{
    return gTLHeaderAddr->header.body_size;
}

unsigned int GetCusVerFromTLHeader(void)
{
    return gTLHeaderAddr->header.cusVer;
}

unsigned int GetArgAddrLFromTLHeader(void)
{
    return gTLHeaderAddr->header.argAddrL;
}
