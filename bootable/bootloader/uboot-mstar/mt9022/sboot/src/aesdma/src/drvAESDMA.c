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


#ifndef _DRV_AESDMA_H_
#include "drvAESDMA.h"
//#include "../../common/src/common_print.h"
#ifdef CONFIG_MSTAR_M5321
#ifndef U32
#define U32  unsigned int
#endif
#ifndef U16
#define U16  unsigned short
#endif
#ifndef U8
#define U8   unsigned char
#endif
#ifndef S32
#define S32  signed int
#endif
#ifndef S16
#define S16  signed short
#endif
#ifndef S8
#define S8   signed char
#endif
#else
#include "../../mmc/inc/api/drv_eMMC.h"
#endif
#endif

extern unsigned int _ld_TEE_LDR_auth_pub;

static U32 SECURE_RSA_OUT_BUFFER[RSA_SIGNATURE_LEN/sizeof(U32)] = {0x0};
#if (defined(CONFIG_SHA384) && (CONFIG_SHA384 == 1))
static U32 SECURE_SHA_OUT_BUFFER[SHA384_DIGEST_SIZE/sizeof(U32)] = {0x0};
#else
static U32 SECURE_SHA_OUT_BUFFER[SHA256_DIGEST_SIZE/sizeof(U32)] = {0x0};
#endif

#if (defined(CONFIG_SHA384) && (CONFIG_SHA384 == 1))
const U32 u32Padding1_SHA384[] = { 0x05000430, 0x03040202, 0x86480165, 0x0d060960, 0x00304130 };
const U32 u32Padding2_SHA384 = 0x0001ffff ;
#endif
static const U32 u32Padding1[] = { 0x05000420, 0x03040201, 0x86480165, 0x0d060960, 0x00303130 };
static const U32 u32Padding2 =  0x0001ffff;

U32 SECURE_WB_FIFO_OUT_BUFFER[0x1000/sizeof(U32)] = {0x0};
U32 RSAext_public_N[64] = {0};

#define MAGIC_UBOOT (0x544f4255)


