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


#ifndef _HAL_AESDMA_H_
#include "../../drvAESDMA.h"
#include "halAESDMA.h"
#endif

unsigned short HAL_AESDMA_TRNG(void)
{
#define OFFSET_TRNG_VALUE (0x2)
#define OFFSET_TRNG_TRIGGER (0x3)
#define DSCRMB5_BASE_ADDR (0x123C00)
    RIU[(DSCRMB5_BASE_ADDR+(OFFSET_TRNG_TRIGGER<<1))] = 1;
    while(!(RIU[(DSCRMB5_BASE_ADDR+(OFFSET_TRNG_TRIGGER<<1))] & 1));
    return RIU[(DSCRMB5_BASE_ADDR+(OFFSET_TRNG_VALUE<<1))];
}

void HAL_RSA_LoadKeyE_v2(U32 *ptr_E)
{
    U32 i;

    RIU[(RSA_BASE_ADDR+(0x22<<1))]= RSA_E_BASE_ADDR; //RSA E addr
    RIU[(RSA_BASE_ADDR+(0x20<<1))]= ((RIU[(RSA_BASE_ADDR+(0x20<<1))])|(RSA_IND32_START)); //RSA start

    //RIU[(POR_STATUS_BASE_ADDR+(0xA<<1))]=(U16)((0x0000ffff)&(U32)(ptr_E)); //write ptr_E addr to por_status(0x10050A)

    RIU[(RSA_BASE_ADDR+(0x23<<1))]= (U16)(((*(ptr_E))>>8)&0xFF00)|(((*(ptr_E))>>24)&0xFF);
    RIU[(RSA_BASE_ADDR+(0x24<<1))]= (U16)(((*(ptr_E))>>8)&0xFF)|(((*(ptr_E))<<8)&0xFF00);

    for( i = 1; i < 64; i++ )
    {
        RIU[(RSA_BASE_ADDR+(0x23<<1))]= (U16)0;
        RIU[(RSA_BASE_ADDR+(0x24<<1))]= (U16)0;
    }
}

void HAL_RSA_LoadKeyN_v2(U32 *ptr_N)
{
    U32 i;
    ptr_N += 63;

    RIU[(RSA_BASE_ADDR+(0x22<<1))]= RSA_N_BASE_ADDR; //RSA N addr
    RIU[(RSA_BASE_ADDR+(0x20<<1))]= ((RIU[(RSA_BASE_ADDR+(0x20<<1))])|(RSA_IND32_START)); //RSA start

    //RIU[(POR_STATUS_BASE_ADDR+(0xB<<1))]=(U16)((0x0000ffff)&(U32)(ptr_N)); //write ptr_N addr to por_status(0x10050B)

    for( i = 0; i < 64; i++ )
    {
        RIU[(RSA_BASE_ADDR+(0x23<<1))]= (U16)(((*(ptr_N-i))>>8)&0xFF00)|(((*(ptr_N-i))>>24)&0xFF);
        RIU[(RSA_BASE_ADDR+(0x24<<1))]= (U16)(((*(ptr_N-i))>>8)&0xFF)|(((*(ptr_N-i))<<8)&0xFF00);
    }
}



void HAL_SHA_SetByPassTable(U8 bEnable)
{
    if (bEnable == TRUE)
    {
        //Enable SHA ByPass Table, 0x8[11] = 1
        RIU[(AESDMA_BASE_ADDR+(0x08<<1))] |= 0x800;
    }
    else
    {
        //Enable SHA ByPass Table, 0x8[11] = 1
        RIU[(AESDMA_BASE_ADDR+(0x08<<1))] &= ~(0x800);
    }
}

void HAL_SHA_SetAddress(unsigned long ulongAddr)
{
    U16 u16Val = RIU[(DSCRMB67_BASE_ADDR+(0x17<<1))];

    RIU[(AESDMA_BASE_ADDR+(0x0A<<1))] = (U16)((0x0000ffff)&(ulongAddr));
    RIU[(AESDMA_BASE_ADDR+(0x0B<<1))] = (U16)(((0xffff0000)&(ulongAddr - CONFIG_MIU0_BUSADDR))>>16);
    u16Val &= (~MASK_SHA_ADDR_EXT);
    RIU[(DSCRMB67_BASE_ADDR+(0x17<<1))] = (U16)(((0xf00000000)&(ulongAddr - CONFIG_MIU0_BUSADDR))>>32)|u16Val;
}

