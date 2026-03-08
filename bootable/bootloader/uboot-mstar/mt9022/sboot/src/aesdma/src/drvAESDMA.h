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
#define _DRV_AESDMA_H_

#ifdef CONFIG_MSTAR_EDISON
#define AESDMA_HAL_EDISON       1
#endif

#ifdef CONFIG_MSTAR_EIFFEL
#define AESDMA_HAL_EIFFEL       1
#endif

#ifdef CONFIG_MSTAR_NIKE
#define AESDMA_HAL_NIKE         1
#endif

#ifdef CONFIG_MSTAR_MADISON
#define AESDMA_HAL_MADISON      1
#endif

#ifdef CONFIG_MSTAR_CLIPPERS
#define AESDMA_HAL_CLIPPERS     1
#endif

#ifdef CONFIG_MSTAR_MIAMI
#define AESDMA_HAL_MIAMI        1
#endif

#ifdef CONFIG_MSTAR_MONACO
#define AESDMA_HAL_MONACO       1
#endif

#ifdef CONFIG_MSTAR_MUJI
#define AESDMA_HAL_MUJI       1
#endif

#ifdef CONFIG_MSTAR_MANHATTAN
#define AESDMA_HAL_MANHATTAN     1
#endif

#ifdef CONFIG_MSTAR_MASERATI
#define AESDMA_HAL_MASERATI      1
#endif

#ifdef CONFIG_MSTAR_CELTICS
#define AESDMA_HAL_CELTICS       1
#endif

#ifdef CONFIG_MSTAR_MACAN
#define AESDMA_HAL_MACAN        1
#endif

#ifdef CONFIG_MSTAR_MAZDA
#define AESDMA_HAL_MAZDA        1
#endif

#ifdef CONFIG_MSTAR_MUSTANG
#define AESDMA_HAL_MUSTANG        1
#endif

#ifdef CONFIG_MSTAR_MAXIM
#define AESDMA_HAL_MAXIM        1
#endif

#ifdef CONFIG_MSTAR_NADAL
#define AESDMA_HAL_NADAL        1
#endif

#ifdef CONFIG_MSTAR_NUGGET
#define AESDMA_HAL_NUGGET       1
#endif

#ifdef CONFIG_MSTAR_EINSTEIN
#define AESDMA_HAL_EINSTEIN     1
#endif

#ifdef CONFIG_MSTAR_EINSTEIN3
#define AESDMA_HAL_EINSTEIN3    1
#endif

#ifdef CONFIG_MSTAR_NAPOLI
#define AESDMA_HAL_NAPOLI       1
#endif

#ifdef CONFIG_MSTAR_MONET
#define AESDMA_HAL_MONET        1
#endif

#ifdef CONFIG_MSTAR_MOONEY
#define AESDMA_HAL_MOONEY        1
#endif

#ifdef CONFIG_MSTAR_MESSI
#define AESDMA_HAL_MESSI        1
#endif

#ifdef CONFIG_MSTAR_MUNICH
#define AESDMA_HAL_MUNICH       1
#endif

#ifdef CONFIG_MSTAR_MAXIM
#define AESDMA_HAL_MAXIM       1
#endif

#ifdef CONFIG_MSTAR_MAINZ
#define AESDMA_HAL_MAINZ        1
#endif

#ifdef CONFIG_MSTAR_MATISSE
#define AESDMA_HAL_MATISSE      1
#endif

#ifdef CONFIG_MSTAR_MARLON
#define AESDMA_HAL_MARLON       1
#endif

#ifdef CONFIG_MSTAR_M5621
#define AESDMA_HAL_M5621        1
#endif

#ifdef CONFIG_MSTAR_M7621
#define AESDMA_HAL_M7621        1
#endif

#ifdef CONFIG_MSTAR_M7221
#define AESDMA_HAL_M7221        1
#endif

#ifdef CONFIG_MSTAR_M7821
#define AESDMA_HAL_M7821        1
#endif

#ifdef CONFIG_MSTAR_M7322
#define AESDMA_HAL_M7322        1
#endif

#ifdef CONFIG_MSTAR_M7622
#define AESDMA_HAL_M7622        1
#endif

#ifdef CONFIG_MSTAR_M3822
#define AESDMA_HAL_M3822        1
#endif

