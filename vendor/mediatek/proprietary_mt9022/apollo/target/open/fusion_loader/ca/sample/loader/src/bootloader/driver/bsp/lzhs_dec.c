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
 * $Author: brianpc.huang $
 * $Date: 2015/05/29 $
 * $RCSfile: lzhs.c,v $
 * $Revision: #1 $
 *
 *---------------------------------------------------------------------------*/

/** @file lzhs_dec.c
 *  Brief of file lzhs_dec.c.
 *  Details of file lzhs_dec.c (optional).
 */

//-----------------------------------------------------------------------------
// Include files
//-----------------------------------------------------------------------------
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "u_common.h"
#include "lzhs/lzhs.h"
#include "lzhs/tables.h"

#ifdef code
#undef code
#endif

#define _debug	 0
#define pr_info(fmt, ...)	do { if (_debug) printf("[%s:%d]: " fmt, \
							__func__, __LINE__, ##__VA_ARGS__); } while (0)

/* for LZSS */
#define N			  4096
#define F			  34
#define THRESHOLD	  2

typedef struct {
	uint8_t *ptr;
	off_t offset;
	size_t size;
} cursor_t;

/* LZSS globals */
static uint8_t text_buf[N + F - 1];
/* Huffman decoding tables */
static uint16_t *char_map;
static uint8_t *pos_map;
/* Huffman globals */
static uint8_t code_buf[32];

inline static unsigned int cgetc(cursor_t *stream){
	if (UNLIKELY(stream->offset >= stream->size))
		return EOF;
	return (uint32_t)stream->ptr[stream->offset++];
}

static int cputc(int c, cursor_t *stream){
	if (UNLIKELY(stream->offset >= stream->size))
		return EOF;
	((unsigned char *)(stream->ptr))[stream->offset++] = (unsigned char)c;
	return c;
}

///////////// HUFFMAN ALGO ////////////ALGO/
static inline void table_init(void)
{
	if (!char_map) {
		char_map = (uint16_t*)calloc((1<<(4+13)), sizeof(uint16_t));
	}
	if (!pos_map) {
		pos_map = (uint8_t*)calloc((1<<(3+7)), sizeof(uint8_t));
	}
	int i;
	for (i=0; i<288; i++) {
		int idx = char_table[i];
		char_map[idx] = i+1;
	}
	for (i=0; i<32; i++) {
		int idx = pos_table[i];
		pos_map[idx] = i+1;
	}
}

static void InitHuffman(void) {
	memset(&code_buf, 0x00, sizeof(code_buf));
}

static inline int getData(cursor_t *in, uint32_t *pcode, uint32_t *plen, uint8_t *pbitno) {
	static uint32_t c;
	if (*pbitno > 7) {
		*pbitno = 0;
		if((c = cgetc(in)) == EOF){
			return 0;
		}
	}
	*pcode = (*pcode << 1) | ((c >> (7 - (*pbitno)++)) & 1);	// get bit msb - index
	(*plen)++;
	return 1;
}

/*
 * Huffman decodes the specified stream
 */
static void unhuff(cursor_t *in, cursor_t *out)
{
	uint32_t i, j, k, code_buf_ptr, code, len;
	uint8_t mask, bitno;
	InitHuffman();
	code_buf[0] = 0;
	code_buf_ptr = mask = 1;
	code = len = 0;
	bitno = 8;

	if (!char_map || !pos_map)
		table_init();
	while (1) {
		if (UNLIKELY(!getData(in, &code, &len, &bitno)))
			goto flush_ret;
		if (len < 4)
			continue; // len in code_len table should be min 4
		if (_debug) {
			static int cnt=0;
			pr_info("=> [%4d] len=%d, code=%d\n", ++cnt, len, code);
		}
		if ((i = char_map[(code<<4)|len]) != 0) {
			i--;
			if (_debug) {
				static int cnt=0;
				pr_info("[%4d] i=%d len=%d, code=%d\n", ++cnt, i, len, code);
			}
			if (i > 255) {
				code_buf[code_buf_ptr++] = i - 256;
				code = len = 0;
				while (1) {
					if (UNLIKELY(!getData(in, &code, &len, &bitno)))
						goto flush_ret;
					if (len < 2)
						continue;	// len in pos table should be min 2
					if ((j = pos_map[(code<<3)|len]) != 0) {
						j--;
						code_buf[code_buf_ptr++] = j >> 1;
						break;
					}
				}
				code = 0;
				for (k = 0; k < 7; k++)
					if (UNLIKELY(!getData(in, &code, &len, &bitno)))
						goto flush_ret;
				code_buf[code_buf_ptr++] = code | (j << 7);
				code = len = 0;
			} else {
				code_buf[0] |= mask;
				code_buf[code_buf_ptr++] = i;
				code = len = 0;
			}
			if ((mask <<= 1) == 0) {
				if (_debug) {
					static int cnt=0;
					pr_info("[dbg] [%4d] code_buf_ptr: %d\n", ++cnt, code_buf_ptr);
				}
				for (j = 0; j < code_buf_ptr; j++){
					if (UNLIKELY(cputc(code_buf[j], out) == EOF))
						goto flush_ret;
				}
				code_buf[0] = 0;
				code_buf_ptr = mask = 1;
			}
		}
	}

	flush_ret:
	if (code_buf_ptr > 1)	// flushing buffer
		for (i = 0; i < code_buf_ptr; i++){
			if (UNLIKELY(cputc(code_buf[i], out) == EOF))
				return;
		}
	return;
}

/*
 * LZSS decodes the specified stream
 */