void HAL_SHA_Start(void)
{
    // Set clk_aesdma to 288M HZ
    RIU[(AESDMACLK_BASE_ADDR+(0x19<<1))]= ((RIU[(AESDMACLK_BASE_ADDR+(0x19<<1))])&(~AESDMA_CLK_MASK));
    RIU[(AESDMACLK_BASE_ADDR+(0x19<<1))]= ((RIU[(AESDMACLK_BASE_ADDR+(0x19<<1))])|(AESDMA_CLK_DEGLITCH));

    // Set clk_miu4aesdma; Switching de-glitch Mux
    RIU[(DMA_SECURE_BASE_ADDR+(0x5f<<1))]= ((RIU[(DMA_SECURE_BASE_ADDR+(0x5f<<1))])&(~AESDMA_MIU4AES_NONXTAL));

    //Enable SHA ByPass Table, 0x8[0] = 1
    RIU[(AESDMA_BASE_ADDR+(0x08<<1))] &= ~(0x0001);
    RIU[(AESDMA_BASE_ADDR+(0x08<<1))] |= 0x0001;
}

void HAL_AESDMA_Start_FileOutEn(U8 u8AESDMAStart)
{
    // AESDMA file start
    if(u8AESDMAStart==1)
    {
        RIU[(AESDMA_BASE_ADDR+(0x50<<1))]= ((RIU[(AESDMA_BASE_ADDR+(0x50<<1))])&(~(AESDMA_CTRL_FILE_ST|AESDMA_CTRL_FOUT_EN)));
        RIU[(AESDMA_BASE_ADDR+(0x50<<1))]= ((RIU[(AESDMA_BASE_ADDR+(0x50<<1))])|(AESDMA_CTRL_FILE_ST)|(AESDMA_CTRL_FOUT_EN));
    }
    else
    {
        RIU[(AESDMA_BASE_ADDR+(0x50<<1))]= ((RIU[(AESDMA_BASE_ADDR+(0x50<<1))])&(~(AESDMA_CTRL_FILE_ST|AESDMA_CTRL_FOUT_EN)));
    }
}

void HAL_SHA_Clear_Reset(void)
{
    //SHA_Reset
    RIU[SHARNG_BASE_ADDR+(0x08<<1)]= 0x0;
    RIU[SHARNG_BASE_ADDR+(0x08<<1)]= (RIU[SHARNG_BASE_ADDR+(0x08<<1)]|(SHARNG_CTRL_SHA_RST));
    RIU[SHARNG_BASE_ADDR+(0x08<<1)]= (RIU[SHARNG_BASE_ADDR+(0x08<<1)]&(~SHARNG_CTRL_SHA_RST));
#if defined(CONFIG_MSTAR_BUILD_TEE_LOADER_DAT)
    RIU[(DMA_SECURE_BASE_ADDR+(0x79<<1))] &= ~(0x0002);
#endif
}

void HAL_AESDMA_DisableHwKey(void)
{
    // disable normal bank to use efuse key
    RIU[(DMA_SECURE_BASE_ADDR+(0x01<<1))]= ((RIU[(DMA_SECURE_BASE_ADDR+(0x01<<1))])|(REG_USE_SECRET_KEY));
}

void HAL_AESDMA_Reset(void)
{
    RIU[(AESDMA_BASE_ADDR+(0x5F<<1))] = 0;
    RIU[(AESDMA_BASE_ADDR+(0x50<<1))] = 0;
}

void HAL_AESDMA_SetEngine(U32 engine)
{
    RIU[(AESDMA_BASE_ADDR+(0x51<<1))] = engine;
}

void HAL_AESDMA_SetDecrypt(U32 decrypt)
{
    if (decrypt)
        RIU[(AESDMA_BASE_ADDR+(0x51<<1))] |= 0x0200;
}