void MDrv_AESDMA_SecureAuthen(U32 u32SHAInBuf, U32 u32Size, U32 u32RSAInBuf, U32 u32SHAOutBuf, U32 u32RSAOutBuf, U32 u32SramSel)
{
    U32 i;
    U32 *ptr_SHAIn = (U32 *)(u32SHAInBuf);
    U32 *ptr_RSAext = (U32 *)(SECURE_WB_FIFO_OUT_ADDRESS);
    U32 *ptr_RSAIn = (U32 *)(u32RSAInBuf);
    U32 *ptr_RSAOut=(U32 *)(u32RSAOutBuf);
    U32 *ptr_RSAextE=0;
    U32 *ptr_RSAextN=0;
    U32 WFIFO_times = u32Size / 16;//the cycle of XIU read/write
    U32 RFIFO_times = 0;
    U32 WFIFO_len,RFIFO_len;
    U32 WFIFO_offset=0;
    U32 RFIFO_offset=0;


#ifdef CONFIG_MSTAR_MUJI  //RSA_KEY TO DRAM
    if (u32SramSel == 0)
    {
        //ptr_RSAextE = (U32 *)(0x20208100);
        //ptr_RSAextN = (U32 *)(0x20208000);
        ptr_RSAextE = (U32 *)(0x20010100);
        ptr_RSAextN = (U32 *)(0x20010000);
    }
    else
    {
        ptr_RSAextE = (U32 *)(CONFIG_EMMC_BASE_ADDRESS+((U32)RIU[(POR_STATUS_BASE_ADDR+(0xA<<1))]));
        ptr_RSAextN = (U32 *)(CONFIG_EMMC_BASE_ADDRESS+((U32)RIU[(POR_STATUS_BASE_ADDR+(0xB<<1))]));
    }
#else
    ptr_RSAextE = (U32 *)(CONFIG_EMMC_BASE_ADDRESS+((U32)RIU[(POR_STATUS_BASE_ADDR+(0xA<<1))]));
    ptr_RSAextN = (U32 *)(CONFIG_EMMC_BASE_ADDRESS+((U32)RIU[(POR_STATUS_BASE_ADDR+(0xB<<1))]));
#endif

    //SECURE_DEBUG(SECURE_DEBUG_REG, 0x0003);

    HAL_RSA_ClearInt();

    HAL_RSA_Reset();

    while (( HAL_RSA_GetStatus() & RSA_STATUS_RSA_BUSY ) != 0);

    //SECURE_DEBUG(SECURE_DEBUG_REG, 0x0004);

    HAL_RSA_Ind32Ctrl(1);//ind32_ctrl=0xE0

    HAL_RSA_LoadSiganature(ptr_RSAIn);

    HAL_RSA_LoadKeyE(ptr_RSAextE);
#ifdef CONFIG_MSTAR_MUJI //RSA_KEY TO DRAM
    if (u32SramSel == 0)
    {
        HAL_RSA_LoadKeyNInverse(ptr_RSAextN);
    }
    else
    {
        HAL_RSA_LoadKeyN(ptr_RSAextN);
    }
#else
    HAL_RSA_LoadKeyN(ptr_RSAextN);
#endif



    HAL_RSA_SetKeyLength(0x3F);

    HAL_RSA_SetKeyType(0,1);//sw key, public key

    HAL_RSA_ExponetialStart();

    //SECURE_DEBUG(SECURE_DEBUG_REG, 0x0005);

    HAL_SHA_Reset();

    HAL_SHA_SetLength(u32Size);

    HAL_AESDMA_SetXIULength(u32Size);

    HAL_SHA_SelMode(1);//sha256

    HAL_AESDMA_FileOutEnable(0);

    HAL_AESDMA_Start(0);

#if (defined(CONFIG_SUPPORT_AESIMI) && (CONFIG_SUPPORT_AESIMI == 1))
if( HAL_AESDMA_CapAESIMI() == TRUE )
{
    if(u32SramSel==1)
        HAL_AESDMA_FileRWIMI((U8)0x1, u32SHAInBuf);
    else
        HAL_AESDMA_FileRWIMI((U8)0x0, u32SHAInBuf);

    HAL_AESDMA_Start(1);
}
else
#endif
{
    if(u32SramSel==0)
    {
        HAL_AESDMA_SetFileinAddr(u32SHAInBuf);
    }

    HAL_AESDMA_Start(1);

    if(u32SramSel==1)
    {
        //read XIU status
        while((XIU[0x8] & XIU_STATUS_W_RDY) == 0);

        //SECURE_DEBUG(SECURE_DEBUG_REG, 0x0006);

        while( (WFIFO_times != 0) || (RFIFO_times != 0) )
        {
            WFIFO_len = (XIU[0x8]&XIU_STATUS_W_LEN)>>4;

            if((XIU[0x8] & XIU_STATUS_W_RDY) == 1)
            {
                for( i = 0; i < WFIFO_len; i++ )
                {
                    XIU[0x0] = *(ptr_SHAIn + ((i+WFIFO_offset)*0x4) + 0x0);
                    XIU[0x1] = *(ptr_SHAIn + ((i+WFIFO_offset)*0x4) + 0x1);
                    XIU[0x2] = *(ptr_SHAIn + ((i+WFIFO_offset)*0x4) + 0x2);
                    XIU[0x3] = *(ptr_SHAIn + ((i+WFIFO_offset)*0x4) + 0x3);
                }
                WFIFO_offset += WFIFO_len;
                WFIFO_times -= WFIFO_len;
            }

            RFIFO_len = (XIU[0x8]&XIU_STATUS_R_LEN)>>12;

            //pop FIFO out
            if(((XIU[0x8] & XIU_STATUS_R_RDY)>>8) == 1)
            {
                for( i = 0; i < RFIFO_len; i++)
                {
                    *(ptr_RSAext + ((i+RFIFO_offset)*0x4) + 0x0) = XIU[0x4];
                    *(ptr_RSAext + ((i+RFIFO_offset)*0x4) + 0x1) = XIU[0x5];
                    *(ptr_RSAext + ((i+RFIFO_offset)*0x4) + 0x2) = XIU[0x6];
                    *(ptr_RSAext + ((i+RFIFO_offset)*0x4) + 0x3) = XIU[0x7];
                }
                RFIFO_offset += RFIFO_len;
                RFIFO_times -= RFIFO_len;
            }
        }
    }
}
    //SECURE_DEBUG(SECURE_DEBUG_REG, 0x0007);

    while(( HAL_AESDMA_GetStatus() & AESDMA_CTRL_DMA_DONE ) == 0);

    while(( HAL_SHA_GetStatus() & SHARNG_CTRL_SHA_READY ) == 0);

    //SECURE_DEBUG(SECURE_DEBUG_REG, 0x0008);

    HAL_SHA_Out(u32SHAOutBuf);//write sha_out to sram

    HAL_SHA_Clear();

    //SECURE_DEBUG(SECURE_DEBUG_REG, 0x0009);

    while (( HAL_SHA_GetStatus() & SHARNG_CTRL_SHA_BUSY ) != 0);

    while (( HAL_RSA_GetStatus() & RSA_STATUS_RSA_BUSY ) != 0);

    HAL_RSA_Ind32Ctrl(0);//ind32_ctrl=0xC0

    //SECURE_DEBUG(SECURE_DEBUG_REG, 0x000A);

    for( i = 0; i<(RSA_SIGNATURE_LEN/4); i++)
    {
        HAL_RSA_SetFileOutAddr(i);
        HAL_RSA_FileOutStart();
        *(ptr_RSAOut+i) = HAL_RSA_FileOut();//write rsa_out to sram
    }

    HAL_RSA_Reset();

    //SECURE_DEBUG(SECURE_DEBUG_REG, 0x000B);
}

