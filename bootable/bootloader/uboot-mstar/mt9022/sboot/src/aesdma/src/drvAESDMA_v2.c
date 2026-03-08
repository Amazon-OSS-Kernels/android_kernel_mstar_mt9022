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
//#include "halAESDMA.h"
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
#ifndef NULL
#define NULL   (0)
#endif
#else
#include "../../mmc/inc/api/drv_eMMC.h"
#endif

#endif

#if defined(CONFIG_RPMB_AES256)
#define ROOT_KEY_LEN 16
#define AES256_KEY_LEN 32
#endif

extern unsigned int _CONFIG_SRAM_START_ADDRESS,_CONFIG_SRAM_SIZE;

static U32 SECURE_RSA_OUT_BUFFER[RSA_SIGNATURE_LEN/sizeof(U32)] = {0x0};
#if (defined(CONFIG_SHA384) && (CONFIG_SHA384 == 1))
static U32 SECURE_SHA_OUT_BUFFER[SHA384_DIGEST_SIZE/sizeof(U32)] = {0x0};
#else
static U32 SECURE_SHA_OUT_BUFFER[SHA256_DIGEST_SIZE/sizeof(U32)] = {0x0};
#endif

#if (defined(CONFIG_SHA384) && (CONFIG_SHA384 == 1))
static const U32 u32Padding1[] = { 0x05000430, 0x03040202, 0x86480165, 0x0d060960, 0x00304130 };
static const U32 u32Padding2 = 0x0001ffff ;
#else
static const U32 u32Padding1[] = { 0x05000420, 0x03040201, 0x86480165, 0x0d060960, 0x00303130 };
static const U32 u32Padding2[] = { 0x0001ffff };
#endif

void MDrv_AESDMA_SecureAuthen_v2(U32 u32SHAInBuf, U32 u32Size, U32 u32RSAInBuf, U32 u32SHAOutBuf, U32 u32RSAOutBuf, U8 u8RSA_Key[260])
{
    U32 i;
    //U32 *ptr_SHAIn = (U32 *)(u32SHAInBuf);
    //U32 *ptr_RSAext = (U32 *)(SECURE_WB_FIFO_OUT_ADDRESS);
    U32 *ptr_RSAIn = (U32 *)(u32RSAInBuf);
    U32 *ptr_RSAOut=(U32 *)(u32RSAOutBuf);
    U32 *ptr_RSAextE=0;
    U32 *ptr_RSAextN=0;
    //U32 WFIFO_times = u32Size / 16;//the cycle of XIU read/write
    //U32 RFIFO_times = u32Size / 16;
    //U32 WFIFO_len,RFIFO_len;


    ptr_RSAextE = (U32 *)(u8RSA_Key+256);
    ptr_RSAextN = (U32 *)u8RSA_Key;

//    ptr_RSAextE = (U32 *)(CONFIG_EMMC_BASE_ADDRESS+((U32)RIU[(POR_STATUS_BASE_ADDR+(0xA<<1))]));
//    ptr_RSAextN = (U32 *)(CONFIG_EMMC_BASE_ADDRESS+((U32)RIU[(POR_STATUS_BASE_ADDR+(0xB<<1))]));

    //SECURE_DEBUG(SECURE_DEBUG_REG, 0x0003);

    HAL_RSA_ClearInt();

    HAL_RSA_Reset();

    while (( HAL_RSA_GetStatus() & RSA_STATUS_RSA_BUSY ) != 0);

    //SECURE_DEBUG(SECURE_DEBUG_REG, 0x0004);

    HAL_RSA_Ind32Ctrl(1);//ind32_ctrl=0xE0

    HAL_RSA_LoadSiganature(ptr_RSAIn);

    HAL_RSA_LoadKeyE_v2(ptr_RSAextE);
    HAL_RSA_LoadKeyN_v2(ptr_RSAextN);

    HAL_RSA_SetKeyLength(0x3F);

    HAL_RSA_SetKeyType(0,1);//sw key, public key

    HAL_RSA_ExponetialStart();

    //SECURE_DEBUG(SECURE_DEBUG_REG, 0x0005);

    HAL_SHA_Reset();

    HAL_SHA_SetLength(u32Size);

    HAL_AESDMA_SetXIULength(u32Size);

#if (defined(CONFIG_SHA384) && (CONFIG_SHA384 == 1))
    HAL_SHA_SelMode(3); // sha384
#else
    HAL_SHA_SelMode(1);//sha256
#endif

    //RFIFO_times = 0x0;
    HAL_AESDMA_FileOutEnable(0);

#if (defined(CONFIG_SUPPORT_AESIMI) && (CONFIG_SUPPORT_AESIMI == 1))
    HAL_AESDMA_FileRWIMI((U8)0x0, u32SHAInBuf);
#else
    HAL_AESDMA_SetFileinAddr(u32SHAInBuf);
#endif

    HAL_AESDMA_Start(0);

    HAL_AESDMA_Start(1);

    //SECURE_DEBUG(SECURE_DEBUG_REG, 0x0007);

    while(( HAL_AESDMA_GetStatus() & AESDMA_CTRL_DMA_DONE ) == 0);

    while(( HAL_SHA_GetStatus() & SHARNG_CTRL_SHA_READY ) == 0);

    //SECURE_DEBUG(SECURE_DEBUG_REG, 0x0008);

#if (defined(CONFIG_SHA384) && (CONFIG_SHA384 == 1))
    HAL_SHA_Out_SHA384(u32SHAOutBuf);
#else
    HAL_SHA_Out(u32SHAOutBuf);//write sha_out to sram
#endif

    HAL_SHA_Clear();

    //SECURE_DEBUG(SECURE_DEBUG_REG, 0x0009);

    while (( HAL_SHA_GetStatus() & SHARNG_CTRL_SHA_BUSY ) != 0);

    while (( HAL_RSA_GetStatus() & RSA_STATUS_RSA_BUSY ) != 0);

    HAL_RSA_Ind32Ctrl(0);//ind32_ctrl=0xC0

    //SECURE_DEBUG(SECURE_DEBUG_REG, 0x000A);

//    for( i = 0; i<(SHA256_DIGEST_SIZE/4); i++)
    for( i = 0; i<(RSA_SIGNATURE_LEN/4); i++)
    {
        HAL_RSA_SetFileOutAddr(i);
        HAL_RSA_FileOutStart();
        *(ptr_RSAOut+i) = HAL_RSA_FileOut();//write rsa_out to sram
    }

    HAL_RSA_Reset();

    HAL_SHA_Reset();

    HAL_AESDMA_Reset();
    //SECURE_DEBUG(SECURE_DEBUG_REG, 0x000B);
}