void HAL_AESDMA_SetKey(U32* key)
{
    int i;
    if (key)
    {
        // AESDMA using SW key
        RIU[(AESDMA_BASE_ADDR+(0x5e<<1))]= ((RIU[(AESDMA_BASE_ADDR+(0x5e<<1))])& (~AESDMA_CTRL_USE_SECRET_KEY));
        for (i=0; i<8; i+=2)
        {
            RIU[(AESDMA_BASE_ADDR+((0x60+i)<<1))] = key[i>>1] & 0xFFFF;
            RIU[(AESDMA_BASE_ADDR+((0x60+i+1)<<1))] = (key[i>>1]>>16) & 0xFFFF;
        }
    }
    else
    {
        // AESDMA using HW key
        RIU[(AESDMA_BASE_ADDR+(0x5e<<1))]= ((RIU[(AESDMA_BASE_ADDR+(0x5e<<1))])|AESDMA_CTRL_USE_SECRET_KEY);
    }
}

void HAL_AESDMA_SetKeyIndex(E_AESDMA_KEYTYPE keytype, U32* key)
{
    // patch for uniform key0 ready
    RIU[(TZPC_NONPM_BASE_ADDR+(0x34<<1))] = ((RIU[(TZPC_NONPM_BASE_ADDR+(0x34<<1))])|REG_TZPC_NONPM_MSTAR_256KEY1);
    // Reset all key select
    RIU[(TZPC_NONPM_BASE_ADDR+(0x34<<1))] = ((RIU[(TZPC_NONPM_BASE_ADDR+(0x34<<1))])& (~(REG_AESDMA_KEY_SEL_MASK|REG_TZPC_NONPM_MSTAR_KEY_SEL_MASK)));
#if defined(CONFIG_MSTAR_NS_UBOOT) || defined(CONFIG_MSTAR_BUILD_TEE_LOADER_DAT)
    RIU[(AESDMA_BASE_ADDR+(0x79<<1))] = ((RIU[(AESDMA_BASE_ADDR+(0x79<<1))])& (~DMA_SECURE_CTRL_AES_SECRET_KEY_MASK));
#else
    RIU[(AESDMA_BASE_ADDR+(0x5e<<1))]= ((RIU[(AESDMA_BASE_ADDR+(0x5e<<1))])&(~(AESDMA_CTRL_USE_SECRET_KEY|AESDMA_CTRL_RESERVE)));
#endif
    RIU[DSCRMB67_BASE_ADDR] = RIU[DSCRMB67_BASE_ADDR] & (~REG_DMAKEY_INDEX_MASK);
    RIU[(AESDMA_BASE_ADDR+(0x5d<<1))] = ((RIU[(AESDMA_BASE_ADDR+(0x5d<<1))]) & (~(AESDMA_CTRL_192KEY_EN|AESDMA_CTRL_256KEY_EN)));

    if( keytype == E_AESDMA_EFUSEKEY0)
    {
        // AESDMA using HW key
#if defined(CONFIG_MSTAR_NS_UBOOT) || defined(CONFIG_MSTAR_BUILD_TEE_LOADER_DAT)
        RIU[(AESDMA_BASE_ADDR+(0x79<<1))]= ((RIU[(AESDMA_BASE_ADDR+(0x79<<1))])|DMA_SECURE_CTRL_AES_SECRET_KEY1);
#else
        RIU[(AESDMA_BASE_ADDR+(0x5e<<1))]= ((RIU[(AESDMA_BASE_ADDR+(0x5e<<1))])|AESDMA_CTRL_USE_SECRET_KEY);
#endif
    }
    else if( keytype == E_AESDMA_EFUSEKEY1)
    {
#if defined(CONFIG_MSTAR_NS_UBOOT) || defined(CONFIG_MSTAR_BUILD_TEE_LOADER_DAT)
        RIU[(AESDMA_BASE_ADDR+(0x79<<1))]= ((RIU[(AESDMA_BASE_ADDR+(0x79<<1))])|DMA_SECURE_CTRL_AES_SECRET_KEY2);
#else
        RIU[(AESDMA_BASE_ADDR+(0x5e<<1))]= ((RIU[(AESDMA_BASE_ADDR+(0x5e<<1))])|AESDMA_CTRL_USE_SECRET_KEY|AESDMA_CTRL_RESERVE);
#endif
    }
    else if( keytype == E_AESDMA_EFUSE256KEY0)
    {
        RIU[(TZPC_NONPM_BASE_ADDR+(0x34<<1))] = ((RIU[(TZPC_NONPM_BASE_ADDR+(0x34<<1))])&(~REG_AESDMA_UNIFORM_KEY));
        // AESDMA using HW key
        RIU[DSCRMB67_BASE_ADDR] = RIU[DSCRMB67_BASE_ADDR] | KSLOT_INDEX_HW_EFUSE256KEY0;
        // polling key status
        RIU[(AESDMA_BASE_ADDR+(0x5d<<1))] = RIU[(AESDMA_BASE_ADDR+(0x5d<<1))] | AESDMA_CTRL_256KEY_EN;
    }
    else if( keytype == E_AESDMA_EFUSE256KEY1)
    {
        RIU[(TZPC_NONPM_BASE_ADDR+(0x34<<1))] = ((RIU[(TZPC_NONPM_BASE_ADDR+(0x34<<1))])&(~REG_AESDMA_UNIFORM_KEY));
        // AESDMA using HW key
        RIU[DSCRMB67_BASE_ADDR] = RIU[DSCRMB67_BASE_ADDR] | KSLOT_INDEX_HW_EFUSE256KEY1;
        // polling key status
        RIU[(AESDMA_BASE_ADDR+(0x5d<<1))] = RIU[(AESDMA_BASE_ADDR+(0x5d<<1))] | AESDMA_CTRL_256KEY_EN;
    }
    else if( keytype == E_AESDMA_UNIFORMKEY0)
    {
        // Assigned Uniform Key to AESDMA
        // Use Uniform Key 0
        RIU[(TZPC_NONPM_BASE_ADDR+(0x34<<1))] = ((RIU[(TZPC_NONPM_BASE_ADDR+(0x34<<1))])|(REG_TZPC_NONPM_MSTAR_KEY0|REG_AESDMA_UNIFORM_KEY));
        // AESDMA using HW key
        RIU[DSCRMB67_BASE_ADDR] = RIU[DSCRMB67_BASE_ADDR] | KSLOT_INDEX_HW_UNIFORMKEY;
        // polling key status
        while((RIU[(TZPC_NONPM_BASE_ADDR+(0x35<<1))]&MASTER_KEY0_VALID_STATUS) != MASTER_KEY0_VALID_STATUS);
        RIU[(AESDMA_BASE_ADDR+(0x5d<<1))] = RIU[(AESDMA_BASE_ADDR+(0x5d<<1))] | REG_AESDMA_KSLOT_PARA_SRAM_INIT_DONE;
    }
    else if( keytype == E_AESDMA_UNIFORMKEY1)
    {
        // Assigned Uniform Key to AESDMA
        // Use Uniform Key 1
        RIU[(TZPC_NONPM_BASE_ADDR+(0x34<<1))] = ((RIU[(TZPC_NONPM_BASE_ADDR+(0x34<<1))])|(REG_TZPC_NONPM_MSTAR_KEY1|REG_AESDMA_UNIFORM_KEY));
        // AESDMA using HW key
        RIU[DSCRMB67_BASE_ADDR] = RIU[DSCRMB67_BASE_ADDR] | KSLOT_INDEX_HW_UNIFORMKEY;
        // polling key status
        while((RIU[(TZPC_NONPM_BASE_ADDR+(0x35<<1))]&MASTER_KEY1_VALID_STATUS) != MASTER_KEY1_VALID_STATUS);
        RIU[(AESDMA_BASE_ADDR+(0x5d<<1))] = RIU[(AESDMA_BASE_ADDR+(0x5d<<1))] | REG_AESDMA_KSLOT_PARA_SRAM_INIT_DONE;
    }
    else if( keytype == E_AESDMA_UNIFORM256KEY0)
    {
        RIU[(TZPC_NONPM_BASE_ADDR+(0x34<<1))] = ((RIU[(TZPC_NONPM_BASE_ADDR+(0x34<<1))])|(REG_AESDMA_UNIFORM_KEY));
        // AESDMA using HW key
        RIU[DSCRMB67_BASE_ADDR] = RIU[DSCRMB67_BASE_ADDR] | KSLOT_INDEX_HW_UNIFORMKEY;
        // polling key status
        while((RIU[(TZPC_NONPM_BASE_ADDR+(0x35<<1))]&MASTER_256KEY0_VALID_STATUS) != MASTER_256KEY0_VALID_STATUS);
        RIU[(AESDMA_BASE_ADDR+(0x5d<<1))] = RIU[(AESDMA_BASE_ADDR+(0x5d<<1))] | REG_AESDMA_KSLOT_PARA_SRAM_INIT_DONE | AESDMA_CTRL_256KEY_EN;
    }
    else if( keytype == E_AESDMA_UNIFORM256KEY1)
    {
        RIU[(TZPC_NONPM_BASE_ADDR+(0x34<<1))] = ((RIU[(TZPC_NONPM_BASE_ADDR+(0x34<<1))])|(REG_TZPC_NONPM_MSTAR_256KEY1|REG_AESDMA_UNIFORM_KEY));
        // AESDMA using HW key
        RIU[DSCRMB67_BASE_ADDR] = RIU[DSCRMB67_BASE_ADDR] | KSLOT_INDEX_HW_UNIFORMKEY;
        // polling key status
        while((RIU[(TZPC_NONPM_BASE_ADDR+(0x35<<1))]&MASTER_256KEY1_VALID_STATUS) != MASTER_256KEY1_VALID_STATUS);
        RIU[(AESDMA_BASE_ADDR+(0x5d<<1))] = RIU[(AESDMA_BASE_ADDR+(0x5d<<1))] | REG_AESDMA_KSLOT_PARA_SRAM_INIT_DONE | AESDMA_CTRL_256KEY_EN;
    }
    else
    {
        int i;
        if( key == NULL )
        {
            for (i=0; i<8; i+=2)
            {
                RIU[(AESDMA_BASE_ADDR+((0x60+i)<<1))] = 0x0;
                RIU[(AESDMA_BASE_ADDR+((0x60+i+1)<<1))] = 0x0;
            }
        }
        else if( keytype == E_AESDMA_SW256KEY )
        {
            int j;
            for (i=0; i<8; i+=2)
            {
                RIU[(AESDMA_BASE_ADDR+((0x60+i)<<1))] = key[i>>1] & 0xFFFF;
                RIU[(AESDMA_BASE_ADDR+((0x60+i+1)<<1))] = (key[i>>1]>>16) & 0xFFFF;
            }
            for (j=0; j<8; i+=2, j+=2)
            {
#if defined(CONFIG_MSTAR_NS_UBOOT) || defined(CONFIG_MSTAR_BUILD_TEE_LOADER_DAT)
                RIU[(DSCRMB4_BASE_ADDR+((0x07+j)<<1))] = key[i>>1] & 0xFFFF;
                RIU[(DSCRMB4_BASE_ADDR+((0x07+j+1)<<1))] = (key[i>>1]>>16) & 0xFFFF;
#else
                RIU[(DSCRMB4_BASE_ADDR+((0x60+j)<<1))] = key[i>>1] & 0xFFFF;
                RIU[(DSCRMB4_BASE_ADDR+((0x60+j+1)<<1))] = (key[i>>1]>>16) & 0xFFFF;
#endif
            }
            RIU[(AESDMA_BASE_ADDR+(0x5d<<1))] = RIU[(AESDMA_BASE_ADDR+(0x5d<<1))] | AESDMA_CTRL_256KEY_EN;
        }
        else
        {
            for (i=0; i<8; i+=2)
            {
                RIU[(AESDMA_BASE_ADDR+((0x60+i)<<1))] = key[i>>1] & 0xFFFF;
                RIU[(AESDMA_BASE_ADDR+((0x60+i+1)<<1))] = (key[i>>1]>>16) & 0xFFFF;
            }
        }
    }
}