U32 MDrv_AESDMA_SecureMain(U32 u32PlaintextAddr, U32 u32Size, U32 u32SignatureAddr, U32 u32SramSel)
{
    U32 i, j;
    U32 u32RSAInBuf;

#if (defined(AESDMA_USE_LOCAL_BUFFER) && (AESDMA_USE_LOCAL_BUFFER == 1))
    U32 *ptr_SHAOut = (U32 *)(SECURE_SHA_OUT_BUFFER);
    U32 *ptr_RSAOut = (U32 *)(SECURE_RSA_OUT_BUFFER);
#else
    U32 *ptr_SHAOut = (U32 *)(SECURE_SHA_OUT_SRAM_ADDRESS);
    U32 *ptr_RSAOut = (U32 *)(SECURE_RSA_OUT_SRAM_ADDRESS);
#endif
    U32 ret = 0;

    u32RSAInBuf = u32SignatureAddr + RSA_SIGNATURE_LEN - 4;

    //SECURE_DEBUG(SECURE_DEBUG_REG, 0x0001);

    if(u32SramSel==0)
    {
        HAL_AESDMA_DisableXIUSelectCA9();
        HAL_AESDMA_WB2DMADisable();
    }

    HAL_AESDMA_Disable();

    HAL_AESDMA_ShaFromInput();

    //SECURE_DEBUG(SECURE_DEBUG_REG, 0x0002);

    MDrv_AESDMA_SecureAuthen(u32PlaintextAddr,u32Size,u32RSAInBuf,(U32)ptr_SHAOut,(U32)ptr_RSAOut,u32SramSel);

    // compare sha256
    for(i = 0; i<(SHA256_DIGEST_SIZE/4); ++i)
    {
        ret |= (ptr_RSAOut[i] ^ ptr_SHAOut[i]);
    }

    // compare pkcs1.5 padding
    for(j = 0; j<5; ++i, ++j)
    {
        ret |= (ptr_RSAOut[i] ^ u32Padding1[j]);
    }
    for(j = 0; j<50; ++i, ++j)
    {
        ret |= (ptr_RSAOut[i] ^ 0xffffffff);
    }

    ret |= (ptr_RSAOut[i] ^ u32Padding2);

    return ret == 0 ? TRUE : FALSE;
}

