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
 * MediaTek Inc. Copyright (C) 2017. All rights reserved.                     *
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
 * $RCSfile: sha256_arm.c,v $
 * $Revision: #1 $
 *
 *---------------------------------------------------------------------------*/
#include "sha256_arm.h"
#include "wrap.h"

#define _bswap32    __builtin_bswap32
#define _bswap64    __builtin_bswap64

#define SHA256_BLOCK_SIZE       64

#define SHA256_H0	0x6a09e667UL
#define SHA256_H1	0xbb67ae85UL
#define SHA256_H2	0x3c6ef372UL
#define SHA256_H3	0xa54ff53aUL
#define SHA256_H4	0x510e527fUL
#define SHA256_H5	0x9b05688cUL
#define SHA256_H6	0x1f83d9abUL
#define SHA256_H7	0x5be0cd19UL

struct sha256_context {
	uint32_t h[8];
	uint8_t  buf[SHA256_BLOCK_SIZE];
	uint64_t num;
};

typedef void (sha256_block_fn)(uint32_t *digest, const void *data, int blocks);

extern void sha256_armhw_init();
extern void sha256_block_data_order_armv8(uint32_t *digest,
        const void *data, int blocks);

static inline int _sha256_arm_init(struct sha256_context *ctx)
{
	ctx->h[0] = SHA256_H0;
	ctx->h[1] = SHA256_H1;
	ctx->h[2] = SHA256_H2;
	ctx->h[3] = SHA256_H3;
	ctx->h[4] = SHA256_H4;
	ctx->h[5] = SHA256_H5;
	ctx->h[6] = SHA256_H6;
	ctx->h[7] = SHA256_H7;
	ctx->num = 0;

	return 0;
}

static inline int _sha256_arm_update(struct sha256_context *ctx,
					const uint8_t *data,
					uint32_t len,
					sha256_block_fn *block_fn)
{
	uint32_t remain = ctx->num % SHA256_BLOCK_SIZE;

	ctx->num += len;

	if ((remain + len) >= SHA256_BLOCK_SIZE) {
		int blocks;

		if (remain) {
			int p = SHA256_BLOCK_SIZE - remain;

			x_memcpy(ctx->buf + remain, data, p);
			data += p;
			len -= p;

			block_fn(ctx->h, ctx->buf, 1);
		}

		blocks = len / SHA256_BLOCK_SIZE;
		len %= SHA256_BLOCK_SIZE;

		if (blocks) {
			block_fn(ctx->h, data, blocks);
			data += blocks * SHA256_BLOCK_SIZE;
		}
		remain = 0;
	}
	if (len)
		x_memcpy(ctx->buf + remain, data, len);

	return 0;
}

static inline int _sha256_arm_finalize(struct sha256_context *ctx,
					  sha256_block_fn *block_fn)
{
	const int bit_offset = SHA256_BLOCK_SIZE - sizeof(uint64_t);
	uint64_t *bits = (uint64_t *)(ctx->buf + bit_offset);
	uint32_t remain = ctx->num % SHA256_BLOCK_SIZE;

	ctx->buf[remain++] = 0x80;
	if (remain > bit_offset) {
		if (remain < SHA256_BLOCK_SIZE)
			x_memset(ctx->buf + remain, 0x0, SHA256_BLOCK_SIZE - remain);
		remain = 0;

		block_fn(ctx->h, ctx->buf, 1);
	}

	x_memset(ctx->buf + remain, 0x0, bit_offset - remain);

    *bits = _bswap64(ctx->num * 8);
	block_fn(ctx->h, ctx->buf, 1);

	return 0;
}

int sha256_arm_init(struct sha256_context *ctx)
{
    static int once = 0;
    if (!once) {
        once = 1;
        printf("==> Using ARM sha256\n");
        sha256_armhw_init();
    }
    return _sha256_arm_init(ctx);
}

int sha256_arm_update(struct sha256_context *ctx, const uint8_t *data,
			     unsigned int len)
{
	return _sha256_arm_update(ctx, data, len, sha256_block_data_order_armv8);
}

int sha256_arm_final(struct sha256_context *ctx, uint8_t *out)
{
    int i;
	_sha256_arm_finalize(ctx, sha256_block_data_order_armv8);

    for (i = 0; i < 8; i++)
        ((uint32_t*)out)[i] = _bswap32(((uint32_t*)ctx->h)[i]);

	return 0;
}