#ifdef CONFIG_MSTAR_M5321
#define AESDMA_HAL_M5321        1
#endif

#ifdef CONFIG_MSTAR_M7632
#define AESDMA_HAL_M7632        1
#endif

#ifdef CONFIG_MSTAR_M7642
#define AESDMA_HAL_M7642        1
#endif

#ifdef CONFIG_MSTAR_M7332
#define AESDMA_HAL_M7332        1
#endif

#ifdef CONFIG_MTK_MT5862
#define AESDMA_HAL_MT5862        1
#endif

#ifdef CONFIG_MTK_MT5867
#define AESDMA_HAL_MT5867        1
#endif

#ifdef CONFIG_MTK_MT5896
#define AESDMA_HAL_MT5896        1
#endif

#ifdef CONFIG_MTK_MT5889
#define AESDMA_HAL_MT5889        1
#endif

#ifdef CONFIG_MTK_MT5872
#define AESDMA_HAL_MT5872        1
#endif

typedef enum
{
    E_AESDMA_SWKEY = 0x0,
    E_AESDMA_SW256KEY = 0x2,
    E_AESDMA_EFUSEKEY0 = 0x10,
    E_AESDMA_EFUSEKEY1,
    E_AESDMA_EFUSE256KEY0 = 0x20,
    E_AESDMA_EFUSE256KEY1,
    E_AESDMA_UNIFORMKEY0 = 0x100,
    E_AESDMA_UNIFORMKEY1,
    E_AESDMA_UNIFORM256KEY0 = 0x110,
    E_AESDMA_UNIFORM256KEY1
}E_AESDMA_KEYTYPE;

typedef enum
{
    E_AESDMA_RPMB_CIDMODE = 0x1,
    E_AESDMA_RPMB_DRMMODE,
}E_AESDMA_HMAC_KEYMODE;

//=====================================================
// do NOT edit the following content.
//=====================================================
#if defined(AESDMA_HAL_EDISON) && AESDMA_HAL_EDISON
  #include "hal/edison/halAESDMA.h"
#elif defined(AESDMA_HAL_EIFFEL) && AESDMA_HAL_EIFFEL
  #include "hal/eiffel/halAESDMA.h"
#elif defined(AESDMA_HAL_NIKE) && AESDMA_HAL_NIKE
  #include "hal/nike/halAESDMA.h"
#elif defined(AESDMA_HAL_MADISON) && AESDMA_HAL_MADISON
  #include "hal/madison/halAESDMA.h"
#elif defined(AESDMA_HAL_CLIPPERS) && AESDMA_HAL_CLIPPERS
  #include "hal/clippers/halAESDMA.h"
#elif defined(AESDMA_HAL_MIAMI) && AESDMA_HAL_MIAMI
  #include "hal/miami/halAESDMA.h"
#elif defined(AESDMA_HAL_MONACO) && AESDMA_HAL_MONACO
  #include "hal/monaco/halAESDMA.h"
#elif defined(AESDMA_HAL_MUJI) && AESDMA_HAL_MUJI
  #include "hal/muji/halAESDMA.h"
#elif defined(AESDMA_HAL_CELTICS) && AESDMA_HAL_CELTICS
  #include "hal/celtics/halAESDMA.h"
#elif defined(AESDMA_HAL_NADAL) && AESDMA_HAL_NADAL
    #include "hal/nadal/halAESDMA.h"
#elif defined(AESDMA_HAL_NUGGET) && AESDMA_HAL_NUGGET
  #include "hal/nugget/halAESDMA.h"
#elif defined(AESDMA_HAL_EINSTEIN) && AESDMA_HAL_EINSTEIN
  #include "hal/einstein/halAESDMA.h"
#elif defined(AESDMA_HAL_EINSTEIN3) && AESDMA_HAL_EINSTEIN3
  #include "hal/einstein3/halAESDMA.h"
#elif defined(AESDMA_HAL_NAPOLI) && AESDMA_HAL_NAPOLI
  #include "hal/napoli/halAESDMA.h"
#elif defined(AESDMA_HAL_MONET) && AESDMA_HAL_MONET
  #include "hal/monet/halAESDMA.h"
#elif defined(AESDMA_HAL_MOONEY) && AESDMA_HAL_MOONEY
  #include "hal/mooney/halAESDMA.h"