#if (defined(CONFIG_SHA384) && (CONFIG_SHA384 == 1))
void MDrv_AESDMA_SecureAuthen_SHA384(U32 u32SHAInBuf, U32 u32Size, U32 u32RSAInBuf, U32 u32SHAOutBuf, U32 u32RSAOutBuf, U32 u32SramSel, U32* key)
{
    U32 i;
    U32 *ptr_SHAIn = (U32 *)(u32SHAInBuf);
    U32 *ptr_RSAext = (U32 *)(SECURE_WB_FIFO_OUT_ADDRESS);
    U32 *ptr_RSAIn = (U32 *)(u32RSAInBuf);
    U32 *ptr_RSAOut=(U32 *)(u32RSAOutBuf);
    U32 *ptr_RSAextE=0;
    U32 *ptr_RSAextN=0;
    U32 WFIFO_times = u32Size / 16;//the cycle of XIU read/write
    U32 RFIFO_times = 0;
    U32 WFIFO_len,RFIFO_len;
    U32 WFIFO_offset=0;
    U32 RFIFO_offset=0;

    if (key == NULL)
    {
        ptr_RSAextE = (U32 *)(CONFIG_EMMC_BASE_ADDRESS+((U32)RIU[(POR_STATUS_BASE_ADDR+(0xA<<1))]));
        ptr_RSAextN = (U32 *)(CONFIG_EMMC_BASE_ADDRESS+((U32)RIU[(POR_STATUS_BASE_ADDR+(0xB<<1))]));
    }
    else
    {
        ptr_RSAextN = key;
        //store RSA public key
        for( i = 0; i < 64; i++)
        {
            RSAext_public_N[i] = (*(ptr_RSAextN+63-i));
        }
        ptr_RSAextN = RSAext_public_N;
        ptr_RSAextE = key + 64;
    }

    //SECURE_DEBUG(SECURE_DEBUG_REG, 0x0003);

    HAL_RSA_ClearInt();

    HAL_RSA_Reset();

    while (( HAL_RSA_GetStatus() & RSA_STATUS_RSA_BUSY ) != 0);

    //SECURE_DEBUG(SECURE_DEBUG_REG, 0x0004);

    HAL_RSA_Ind32Ctrl(1);//ind32_ctrl=0xE0

    HAL_RSA_LoadSiganature(ptr_RSAIn);

    HAL_RSA_LoadKeyE(ptr_RSAextE);
        HAL_RSA_LoadKeyN(ptr_RSAextN);

    HAL_RSA_SetKeyLength(0x3F);

    HAL_RSA_SetKeyType(0,1);//sw key, public key

    HAL_RSA_ExponetialStart();

    //SECURE_DEBUG(SECURE_DEBUG_REG, 0x0005);

    HAL_SHA_Reset();

    HAL_SHA_SetLength(u32Size);

    HAL_AESDMA_SetXIULength(u32Size);

    HAL_SHA_SelMode(3); // sha384

    HAL_AESDMA_FileOutEnable(0);

    HAL_AESDMA_Start(0);

#if (defined(CONFIG_SUPPORT_AESIMI) && (CONFIG_SUPPORT_AESIMI == 1))
if( HAL_AESDMA_CapAESIMI() == TRUE )
{

    if(u32SramSel==1)
        // set input SRAM addr
        HAL_AESDMA_FileRWIMI((U8)0x1, u32SHAInBuf);
    else
        HAL_AESDMA_FileRWIMI((U8)0x0, u32SHAInBuf);

    HAL_AESDMA_Start(1);
}
else
#endif
{
    if(u32SramSel==0)
    {
        HAL_AESDMA_SetFileinAddr(u32SHAInBuf);
    }

    HAL_AESDMA_Start(1);

    if(u32SramSel==1)
    {
        //read XIU status
        while((XIU[0x8] & XIU_STATUS_W_RDY) == 0);

        //SECURE_DEBUG(SECURE_DEBUG_REG, 0x0006);

        while( (WFIFO_times != 0) || (RFIFO_times != 0) )
        {
            WFIFO_len = (XIU[0x8]&XIU_STATUS_W_LEN)>>4;

            if((XIU[0x8] & XIU_STATUS_W_RDY) == 1)
            {
                for( i = 0; i < WFIFO_len; i++ )
                {
                    XIU[0x0] = *(ptr_SHAIn + ((i+WFIFO_offset)*0x4) + 0x0);
                    XIU[0x1] = *(ptr_SHAIn + ((i+WFIFO_offset)*0x4) + 0x1);
                    XIU[0x2] = *(ptr_SHAIn + ((i+WFIFO_offset)*0x4) + 0x2);
                    XIU[0x3] = *(ptr_SHAIn + ((i+WFIFO_offset)*0x4) + 0x3);
                }
                WFIFO_offset += WFIFO_len;
                WFIFO_times -= WFIFO_len;
            }

            RFIFO_len = (XIU[0x8]&XIU_STATUS_R_LEN)>>12;

            //pop FIFO out
            if(((XIU[0x8] & XIU_STATUS_R_RDY)>>8) == 1)
            {
                for( i = 0; i < RFIFO_len; i++)
                {
                    *(ptr_RSAext + ((i+RFIFO_offset)*0x4) + 0x0) = XIU[0x4];
                    *(ptr_RSAext + ((i+RFIFO_offset)*0x4) + 0x1) = XIU[0x5];
                    *(ptr_RSAext + ((i+RFIFO_offset)*0x4) + 0x2) = XIU[0x6];
                    *(ptr_RSAext + ((i+RFIFO_offset)*0x4) + 0x3) = XIU[0x7];
                }
                RFIFO_offset += RFIFO_len;
                RFIFO_times -= RFIFO_len;
            }
        }
    }
}
    //SECURE_DEBUG(SECURE_DEBUG_REG, 0x0007);

    while(( HAL_AESDMA_GetStatus() & AESDMA_CTRL_DMA_DONE ) == 0);

    while(( HAL_SHA_GetStatus() & SHARNG_CTRL_SHA_READY ) == 0);

    //SECURE_DEBUG(SECURE_DEBUG_REG, 0x0008);

    HAL_SHA_Out_SHA384(u32SHAOutBuf);//write sha_out to sram

    HAL_SHA_Clear();

    //SECURE_DEBUG(SECURE_DEBUG_REG, 0x0009);

    while (( HAL_SHA_GetStatus() & SHARNG_CTRL_SHA_BUSY ) != 0);

    while (( HAL_RSA_GetStatus() & RSA_STATUS_RSA_BUSY ) != 0);

    HAL_RSA_Ind32Ctrl(0);//ind32_ctrl=0xC0

    //SECURE_DEBUG(SECURE_DEBUG_REG, 0x000A);

    for( i = 0; i<(RSA_SIGNATURE_LEN/4); i++)
    {
        HAL_RSA_SetFileOutAddr(i);
        HAL_RSA_FileOutStart();
        *(ptr_RSAOut+i) = HAL_RSA_FileOut();//write rsa_out to sram
    }

    HAL_RSA_Reset();

    //SECURE_DEBUG(SECURE_DEBUG_REG, 0x000B);
}