unsigned int HAL_SYS_Query(E_SYS_QUERY query, unsigned int* result)
{
    switch(query)
    {
        case E_SYS_QUERY_MOBF_KEY_SAVED:
        {
            *result = RIU[(TZPC_PM_BASE_ADDR+(0x02<<1))] & 0x0FU;
            return TRUE;
        }
        case E_SYS_QUERY_MOBF_ENABLED:
        {
            *result = RIU[(MIU_BASE_ADDR+(0x15<<1))] & (0x1U << 15);
            return TRUE;
        }
        case E_SYS_QUERY_TRNG_KEY_SAVED:
        {
            *result = RIU[(STR_PM_BASE_ADDR+(0x22<<1))] & (0x1U << 0);
            return TRUE;
        }
        default:
        {
            return FALSE;
        }
    }
    return FALSE;
}

// use a random key which is different in each boot
void HAL_AESDMA_EnableRNGKey(void)
{
    // STR_PM, reg_hmac_auth = 1
    // mapping efuse key to RNG key
    RIU[(STR_PM_BASE_ADDR+(0x20<<1))]= ((RIU[(STR_PM_BASE_ADDR+(0x20<<1))])| 0x1U);

    // AESDMA using HW key
    RIU[(AESDMA_BASE_ADDR+(0x5e<<1))]= ((RIU[(AESDMA_BASE_ADDR+(0x5e<<1))])|AESDMA_CTRL_USE_SECRET_KEY);
}