U32 MDrv_AESDMA_SecureMain_v2(U32 u32PlaintextAddr, U32 u32Size, U32 u32SignatureAddr, U8 u8RSA_Key[260])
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
    HAL_AESDMA_CLKtoMIU();
#endif

    HAL_AESDMA_DisableXIUSelectCA9();
    HAL_AESDMA_WB2DMADisable();

    HAL_AESDMA_Disable();

    HAL_AESDMA_ShaFromInput();

    //SECURE_DEBUG(SECURE_DEBUG_REG, 0x0002);

    MDrv_AESDMA_SecureAuthen_v2(u32PlaintextAddr,u32Size,u32RSAInBuf,(U32)ptr_SHAOut,(U32)ptr_RSAOut, u8RSA_Key);

#if (defined(CONFIG_SHA384) && (CONFIG_SHA384 == 1))
    for(i = 0; i<(SHA384_DIGEST_SIZE/4); i++)
    {
        ret |= (ptr_RSAOut[i] ^ ptr_SHAOut[i]);
    }

    // compare pkcs1.5 padding
    for(j = 0; j<5; ++i, ++j)
    {
        ret |= (ptr_RSAOut[i] ^ u32Padding1[j]);
    }
    for(j = 0; j<46; ++i, ++j)
    {
        ret |= (ptr_RSAOut[i] ^ 0xffffffff);
    }

    ret |= (ptr_RSAOut[i] ^ u32Padding2);

    return ret == 0 ? TRUE : FALSE;
#else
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

    ret |= (ptr_RSAOut[i] ^ u32Padding2[0]);

    return ret == 0 ? TRUE : FALSE;
#endif
}

