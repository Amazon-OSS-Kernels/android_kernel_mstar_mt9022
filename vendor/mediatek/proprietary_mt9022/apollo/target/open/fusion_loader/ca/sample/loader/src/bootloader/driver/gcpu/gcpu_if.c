/*----------------------------------------------------------------------------*
 * Copyright Statement:                                                       *
 *                                                                            *
 *   This software/firmware and related documentation ("MediaTek Software")   *
 * are protected under international and related jurisdictions'copyright laws *
 * as unpublished works. The information contained herein is confidential and *
 * proprietary to MediaTek Inc. Without the prior written permission of       *
 * MediaTek Inc., any reproduction, modification, use or disclosure of        *
 * MediaTek Software, and information contained herein, in whole or in part,  *
 * shall be strictly prohibited.                                              *
 * MediaTek Inc. Copyright (C) 2010. All rights reserved.                     *
 *                                                                            *
 *   BY OPENING THIS FILE, RECEIVER HEREBY UNEQUIVOCALLY ACKNOWLEDGES AND     *
 * AGREES TO THE FOLLOWING:                                                   *
 *                                                                            *
 *   1)Any and all intellectual property rights (including without            *
 * limitation, patent, copyright, and trade secrets) in and to this           *
 * Software/firmware and related documentation ("MediaTek Software") shall    *
 * remain the exclusive property of MediaTek Inc. Any and all intellectual    *
 * property rights (including without limitation, patent, copyright, and      *
 * trade secrets) in and to any modifications and derivatives to MediaTek     *
 * Software, whoever made, shall also remain the exclusive property of        *
 * MediaTek Inc.  Nothing herein shall be construed as any transfer of any    *
 * title to any intellectual property right in MediaTek Software to Receiver. *
 *                                                                            *
 *   2)This MediaTek Software Receiver received from MediaTek Inc. and/or its *
 * representatives is provided to Receiver on an "AS IS" basis only.          *
 * MediaTek Inc. expressly disclaims all warranties, expressed or implied,    *
 * including but not limited to any implied warranties of merchantability,    *
 * non-infringement and fitness for a particular purpose and any warranties   *
 * arising out of course of performance, course of dealing or usage of trade. *
 * MediaTek Inc. does not provide any warranty whatsoever with respect to the *
 * software of any third party which may be used by, incorporated in, or      *
 * supplied with the MediaTek Software, and Receiver agrees to look only to   *
 * such third parties for any warranty claim relating thereto.  Receiver      *
 * expressly acknowledges that it is Receiver's sole responsibility to obtain *
 * from any third party all proper licenses contained in or delivered with    *
 * MediaTek Software.  MediaTek is not responsible for any MediaTek Software  *
 * releases made to Receiver's specifications or to conform to a particular   *
 * standard or open forum.                                                    *
 *                                                                            *
 *   3)Receiver further acknowledge that Receiver may, either presently       *
 * and/or in the future, instruct MediaTek Inc. to assist it in the           *
 * development and the implementation, in accordance with Receiver's designs, *
 * of certain softwares relating to Receiver's product(s) (the "Services").   *
 * Except as may be otherwise agreed to in writing, no warranties of any      *
 * kind, whether express or implied, are given by MediaTek Inc. with respect  *
 * to the Services provided, and the Services are provided on an "AS IS"      *
 * basis. Receiver further acknowledges that the Services may contain errors  *
 * that testing is important and it is solely responsible for fully testing   *
 * the Services and/or derivatives thereof before they are used, sublicensed  *
 * or distributed. Should there be any third party action brought against     *
 * MediaTek Inc. arising out of or relating to the Services, Receiver agree   *
 * to fully indemnify and hold MediaTek Inc. harmless.  If the parties        *
 * mutually agree to enter into or continue a business relationship or other  *
 * arrangement, the terms and conditions set forth herein shall remain        *
 * effective and, unless explicitly stated otherwise, shall prevail in the    *
 * event of a conflict in the terms in any agreements entered into between    *
 * the parties.                                                               *
 *                                                                            *
 *   4)Receiver's sole and exclusive remedy and MediaTek Inc.'s entire and    *
 * cumulative liability with respect to MediaTek Software released hereunder  *
 * will be, at MediaTek Inc.'s sole discretion, to replace or revise the      *
 * MediaTek Software at issue.                                                *
 *                                                                            *
 *   5)The transaction contemplated hereunder shall be construed in           *
 * accordance with the laws of Singapore, excluding its conflict of laws      *
 * principles.  Any disputes, controversies or claims arising thereof and     *
 * related thereto shall be settled via arbitration in Singapore, under the   *
 * then current rules of the International Chamber of Commerce (ICC).  The    *
 * arbitration shall be conducted in English. The awards of the arbitration   *
 * shall be final and binding upon both parties and shall be entered and      *
 * enforceable in any court of competent jurisdiction.                        *
 *---------------------------------------------------------------------------*/