void HAL_AESDMA_DisableRNGKey(void)
{
    // STR_PM, reg_hmac_auth = 0
    // disable mapping efuse key to RNG key
    RIU[(STR_PM_BASE_ADDR+(0x20<<1))]= ((RIU[(STR_PM_BASE_ADDR+(0x20<<1))]) & (~0x1U));
}

void HAL_AESDMA_ClearRNGKey(void)
{
    // STR_PM, reg_trng_saved_key_clean = 1
    // clear RNG key to ensure next time use different key
    RIU[(STR_PM_BASE_ADDR+(0x22<<1))]= ((RIU[(STR_PM_BASE_ADDR+(0x22<<1))]) | (0x1U << 4));
}

#if defined(CONFIG_SUPPORT_AESEXT) && (CONFIG_SUPPORT_AESEXT == 1)
void HAL_AESDMA_SetIV(U32* iv)
{
    int i;
    if (iv != NULL)
    {
        // SW IV
        for (i=0; i<8; i+=2)
        {
            RIU[(AESDMA_BASE_ADDR+((0x68+i)<<1))] = iv[i>>1] & 0xFFFF;
            RIU[(AESDMA_BASE_ADDR+((0x68+i+1)<<1))] = (iv[i>>1]>>16) & 0xFFFF;
        }
    }
    else
    {
        // Zero IV
        for (i=0; i<8; i+=2)
        {
            RIU[(AESDMA_BASE_ADDR+((0x68+i)<<1))] = 0x0000;
            RIU[(AESDMA_BASE_ADDR+((0x68+i+1)<<1))] = 0x0000;
        }
    }
}