U32 MDrv_AESDMA_Decrypt(U32 addr, U32 len, U8* key, U32 engine, E_AESDMA_KEYTYPE keytype)
{
    HAL_AESDMA_Reset();
    HAL_AESDMA_WB2DMADisable();
    HAL_AESDMA_SetEngine(engine);
    HAL_AESDMA_SetDecrypt(1);
    HAL_AESDMA_SetKeyIndex(keytype, (U32*)key);
    //HAL_AESDMA_SetKey((U32*)key);
    HAL_AESDMA_SetFileInAddr(addr);
    HAL_AESDMA_SetFileOutAddr(addr);
    HAL_AESDMA_SetFileSize(len);
    HAL_AESDMA_FileOutEnable(1);
    HAL_AESDMA_Start(1);
    while (!HAL_AESDMA_IsFinished());
    HAL_AESDMA_Reset();
    return TRUE;
}

U32 MDrv_AESDMA_Encrypt(U32 addr, U32 len, U8* key, U32 engine, E_AESDMA_KEYTYPE keytype)
{
    HAL_AESDMA_Reset();
    HAL_AESDMA_WB2DMADisable();
    HAL_AESDMA_SetEngine(engine);
    HAL_AESDMA_SetDecrypt(0);
    HAL_AESDMA_SetKeyIndex(keytype, (U32*)key);
    //HAL_AESDMA_SetKey((U32*)key);
    HAL_AESDMA_SetFileInAddr(addr);
    HAL_AESDMA_SetFileOutAddr(addr);
    HAL_AESDMA_SetFileSize(len);
    HAL_AESDMA_FileOutEnable(1);
    HAL_AESDMA_Start(1);
    while (!HAL_AESDMA_IsFinished());
    HAL_AESDMA_Reset();
    return TRUE;
}

#if defined(CONFIG_SUPPORT_AESEXT) && (CONFIG_SUPPORT_AESEXT == 1)
U32 MDrv_AESDMA_Decrypt_Ext(U32 inaddr, U32 outaddr, U32 len, U32 engine, E_AESDMA_KEYTYPE keytype, U8* key, U8* iv)
{
    U32 inPAaddr = inaddr;
    U32 outPAaddr = outaddr;

    HAL_AESDMA_Reset();
    MDrv_AESDMA_ResetSource();
    if( ((inaddr > (unsigned int)(&_CONFIG_SRAM_START_ADDRESS)) && (inaddr < ((unsigned int)(&_CONFIG_SRAM_START_ADDRESS) + (unsigned int)(&_CONFIG_SRAM_SIZE))))
        && ((outaddr > (unsigned int)(&_CONFIG_SRAM_START_ADDRESS)) && (outaddr < ((unsigned int)(&_CONFIG_SRAM_START_ADDRESS) + (unsigned int)(&_CONFIG_SRAM_SIZE)))) )
    {
        inPAaddr -= (unsigned int)(&_CONFIG_SRAM_START_ADDRESS);
	    outPAaddr -= (unsigned int)(&_CONFIG_SRAM_START_ADDRESS);
#if (defined(CONFIG_SUPPORT_AESIMI) && (CONFIG_SUPPORT_AESIMI == 1))
        HAL_AESDMA_CLKtoIMI();
#else
        HAL_AESDMA_WB2DMAEnable();
#endif
    }
    else
    {
#if (defined(CONFIG_SUPPORT_AESIMI) && (CONFIG_SUPPORT_AESIMI == 1))
    HAL_AESDMA_CLKtoMIU();
#else
        HAL_AESDMA_DisableXIUSelectCA9();
        HAL_AESDMA_WB2DMADisable();
#endif
    }
    HAL_AESDMA_SetEngine(engine);
    HAL_AESDMA_SetDecrypt(1);
    HAL_AESDMA_SetKeyIndex(keytype, (U32*)key);
    HAL_AESDMA_SetIV((U32*) iv);
    HAL_AESDMA_SetFileInAddr(inPAaddr);
    HAL_AESDMA_SetFileOutAddr(outPAaddr);
    HAL_AESDMA_SetFileSize(len);
    HAL_AESDMA_FileOutEnable(1);
    HAL_AESDMA_Start(1);
    while (!HAL_AESDMA_IsFinished());
    MDrv_AESDMA_ResetSource();
    HAL_AESDMA_Reset();
    return TRUE;
}