static void unlzss(cursor_t *in, cursor_t *out) {
	int c, i, j, k, m, r = 0, flags = 0;
	while (1) {
		if (((flags >>= 1) & 256) == 0) {
			if ((c = cgetc(in)) == EOF)
				break;
			flags = c | 0xff00;
		}
		if (flags & 1) {
			if((c = cgetc(in)) == EOF)
				break;

			if(cputc(text_buf[r++] = c, out) == EOF)
				return;
			r &= (N - 1);
		} else {
			if((j = cgetc(in)) == EOF) // match length
				break;
			if((i = cgetc(in)) == EOF) // byte1 of match position
				break;
			if((m = cgetc(in)) == EOF) // byte0 of match position
				break;

			i = (i << 8) | m;
			for (k = 0; k <= j + THRESHOLD; k++) {
				m = text_buf[(r - i) & (N - 1)];
				if(cputc((text_buf[r++] = m), out) == EOF)
					return;
				r &= (N - 1);
			}
		}
	}
}

static void ARMThumb_Convert(unsigned char *data, uint32_t size, uint32_t nowPos, int encoding) {
	uint32_t i;
	for (i = 0; i + 4 <= size; i += 2) {
		if ((data[i + 1] & 0xF8) == 0xF0 && (data[i + 3] & 0xF8) == 0xF8) {
			uint32_t src = ((data[i + 1] & 0x7) << 19) | (data[i + 0] << 11) | ((data[i + 3] & 0x7) << 8) | (data[i + 2]);
			src <<= 1;
			uint32_t dest;
			if (encoding)
				dest = nowPos + i + 4 + src;
			else
				dest = src - (nowPos + i + 4);
			dest >>= 1;
			data[i + 1] = 0xF0 | ((dest >> 19) & 0x7);
			data[i + 0] = (dest >> 11);
			data[i + 3] = 0xF8 | ((dest >> 8) & 0x7);
			data[i + 2] = (dest);
			i += 2;
		}
	}
}

static unsigned char lzhs_calc_checksum(unsigned char *buf, int fsize) {
	unsigned char checksum = 0;
	int i;
	for (i = 0; i < fsize; ++i)
		checksum += buf[i];
	return checksum;
}

static uint32_t lzhs_decode(uint8_t *in_bytes, uint8_t *out_bytes, uint8_t *out_checksum){
	struct lzhs_header *header = (struct lzhs_header *)(in_bytes);
	pr_info("\n---LZHS details---\n");
	pr_info("Compressed:\t%d\n", header->compressedSize);
	pr_info("Uncompressed:\t%d\n", header->uncompressedSize);
	pr_info("Checksum:\t0x%x\n\n", header->checksum);

	uint8_t *tmp;
	tmp = (uint8_t*)x_mem_alloc(header->uncompressedSize*2);

	/* Input file */
	cursor_t in_cur = {
		.ptr = in_bytes+sizeof(*header),
		.size = header->compressedSize,
		.offset = 0
	};

	/* Temp memory */
	cursor_t out_cur = {
		.ptr = tmp,
		.size = header->uncompressedSize*2,
		.offset = 0
	};

	pr_info("[LZHS] Decoding Huffman...\n");
	// Input file -> Temp memory
	unhuff(&in_cur, &out_cur);

	pr_info("[LZHS] Decoding LZSS...\n");

	// Rewind the huffman cursor and change ends
	memcpy((void *)&in_cur, (void *)&out_cur, sizeof(cursor_t));
	in_cur.size = in_cur.offset;
	in_cur.offset = 0;
	out_cur.ptr = out_bytes;
	out_cur.offset = 0;
	out_cur.size = header->uncompressedSize;

	// fill output buffer by zeros
	memset(out_bytes, 0, out_cur.size);

	// Temp memory -> Output file
	unlzss(&in_cur, &out_cur);

	// We don't need the temp memory anymore
	x_mem_free(tmp);

	pr_info("[LZHS] Converting Thumb => ARM...\n");
	ARMThumb_Convert(out_bytes, out_cur.size, 0, 0);

	pr_info("[LZHS] Calculating checksum...\n");
	uint8_t checksum = lzhs_calc_checksum(out_bytes, out_cur.size);
	pr_info("Calculated checksum = 0x%x\n", checksum);
	if (checksum != header->checksum)
	{
		pr_warn("[LZHS] WARNING: Checksum mismatch (got 0x%x, expected 0x%x)!!\n", checksum, header->checksum);
		pr_warn("[LZHS] Workaround: fix checksum\n");
		out_bytes[header->uncompressedSize-1] += (header->checksum - checksum);
		checksum = header->checksum;
	}
	if (out_cur.size != header->uncompressedSize)
		pr_warn("[LZHS] WARNING: Size mismatch (got %zu, expected %d)!!\n", out_cur.size, header->uncompressedSize);

	if(out_checksum != NULL){
		*out_checksum = checksum;
	}
	return 0;
}

static INT32 VerifySignatureEnable = TRUE;
void LZHS_VerifySignatureSetting(INT32 i32Enable)
{
	VerifySignatureEnable = i32Enable;
}

//-----------------------------------------------------------------------------
/** Brief of LZHS_Dec.
 *	Details of LZHS_Dec
 *	@retval 0	Success
 *	@retval 1	Fail
 */
//-----------------------------------------------------------------------------
INT32 LZHS_Dec(UINT32 u4SrcAddr, UINT32 u4DestAddr, UINT32 u4Len, UINT8 *pu1CheckSum)
{
	struct lzhs_header *header =
		(struct lzhs_header *)(u4SrcAddr - sizeof(struct lzhs_header));

	pr_warn("len=%d\n", u4Len);
	lzhs_decode((UINT8*)header, (UINT8*)u4DestAddr, pu1CheckSum);
	pr_warn("len=%d end\n", u4Len);
	return 0;
}
/*
vim: noet
*/