/*-----------------------------------------------------------------------------
 *
 * $Author: dtvbm11 $
 * $Date: 2015/06/11 $
 * $RCSfile: musb3_if.c,v $
 * $Revision: #1 $
 *
 *---------------------------------------------------------------------------*/

/** @file gcpu_if.c
 *  GCPU module api function.
 */

//---------------------------------------------------------------------------
// Include files
//---------------------------------------------------------------------------
#include "drvAESDMA.h"
#include "gcpu_if.h"
#include "sha256_arm.h"

extern void *x_mem_align(size_t alignment, size_t size);

#define MDRV_SHA    0
#define MI_CIPHER_WORKING_BUFFER_NUMBER                     (100)
#define SHA256_USE_CPU_ASM 1

#if SHA256_USE_CPU_ASM == 1
#define SHA256_BUF_SIZE 128
BOOL GCPU_SHA256_Init(UPTR u4Handle, BOOL fgIOMMU)
{
    GCPU_SHA_HDL_T *params = (GCPU_SHA_HDL_T*)u4Handle;

    if (params == NULL)
        return FALSE;

    params->au1WorkingBuffer = x_mem_alloc(SHA256_BUF_SIZE);
    if (params->au1WorkingBuffer == NULL)
        return FALSE;

    sha256_arm_init((void*)params->au1WorkingBuffer);
    return TRUE;
}

BOOL GCPU_SHA256_Update(UPTR u4Handle, UINT8 *pu1Buf, UINT32 u4Size, BOOL fgLastPacket)
{
    GCPU_SHA_HDL_T *params = (GCPU_SHA_HDL_T*)u4Handle;

    if (params == NULL || params->au1WorkingBuffer == NULL)
        return FALSE;

    sha256_arm_update((void*)params->au1WorkingBuffer, pu1Buf, u4Size);

    return TRUE;
}
BOOL GCPU_SHA256_Final(UPTR u4Handle, UINT8 au1Digest[32])
{
    GCPU_SHA_HDL_T *params = (GCPU_SHA_HDL_T*)u4Handle;

    if (params == NULL || params->au1WorkingBuffer == NULL)
        return FALSE;

    sha256_arm_final((void*)params->au1WorkingBuffer, au1Digest);

    if (params->au1WorkingBuffer) {
        x_mem_free(params->au1WorkingBuffer);
        params->au1WorkingBuffer = NULL;
    }
    return TRUE;
}
#else
extern void Mt_AESDMA_Init(void);
BOOL GCPU_SHA256_Init(UPTR u4Handle, BOOL fgIOMMU)
{
	static BOOL _init = 0;

    GCPU_LoaderInit(0);
#if !MDRV_SHA
	DRVAESDMA_RESULT eAesRet = DRVAESDMA_OK;
	GCPU_SHA_HDL_T *params = (GCPU_SHA_HDL_T*)u4Handle;

	params->u4WorkingSize = MI_CIPHER_HASH_BLOCK_SIZE_SHA256 * MI_CIPHER_WORKING_BUFFER_NUMBER;
	params->au1WorkingBuffer = (UINT8 *)x_mem_calloc(1, params->u4WorkingSize);

	if (!params->au1WorkingBuffer)
		return FALSE;

	params->fgFirstPacket = TRUE;
#endif

    return TRUE;
}

static const char *eStage_str(int stage)
{
    switch(stage) {
    case E_DRVAESDMA_HASH_STAGE_ONCE:
        return "E_DRVAESDMA_HASH_STAGE_ONCE";
    case E_DRVAESDMA_HASH_STAGE_FIRST:
        return "E_DRVAESDMA_HASH_STAGE_FIRST";
    case E_DRVAESDMA_HASH_STAGE_LAST:
        return "E_DRVAESDMA_HASH_STAGE_LAST";
    case E_DRVAESDMA_HASH_STAGE_UPDATE:
        return "E_DRVAESDMA_HASH_STAGE_UPDATE";
    default:
        break;
    }
    return "(Unknown eStage)";
}