U32 MDrv_AESDMA_Encrypt_Ext(U32 inaddr, U32 outaddr, U32 len, U32 engine, E_AESDMA_KEYTYPE keytype, U8* key, U8* iv)
{
    U32 inPAaddr = inaddr;
    U32 outPAaddr = outaddr;

    HAL_AESDMA_Reset();
    MDrv_AESDMA_ResetSource();
    if( ((inaddr > (unsigned int)(&_CONFIG_SRAM_START_ADDRESS)) && (inaddr < ((unsigned int)(&_CONFIG_SRAM_START_ADDRESS) + (unsigned int)(&_CONFIG_SRAM_SIZE))))
        && ((outaddr > (unsigned int)(&_CONFIG_SRAM_START_ADDRESS)) && (outaddr < ((unsigned int)(&_CONFIG_SRAM_START_ADDRESS) + (unsigned int)(&_CONFIG_SRAM_SIZE)))) )
    {
        inPAaddr -= (unsigned int)(&_CONFIG_SRAM_START_ADDRESS);
	    outPAaddr -= (unsigned int)(&_CONFIG_SRAM_START_ADDRESS);
#if (defined(CONFIG_SUPPORT_AESIMI) && (CONFIG_SUPPORT_AESIMI == 1))
        HAL_AESDMA_CLKtoIMI();
        HAL_AESDMA_FileRWIMI((U8)0x1, inPAaddr);
#else
        HAL_AESDMA_WB2DMAEnable();
#endif
    }
    else
    {
#if (defined(CONFIG_SUPPORT_AESIMI) && (CONFIG_SUPPORT_AESIMI == 1))
    HAL_AESDMA_CLKtoMIU();
        HAL_AESDMA_FileRWIMI((U8)0x0, inPAaddr);
#else
        HAL_AESDMA_DisableXIUSelectCA9();
        HAL_AESDMA_WB2DMADisable();
#endif
    }
    HAL_AESDMA_SetEngine(engine);
    HAL_AESDMA_SetDecrypt(0);
    HAL_AESDMA_SetKeyIndex(keytype, (U32*)key);
    HAL_AESDMA_SetIV((U32*) iv);
    HAL_AESDMA_SetFileInAddr(inPAaddr);
    HAL_AESDMA_SetFileOutAddr(outPAaddr);
    HAL_AESDMA_SetFileSize(len);
    HAL_AESDMA_FileOutEnable(1);
    HAL_AESDMA_Start(1);
    while (!HAL_AESDMA_IsFinished());
    MDrv_AESDMA_ResetSource();
    HAL_AESDMA_Reset();
    return TRUE;
}
#endif

static void array_reverse(char* ary, unsigned int len)
{
    int i, j;
    char tmp;
    for (i=0, j=len-1; i<j; ++i, --j)
    {
        tmp = ary[i];
        ary[i] = ary[j];
        ary[j] = tmp;
    }
}

unsigned int MDrv_SYS_Query(E_SYS_QUERY query, unsigned int* result)
{
    return HAL_SYS_Query(query, result);
}


U32 MDrv_AESDMA_STR_CBCMAC(U32 addr, U32 len, U8* result)
{
    int i;

    if ( len % 16 != 0 )
    {
        return FALSE;
    }

    HAL_AESDMA_Reset();
    HAL_AESDMA_WB2DMADisable();
    HAL_AESDMA_SetEngine(AESDMA_ENGINE_CBC);
    HAL_AESDMA_SetDecrypt(0);
    HAL_AESDMA_EnableRNGKey();
    HAL_AESDMA_SetIV(NULL);
    HAL_AESDMA_FileOutEnable(1);

    for ( i=0 ; i<len ; i+=16 )
    {
        HAL_AESDMA_SetFileInAddr(addr + i);
        HAL_AESDMA_SetFileSize(16);
        HAL_AESDMA_SetFileOutAddr((U32)result);
        HAL_AESDMA_Start(1);
        while (!HAL_AESDMA_IsFinished());
        HAL_AESDMA_Reset();
        HAL_AESDMA_WB2DMADisable();
        HAL_AESDMA_SetEngine(AESDMA_ENGINE_CBC);
        HAL_AESDMA_SetDecrypt(0);
        HAL_AESDMA_EnableRNGKey();

        array_reverse((char*)result + CONFIG_MIU0_BUSADDR, 16);
        HAL_AESDMA_SetIV((U32*)result + CONFIG_MIU0_BUSADDR);
        HAL_AESDMA_FileOutEnable(1);
    }

    HAL_AESDMA_Reset();
    HAL_AESDMA_DisableRNGKey();
    HAL_AESDMA_ClearRNGKey();

    array_reverse((char *)result + CONFIG_MIU0_BUSADDR, 16);

    return TRUE;
}