void HAL_AESDMA_WB2DMAEnable(void)
{
    RIU[(DMA_SECURE_BASE_ADDR+(0x79<<1))]= ((RIU[(DMA_SECURE_BASE_ADDR+(0x79<<1))])|(DMA_SECURE_CTRL_WB2DMA_R_EN|DMA_SECURE_CTRL_WB2DMA_W_EN));
}
#endif

void HAL_AESDMA_SetFileInAddr(unsigned long addr)
{
    U16 u16Val = RIU[(DSCRMB67_BASE_ADDR+(0x16<<1))];

    RIU[(AESDMA_BASE_ADDR+(0x52<<1))] = addr & 0xFFFF;
    RIU[(AESDMA_BASE_ADDR+(0x53<<1))] = (addr>>16) & 0xFFFF;
    u16Val &= (~MASK_AESDMA_FILEIN_ADDR_EXT);
    RIU[(DSCRMB67_BASE_ADDR+(0x16<<1))] = (((addr>>AESDMA_FILEIN_ADDR_EXT_SHIFTBIT) & MASK_AESDMA_FILEIN_ADDR_EXT) | u16Val);
}

void HAL_AESDMA_SetFileOutAddr(unsigned long addr)
{
    U16 u16Val = RIU[(DSCRMB67_BASE_ADDR+(0x16<<1))];

    RIU[(AESDMA_BASE_ADDR+(0x56<<1))] = addr & 0xFFFF;
    RIU[(AESDMA_BASE_ADDR+(0x57<<1))] = (addr>>16) & 0xFFFF;
    u16Val &= (~MASK_AESDMA_FILEOUT_SADDR_EXT);
    RIU[(DSCRMB67_BASE_ADDR+(0x16<<1))] = (((addr>>AESDMA_FILEOUT_SADDR_EXT_SHIFTBIT) & MASK_AESDMA_FILEOUT_SADDR_EXT) | u16Val);
}

void HAL_AESDMA_SetFileSize(U32 len)
{
    RIU[(AESDMA_BASE_ADDR+(0x54<<1))] = len & 0xFFFF;
    RIU[(AESDMA_BASE_ADDR+(0x55<<1))] = (len>>16) & 0xFFFF;
}

U32 HAL_AESDMA_IsFinished(void)
{
//    RIU[(0x1012+(0x74<<1))] = 0x1234;
    return RIU[(AESDMA_BASE_ADDR+(0x7F<<1))] & 0x0001;
}