BOOL GCPU_SHA256_Update(UPTR u4Handle, UINT8 *pu1Buf, UINT32 u4Size, BOOL fgLastPacket)
{
	DRVAESDMA_RESULT eAesRet = DRVAESDMA_OK;
	DrvAESDMA_HASH_STAGE eStage;
	GCPU_SHA_HDL_T *params = (GCPU_SHA_HDL_T*)u4Handle;

#if MDRV_SHA
    DRVAESDMA_RESULT ret;
    pr_warn("MDrv_SHA_Calculate("
            "\n    E_DRVAESDMA_SHA256,  // DrvAESDMA_SHAMode eMode"
            "\n    0x%08x,    // MS_PHY phyPAInBuf = \"%s\""
            "\n    %-10d,    // MS_U32 u32Size"
            "\n    0x%08x,    // MS_PHY phyPAOutBuf\n",
            MsOS_VA2PA(pu1Buf), pu1Buf, u4Size, MsOS_VA2PA(params->au1Hash));
    ret = MDrv_SHA_Calculate(E_DRVAESDMA_SHA256,
            MsOS_VA2PA(pu1Buf), u4Size, MsOS_VA2PA(params->au1Hash));
    printf("ret = %d\n", ret);
    return ret;
#else
	if (!params || !params->au1WorkingBuffer)
		return FALSE;

	if (params->fgFirstPacket) {
		if (fgLastPacket) {
			eStage = E_DRVAESDMA_HASH_STAGE_ONCE;
		} else {
			eStage = E_DRVAESDMA_HASH_STAGE_FIRST;
		}
	} else {
		if (fgLastPacket) {
			eStage = E_DRVAESDMA_HASH_STAGE_LAST;
		} else {
			eStage = E_DRVAESDMA_HASH_STAGE_UPDATE;
		}
	}

    U8 *in_buf = pu1Buf;
    if ((U32)in_buf & 0xf) {
        in_buf = x_mem_align(16, u4Size);
        memcpy(in_buf, pu1Buf, u4Size);
        pr_warn("[WARNING] input buffer is not 16 byte aligned: 0x%08x, "
                "use bounce buffer 0x08x\n", pu1Buf, in_buf);
    }
    pr_warn("MDrv_SHA_Accumulation(%s, // DrvAESDMA_HASH_STAGE eStage"
            "\n    E_DRVAESDMA_SHA256,     // DrvAESDMA_SHAMode eMode"
            "\n    0x%08x,             // MS_PHY phySrcBufAddr (VA: 0x%08x)"
            "\n    %-10d,             // MS_U32 u32SrcSize"
            "\n    0x%08x,             // MS_PHY phyWorkingBufAddr"
            "\n    %-10d,             // MS_U32 u32WorkingSize"
            "\n    0x%08x);            // MS_U16* pu16ShaVal\n",
            eStage_str(eStage), MsOS_VA2PA(in_buf), in_buf, u4Size,
            MsOS_VA2PA(params->au1WorkingBuffer), params->u4WorkingSize,
            params->au1Hash);
	eAesRet = MDrv_SHA_Accumulation(eStage,
			E_DRVAESDMA_SHA256,
			(MS_PHY)MsOS_VA2PA(in_buf),
			u4Size,
			(MS_PHY)MsOS_VA2PA(params->au1WorkingBuffer),
			params->u4WorkingSize,
			(MS_U16*)params->au1Hash);
    if (in_buf != pu1Buf) {
        x_mem_free(in_buf);
    }
	if (eAesRet != DRVAESDMA_OK) {
		return FALSE;
	}
	params->fgFirstPacket = FALSE;
	return TRUE;
#endif
}

static void  _MI_CIPHER_Revert(U8* pu8Buf, U32 u32Size)
{
    int i = 0;
    U8 u8Temp;
    if(pu8Buf == NULL)
        return;

    for(i = 0; i < u32Size / 2; i++)
    {
        u8Temp = pu8Buf[i];
        pu8Buf[i] = pu8Buf[(u32Size - 1) - i];
        pu8Buf[(u32Size - 1) - i] = u8Temp;
    }
    return;
}