U32 MDrv_AESDMA_GetSHA (U32 u32SrcPA, U32 u32Size, U8 eMode, U32 u32ShaOutPA)
{
    HAL_SHA_Clear_Reset();
    HAL_SHA_SetAddress (u32SrcPA);
    HAL_SHA_SetLength(u32Size);

    HAL_SHA_SelMode (eMode);

    HAL_SHA_SetByPassTable(TRUE);

    HAL_SHA_Start();

    while(( HAL_SHA_GetStatus() & SHARNG_CTRL_SHA_READY ) == 0);
    HAL_SHA_Out(u32ShaOutPA);

    HAL_SHA_Clear_Reset();
    return 0;
}

void MDrv_AESDMA_Hmac_sha256(const U8 *text, U32 text_len, const U8 *key, U32 key_len, void *digest)
{
#define SHA256_DIGEST_LENGTH 32
    U8 k_pad[65];   /* padding -
                     * key XORd with ipad
                     */

    U8 *pTemp;
    U8 tk[SHA256_DIGEST_LENGTH];
    U8 buffer[65 + SHA256_DIGEST_LENGTH];
    U32           i,j;

    /*
     * the HMAC_SHA256 transform looks like:
     *
     * SHA256(K XOR opad, SHA256(K XOR ipad, text))
     *
     * where K is an n byte key
     * ipad is the byte 0x36 repeated 64 times
     * opad is the byte 0x5c repeated 64 times
     * and text is the data being protected
     */

    /* start out by storing key in pads */
    memset( k_pad, 0, sizeof k_pad );
    memcpy( k_pad, key, key_len );

    /* XOR key with ipad and opad values */
    for ( i = 0; i < 64; i++ ) {
        k_pad[i] ^= 0x36;
    }

    /*
     * perform inner SHA256
     */

    //Store a 64-Byte space
    pTemp = (U8*)text - 64;
    memcpy( buffer, pTemp, 64 );
    memcpy( pTemp, k_pad, 64 );
    MDrv_AESDMA_GetSHA ((U32)pTemp, 64 + text_len, 1, (U32)tk);

    //Restore the 64-byte data
    memcpy( pTemp, buffer, 64 );

    /*
     * perform outer SHA256
     */
    memset( k_pad, 0, sizeof k_pad );
    memcpy( k_pad, key, key_len );
    /* XOR key with out pad values */
    for ( i = 0; i < 64; i++ ) {
        k_pad[i] ^= 0x5c;
    }

    pTemp = (U8 *)text;
    memcpy( pTemp, k_pad, 64 );

    pTemp = (U8 *)text + 64;
    //Reorder the hash value and append to the XOR Key.
    for (i = 15, j=0; j<16; i--, j++) {
        ((U16*)pTemp)[j] =  (((U16*)tk)[i] >> 8) & 0x00FF;
        ((U16*)pTemp)[j] |= (((U16*)tk)[i] << 8) & 0xFF00;
    }

    MDrv_AESDMA_GetSHA ((U32)text, 64 + SHA256_DIGEST_LENGTH, 1, (U32)tk);

    //Reordering the hash value
    pTemp = digest;
    for (i = 15, j=0; j<16; i--, j++) {
        ((U16*)pTemp)[j] =  (((U16*)tk)[i] >> 8) & 0x00FF;
        ((U16*)pTemp)[j] |= (((U16*)tk)[i] << 8) & 0xFF00;
    }
}

#define HMAC_KEY_LENGTH 32
#define DRM_ID_LEN 16
#define AES_KEY_LEN 16

// default mode
static U32 HmacKeyMode = E_AESDMA_RPMB_CIDMODE;
U32 SetHmacKeyMode(U32 u32HmacKeyMode)
{
    HmacKeyMode = u32HmacKeyMode;
    return TRUE;
}

#if defined(CONFIG_OPTEE_OPEN_SOURCE_RPMB_KEY)
#define RPMB_CID_PRV_OFFSET 9
#define RPMB_CID_CRC_OFFSET 15
#define HW_UNIQUE_KEY_LENGTH 16
//Parameter's va passed to AESDMA should de defined global, so va can be compiled in dram.
U8 string_for_mstar_gen_ext[] = "MSTAR_GEN_EXT";
U8 msgBuf[AES_KEY_LEN];
U8 cid[128];
U8 reverse_cid[AES_KEY_LEN];
U8 hwkey[HW_UNIQUE_KEY_LENGTH];