#elif defined(AESDMA_HAL_MESSI) && AESDMA_HAL_MESSI
  #include "hal/messi/halAESDMA.h"
#elif defined(AESDMA_HAL_MUNICH) && AESDMA_HAL_MUNICH
  #include "hal/munich/halAESDMA.h"
#elif defined(AESDMA_HAL_MANHATTAN) && AESDMA_HAL_MANHATTAN
  #include "hal/manhattan/halAESDMA.h"
#elif defined(AESDMA_HAL_MASERATI) && AESDMA_HAL_MASERATI
  #include "hal/maserati/halAESDMA.h"
#elif defined(AESDMA_HAL_MACAN) && AESDMA_HAL_MACAN
  #include "hal/macan/halAESDMA.h"
#elif defined(AESDMA_HAL_MAZDA) && AESDMA_HAL_MAZDA
  #include "hal/mazda/halAESDMA.h"
#elif defined(AESDMA_HAL_MUSTANG) && AESDMA_HAL_MUSTANG
  #include "hal/mustang/halAESDMA.h"
#elif defined(AESDMA_HAL_MAXIM) && AESDMA_HAL_MAXIM
  #include "hal/maxim/halAESDMA.h"
#elif defined(AESDMA_HAL_MAINZ) && AESDMA_HAL_MAINZ
  #include "hal/mainz/halAESDMA.h"
#elif defined(AESDMA_HAL_MATISSE) && AESDMA_HAL_MATISSE
  #include "hal/matisse/halAESDMA.h"
#elif defined(AESDMA_HAL_MARLON) && AESDMA_HAL_MARLON
  #include "hal/marlon/halAESDMA.h"
#elif defined(AESDMA_HAL_M5621) && AESDMA_HAL_M5621
  #include "hal/M5621/halAESDMA.h"
#elif defined(AESDMA_HAL_M7621) && AESDMA_HAL_M7621
  #include "hal/M7621/halAESDMA.h"
#elif defined(AESDMA_HAL_M7221) && AESDMA_HAL_M7221
  #include "hal/M7221/halAESDMA.h"
#elif defined(AESDMA_HAL_M7821) && AESDMA_HAL_M7821
  #include "hal/M7821/halAESDMA.h"
#elif defined(AESDMA_HAL_M7322) && AESDMA_HAL_M7322
  #include "hal/M7322/halAESDMA.h"
#elif defined(AESDMA_HAL_M7622) && AESDMA_HAL_M7622
  #include "hal/M7622/halAESDMA.h"
#elif defined(AESDMA_HAL_M3822) && AESDMA_HAL_M3822
  #include "hal/M3822/halAESDMA.h"
#elif defined(AESDMA_HAL_M5321) && AESDMA_HAL_M5321
  #include "hal/M5321/halAESDMA.h"
#elif defined(AESDMA_HAL_M7632) && AESDMA_HAL_M7632
  #include "hal/M7632/halAESDMA.h"
#elif defined(AESDMA_HAL_M7332) && AESDMA_HAL_M7332
  #include "hal/M7332/halAESDMA.h"
#elif defined(AESDMA_HAL_M7642) && AESDMA_HAL_M7642
  #include "hal/M7642/halAESDMA.h"
#elif defined(AESDMA_HAL_MT5862) && AESDMA_HAL_MT5862
  #include "hal/MT5862/halAESDMA.h"
#elif defined(AESDMA_HAL_MT5867) && AESDMA_HAL_MT5867
  #include "hal/MT5867/halAESDMA.h"
#elif defined(AESDMA_HAL_MT5896) && AESDMA_HAL_MT5896
  #include "hal/MT5896/halAESDMA.h"
#elif defined(AESDMA_HAL_MT5889) && AESDMA_HAL_MT5889
  #include "hal/MT5889/halAESDMA.h"
#elif defined(AESDMA_HAL_MT5872) && AESDMA_HAL_MT5872
  #include "hal/MT5872/halAESDMA.h"
#else
  #error "Error! no platform selected."
#endif