U32 MDrv_AESDMA_SecureMain_SHA384_SWKey(U32 u32PlaintextAddr, U32 u32Size, U32 u32SignatureAddr, U32 u32SramSel, U32* key)
{
    U32 i, j;
    U32 u32RSAInBuf;

#if (defined(AESDMA_USE_LOCAL_BUFFER) && (AESDMA_USE_LOCAL_BUFFER == 1))
    U32 *ptr_SHAOut = (U32 *)(SECURE_SHA_OUT_BUFFER);
    U32 *ptr_RSAOut = (U32 *)(SECURE_RSA_OUT_BUFFER);
#else
    U32 *ptr_SHAOut = (U32 *)(SECURE_SHA_OUT_SRAM_ADDRESS);
    U32 *ptr_RSAOut = (U32 *)(SECURE_RSA_OUT_SRAM_ADDRESS);
#endif
    U32 ret = 0;

    u32RSAInBuf = u32SignatureAddr + RSA_SIGNATURE_LEN - 4;

    //SECURE_DEBUG(SECURE_DEBUG_REG, 0x0001);

#if (defined(CONFIG_SUPPORT_AESIMI) && (CONFIG_SUPPORT_AESIMI == 1))
    if( HAL_AESDMA_CapAESIMI() == TRUE )
    {
        if(u32SramSel==0)
        {
            HAL_AESDMA_CLKtoMIU();
        }
        else
        {
            HAL_AESDMA_CLKtoIMI();
        }
    }
#endif
    if(u32SramSel==0)
    {
        HAL_AESDMA_DisableXIUSelectCA9();
        HAL_AESDMA_WB2DMADisable();
    }

    HAL_AESDMA_Disable();

    HAL_AESDMA_ShaFromInput();

    //SECURE_DEBUG(SECURE_DEBUG_REG, 0x0002);

    MDrv_AESDMA_SecureAuthen_SHA384(u32PlaintextAddr,u32Size,u32RSAInBuf,(U32)ptr_SHAOut,(U32)ptr_RSAOut,u32SramSel, key);

    {
        for(i = 0; i<(SHA384_DIGEST_SIZE/4); i++)
        {
            ret |= (ptr_RSAOut[i] ^ ptr_SHAOut[i]);
            if(ret != 0)
            {
                return FALSE;
            }
        }

        // compare pkcs1.5 padding
        for(j = 0; j<5; ++i, ++j)
        {
            ret |= (ptr_RSAOut[i] ^ u32Padding1_SHA384[j]);
            if(ret != 0)
                return FALSE;
        }
        for(j = 0; j<46; ++i, ++j)
        {
            ret |= (ptr_RSAOut[i] ^ 0xffffffff);
            if(ret != 0)
                return FALSE;
        }

        ret |= (ptr_RSAOut[i] ^ u32Padding2_SHA384);

        return ret == 0 ? TRUE : FALSE;
    }

    }