U32 optee_open_source_rpmb_key(U32 ulongKeyBufBA, U32 u32key_len)
{

	memset(msgBuf, 0, AES_KEY_LEN);
	memcpy(msgBuf, string_for_mstar_gen_ext, (sizeof(string_for_mstar_gen_ext) < AES_KEY_LEN) ? sizeof(string_for_mstar_gen_ext) : AES_KEY_LEN);

	// Get eMMC CID
	eMMC_GetCID(cid);

	/*
	 * corresponding to tee_rpmb_fs.c, tee_rpmb_key_gen
	 * PRV/CRC would be changed when doing eMMC FFU
	 * The following fields should be masked off when deriving RPMB key
	 *
	 * CID [55: 48]: PRV (Product revision)
	 * CID [07: 01]: CRC (CRC7 checksum)
	 * CID [00]: not used
	 */
	memset(cid + RPMB_CID_PRV_OFFSET, 0, 1);
	memset(cid + RPMB_CID_CRC_OFFSET, 0, 1);

	memcpy(reverse_cid, cid, AES_KEY_LEN);
	array_reverse(reverse_cid, AES_KEY_LEN);

	// Encrypt msgbuf
#if defined(CONFIG_MSTAR_NS_UBOOT) || defined(CONFIG_TEE_LOADER)
	HAL_AESDMA_Reset();
	HAL_AESDMA_WB2DMADisable();
#endif

	//Input Addr
	HAL_AESDMA_SetFileinAddr (msgBuf);

	//Output Addr, it should reduce CONFIG_MIU0_BUSADDR
	HAL_AESDMA_SetFileOutAddr (hwkey - CONFIG_MIU0_BUSADDR);

	//Data Size
	HAL_AESDMA_SetFileSize (AES_KEY_LEN);

	//If used sw key,key should be reverse due to history reason, it is different from AES algorithm.
	HAL_AESDMA_SetKeyIndex(E_AESDMA_EFUSEKEY0, 0);

	//Engine: AES Encrypt
	HAL_AESDMA_SetDecrypt(0);
	HAL_AESDMA_SetEngine (AESDMA_ENGINE_CBC);

	//iv should be reverse due to history reason, it is different from AES algorithm.
	HAL_AESDMA_SetIV((U32 *)reverse_cid);

	//Trigger
	HAL_AESDMA_Start_FileOutEn(1);

	while(( HAL_AESDMA_GetStatus() & AESDMA_CTRL_DMA_DONE ) == 0);

#if defined(CONFIG_MSTAR_NS_UBOOT) || defined(CONFIG_TEE_LOADER)
	HAL_AESDMA_Reset();
	HAL_AESDMA_WB2DMADisable();
#endif

	//Use hmac_sha256 to derive rpmb key
	MDrv_AESDMA_Hmac_sha256(cid, AES_KEY_LEN, hwkey, AES_KEY_LEN, (U8 *)(ulongKeyBufBA));

	//rpmb key need reverse to corrsponding tee_rpmb_fs.c, due to data struct inversed
	array_reverse((U8 *)(ulongKeyBufBA), u32key_len);

	return TRUE;
}
#endif