void MDrv_AESDMA_SecureAuthen(U32 u32SHAInBuf, U32 u32Size, U32 u32RSAInBuf, U32 u32SHAOutBuf, U32 u32RSAOutBuf, U32 u32SramSel);
U32 MDrv_AESDMA_SecureMain(U32 u32PlaintextAddr, U32 u32Size, U32 u32SignatureAddr, U32 u32SramSel);

#if (defined(CONFIG_SHA384) && (CONFIG_SHA384 == 1))
void MDrv_AESDMA_SecureAuthen_SHA384(U32 u32SHAInBuf, U32 u32Size, U32 u32RSAInBuf, U32 u32SHAOutBuf, U32 u32RSAOutBuf, U32 u32SramSel, U32* key);
U32 MDrv_AESDMA_SecureMain_SHA384(U32 u32PlaintextAddr, U32 u32Size, U32 u32SignatureAddr, U32 u32SramSel);
U32 MDrv_AESDMA_SecureMain_SHA384_SWKey(U32 u32PlaintextAddr, U32 u32Size, U32 u32SignatureAddr, U32 u32SramSel, U32* key);
#endif
void MDrv_AESDMA_ResetSource(void);

U32 MDrv_AESDMA_Decrypt(U32 addr, U32 len, U8* key, U32 engine, E_AESDMA_KEYTYPE keytype);
U32 MDrv_AESDMA_Encrypt(U32 addr, U32 len, U8* key, U32 engine, E_AESDMA_KEYTYPE keytype);
#if defined(CONFIG_SUPPORT_AESEXT) && (CONFIG_SUPPORT_AESEXT == 1)
U32 MDrv_AESDMA_Decrypt_Ext(U32 inaddr, U32 outaddr, U32 len, U32 engine, E_AESDMA_KEYTYPE keytype, U8* key, U8* iv);
U32 MDrv_AESDMA_Encrypt_Ext(U32 inaddr, U32 outaddr, U32 len, U32 engine, E_AESDMA_KEYTYPE keytype, U8* key, U8* iv);
#endif
U32 MDrv_AESDMA_STR_CBCMAC(U32 addr, U32 len, U8* result);

//-------------------------------------------------------------------------------------------------
/// Get HMAC with SHA256
/// @ingroup G_AES_EnDecrypt
/// @param text     \b IN: pointer to data stream
/// @param text_len \b IN: length of data stream
/// @param key      \b IN: pointer to authentication key
/// @param key_len  \b IN: length of authentication key
/// @param digest   \b OUT: caller digest to be filled in
/// @return n/a
//-------------------------------------------------------------------------------------------------
void MDrv_AESDMA_Hmac_sha256(const U8 *text, U32 text_len, const U8 *key, U32 key_len, void *digest);

//-------------------------------------------------------------------------------------------------
/// Set HMAC Key Mode
/// @ingroup G_AES_EnDecrypt
/// @param u32HmacKeyMode \b OUT: Gen Hmac Key flow
/// @return 0 : Success
//-------------------------------------------------------------------------------------------------
U32 SetHmacKeyMode(U32 u32HmacKeyMode);

//-------------------------------------------------------------------------------------------------
/// Get HMAC Key
/// @ingroup G_AES_EnDecrypt
/// @param u32KeyBufPA \b OUT: Physcial address of the key buffer.
/// @param u32key_len  \b IN: length of key (In the case, >=16 bytes is required)
/// @param key         \b IN: buffer for AESKey, NULL for EFuse key
/// @return 0 : Success
//-------------------------------------------------------------------------------------------------
U32 GetHmacKey(U32 u32KeyBufPA, U32 u32key_len, U8* key);

//-------------------------------------------------------------------------------------------------
/// Get Hash by SHA1/SHA256
/// @ingroup G_AES_EnDecrypt
/// @param u32SrcPA     \b IN: Physcial address of data.
/// @param u32Size      \b IN: length of data
/// @param eMode        \b IN: 1: SHA256, 0:SHA1
/// @param u32ShaOutPA  \b IN: Physcial address of hash
/// @return 0 : Success
//-------------------------------------------------------------------------------------------------
U32 MDrv_AESDMA_GetSHA (U32 u32SrcPA, U32 u32Size, U8 eMode, U32 u32ShaOutPA);

void MDrv_AESDMA_DisableHwKey(void);

unsigned short MDrv_AESDMA_TRNG(void) __attribute__((weak)) ;
#endif