BOOL GCPU_SHA256_Final(UPTR u4Handle, UINT8 au1Digest[32])
{
	GCPU_SHA_HDL_T *params = (GCPU_SHA_HDL_T*)u4Handle;

	if (!params)
		return FALSE;

    _MI_CIPHER_Revert(params->au1Hash, 32);
	memcpy(au1Digest, params->au1Hash, 32);
	if (params->au1WorkingBuffer) {
		x_mem_free(params->au1WorkingBuffer);
		params->au1WorkingBuffer = NULL;
	}
	return TRUE;
}
#endif

BOOL GCPU_LoaderInit(UINT32 u4Mode)
{
    static bool init = 0;
    if (!init) {
        init = 1;
#if !MDRV_SHA
		if(MDrv_AESDMA_Init(0, 0, 1) != DRVAESDMA_OK)
		{
			pr_warn("Error: MDrv_AESDMA_Init() failed\n");
			return FALSE;
		}
#else
        Mt_AESDMA_Init();
#endif
    }
    return TRUE;
}

BOOL GCPU_SetAesKey(UINT8 *pu1Key, KEY_BIT_LEN eKeyBitLen, UINT8 *pu1Iv)
{
#if 0
    int ret;
    GCPU_LoaderInit(0);

    ret = MDrv_AESDMA_SelEng(E_DRVAESDMA_CIPHER_ECB, TRUE);
    if (ret)
        pr_warn("[Error] MDrv_AESDMA_SelEng(E_DRVAESDMA_CIPHER_ECB, Decrypt) return %d\n", ret);

    ret = MDrv_AESDMA_SetKeyEx(pu1Key, 16);
    if (ret)
        pr_warn("[Error] MDrv_AESDMA_SetKey_Ex(pu1Key, 16) return %d\n", ret);
    ret = MDrv_AESDMA_SetIV_Ex(pu1Iv, 16);
    if (ret)
        pr_warn("[Error] MDrv_AESDMA_SetIv_Ex(pu1Iv, 16) return %d\n", ret);
#endif
    return TRUE;
}

BOOL GCPU_AesDecrypt(UINT32 u4InBufStart, UINT32 u4OutBufStart, UINT32 u4BufSize)
{
    return TRUE;
}

BOOL GCPU_AesEncrypt(UINT32 u4InBufStart, UINT32 u4OutBufStart, UINT32 u4BufSize)
{
    return FALSE;
}

static void _reverse_copy(void *dest, const void *src, int size)
{
    int i, j;

    for (i=0, j=size-1; i<size; i++, j--)
        ((U8*)dest)[i] = ((U8*)src)[j];
}
INT32 RSADecryption(UINT32 *pu1Signature, UINT32 *pu4PublicKey,
        UINT32 *pu4CheckSum)
{
    int ret=0, wait=0;
    DrvAESDMA_RSASig *sig;
    DrvAESDMA_RSAKey *key;
    uint8_t *buf;
    size_t buf_len = sizeof(*sig)+sizeof(*key);

    GCPU_LoaderInit(0);
    buf = (U8*) x_mem_align(16, buf_len);
    if (!buf)
        return -2;

    sig = (DrvAESDMA_RSASig*)(buf);
    key = (DrvAESDMA_RSAKey*)((uint8_t*)sig + sizeof(*sig));

    _reverse_copy(sig->u32Sig, pu1Signature, sizeof(sig->u32Sig));
    _reverse_copy(key->u32KeyN, pu4PublicKey, sizeof(key->u32KeyN));
    memset(key->u32KeyE, 0, sizeof(key->u32KeyE));
    key->u32KeyE[0] = 0x01000100; // 65537. 16bit LSB. MSTAR RIU bus is 16bit

    ret = MDrv_RSA_Calculate((sig), (key), E_DRVAESDMA_RSA2048_PUBLIC);
    if (ret)
        goto rsa_err;
    while (MDrv_RSA_IsFinished() != DRVAESDMA_OK) {
        wait ++;
        if (wait % 1024 == 0)
            pr_warn("MDrv_RSA_IsFinished() wait %d times\n", wait);
        if (wait > 2048) {
            pr_warn("MDrv_RSA_IsFinished() timeout");
            ret = -1;
            goto rsa_err;
            break;
        }
        udelay(1);
    }
    ret = MDrv_RSA_Output(E_DRVAESDMA_RSA2048_PUBLIC, (DrvAESDMA_RSAOut*)pu4CheckSum);
    if (ret)
        goto rsa_err;

rsa_err:
    x_mem_free(buf);

    return ret;
}