U32 MDrv_AESDMA_SecureMain_SHA384(U32 u32PlaintextAddr, U32 u32Size, U32 u32SignatureAddr, U32 u32SramSel)
    {
    return MDrv_AESDMA_SecureMain_SHA384_SWKey(u32PlaintextAddr, u32Size, u32SignatureAddr, u32SramSel, NULL);
}
#endif

void MDrv_AESDMA_ResetSource(void)
{
#if (defined(CONFIG_SUPPORT_AESIMI) && (CONFIG_SUPPORT_AESIMI == 1))
    HAL_AESDMA_CLKtoMIU();
#endif
    HAL_AESDMA_DisableXIUSelectCA9();
    HAL_AESDMA_WB2DMADisable();
}

U32 CompareMagic(U32 data, U32 stage);
U32 CompareMagic(U32 data, U32 stage)
{
    U32 magic = 0;
    if (stage==1)
        magic = MAGIC_BOOT1;
    else if (stage==2)
        magic = MAGIC_BOOT2;
    else if (stage==3)
        magic = MAGIC_BOOT3;
    else if (stage==4)
        magic = MAGIC_BOOT4;
    else if (stage==0xC)
        magic = MAGIC_CHUNK;
    else if (stage==0xF)
        magic = MAGIC_UBOOT;
    else
        return FALSE;

    return data==magic ? TRUE : FALSE;
}

static U32 UbootRamEnd = 0;
void Save_UbootRamEnd(U32 addr);
void Save_UbootRamEnd(U32 addr)
{
    UbootRamEnd = addr;
}

U32 Get_UbootRamEnd(void)
{
    return UbootRamEnd;
}