U32 GetHmacKey(U32 u32KeyBufBA, U32 u32key_len, U8* key)
{
#if defined(CONFIG_OPTEE_OPEN_SOURCE_RPMB_KEY)
    return optee_open_source_rpmb_key(u32KeyBufBA, u32key_len);
#endif
    U32 i;
#if defined(CONFIG_RPMB_AES256)
    U8 swkey_256[AES256_KEY_LEN];
#endif

    for ( i = 0; i < u32key_len; i++ ) {
        *((U8 *)(u32KeyBufBA+i)) = 0x0;
    }

    if( HmacKeyMode == E_AESDMA_RPMB_DRMMODE )
    {
        const static U8 puCommonTaString[AES_KEY_LEN] = {'M', 'S', 't', 'a', 'r', 'C', 'o', 'm', 'm', 'o', 'n', 'T', 'A', 'K', 'e', 'y'};
        const static U8 u8HmacDRMId[DRM_ID_LEN] = {0x4d ,0x53 ,0x74 ,0x61 ,0x72 ,0x48 ,0x6d ,0x61 ,0x63 ,0x4b ,0x65 ,0x79 ,0x00 ,0x00 ,0x00 ,0x00}; // "MStarHmacKey"
        unsigned char u8Key[AES_KEY_LEN];

        if( u32key_len < HMAC_KEY_LENGTH )
            return FALSE;

        // Encrypt puCommonTaString
        for( i = 0; i < AES_KEY_LEN; i++ )
            *((U8 *)(u32KeyBufBA+i)) = puCommonTaString[i];
        MDrv_AESDMA_Encrypt(u32KeyBufBA - CONFIG_MIU0_BUSADDR, AES_KEY_LEN, NULL, AESDMA_ENGINE_ECB, E_AESDMA_EFUSEKEY0);
        // reverse
        for( i = 0; i < AES_KEY_LEN; i++ )
            u8Key[AES_KEY_LEN-1-i] = *((U8 *)(u32KeyBufBA+i));

        // Encrypt HMAC_DRM_ID
        for( i = 0; i < DRM_ID_LEN; i++ )
            *((U8 *)(u32KeyBufBA+i)) = u8HmacDRMId[i];
        MDrv_AESDMA_Encrypt(u32KeyBufBA - CONFIG_MIU0_BUSADDR, DRM_ID_LEN, u8Key, AESDMA_ENGINE_ECB, E_AESDMA_SWKEY);
        // reverse and extend the key
        for( i = 0; i < DRM_ID_LEN; i++ )
            *((U8 *)(u32KeyBufBA+DRM_ID_LEN+i)) = *((U8 *)(u32KeyBufBA+DRM_ID_LEN-1-i));
    }
    else
    {
    //
    // Get eMMC CID
    //
    eMMC_GetCID((U8 *)u32KeyBufBA);
    //
    // Encrypt CID
    //
#if defined(CONFIG_MSTAR_NS_UBOOT) || defined(CONFIG_TEE_LOADER)
    HAL_AESDMA_Reset();
    HAL_AESDMA_WB2DMADisable();
#endif

    //Input Addr
    HAL_AESDMA_SetFileinAddr (u32KeyBufBA);

    //Output Addr
    HAL_AESDMA_SetFileOutAddr (u32KeyBufBA - CONFIG_MIU0_BUSADDR);

    //Data Size
    HAL_AESDMA_SetFileSize (u32key_len);

    if(key)  //use sw key
    {
#if defined(CONFIG_RPMB_AES256)
        memcpy(swkey_256, key, ROOT_KEY_LEN);
        memcpy(swkey_256 + ROOT_KEY_LEN, key, ROOT_KEY_LEN);
        HAL_AESDMA_SetKeyIndex(E_AESDMA_SW256KEY, (U32 *)swkey_256);
#else
        HAL_AESDMA_SetKeyIndex(E_AESDMA_SWKEY, (U32 *)key);
#endif
    }
    else    //Use HW Key
    {
#if defined(CONFIG_RPMB_AES256)
        HAL_AESDMA_SetKeyIndex(E_AESDMA_EFUSE256KEY0, 0);
#else
        HAL_AESDMA_SetKeyIndex(E_AESDMA_EFUSEKEY0, 0);
#endif
    }

    //Engine: AES Encrypt
    HAL_AESDMA_SetDecrypt(0);
    HAL_AESDMA_SetEngine (AESDMA_ENGINE_ECB);

    //Trigger
    HAL_AESDMA_Start_FileOutEn(1);

    while(( HAL_AESDMA_GetStatus() & AESDMA_CTRL_DMA_DONE ) == 0);

#if defined(CONFIG_MSTAR_NS_UBOOT) || defined(CONFIG_TEE_LOADER)
    HAL_AESDMA_Reset();
    HAL_AESDMA_WB2DMADisable();
#endif
    }

    return TRUE;
}

void MDrv_AESDMA_DisableHwKey(void);
void MDrv_AESDMA_DisableHwKey(void)
{
    //Disable use HW Key on normal bank
    HAL_AESDMA_DisableHwKey();
}

unsigned short __attribute__((weak)) MDrv_AESDMA_TRNG(void)
{
    return (unsigned short)HAL_AESDMA_TRNG();
}
