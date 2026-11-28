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
 * $Author: polar.chou $
 * $Date: 2018/07/21 $
 * $RCSfile: bsp_util.c,v $
 * $Revision: #1 $
 *
 *---------------------------------------------------------------------------*/
#include <stdio.h>
#include <limits.h>
#include "u_common.h"

static int isprint(int c)
{
    return 0x1f < c && c < 0x7f;
}

void BSP_xxd(U8 *buf, U32 offset, U32 size)
{
    unsigned int i = offset & ~0xf;
    unsigned int j;

    // padding space before 16byte alignment
    if (i != offset) {
        printf("%08x: ", i);
        j = i+16;
        for (; i < j; i++) {
            if ((i & 0x01) == 0)
                printf(" ");
            if (i < offset)
                printf("  ");
            else
                printf("%02x", buf[i]);
        }
        printf(" | ");
        for (i = j-16; i < j; i++) {
            if (i < offset)
                printf(" ");
            else
                printf("%c", isprint(buf[i]) ? buf[i] : '.');
        }
    }
    j = offset+size;
    for (; i < j; i++) {
        if ((i & 0xf) == 0)
            printf("\n%08x:", (unsigned int)i);
        if ((i & 0x01) == 0)
            printf(" ");
        printf("%02x", buf[i]);

        if ((i & 0xf) == 0xf) {
            int k;
            printf(" | ");
            for (k = i-15; k <= i; k++) {
                printf("%c", isprint(buf[k]) ? buf[k] : '.');
            }
        }
    }
    // padding space until 16byte alignment
    if (i & 0xf) {
        for (j = i; (j & 0xf) != 0; j++) {
            printf("%s",(j & 0x1) == 0 ? "   " : "  ");
        }
        printf(" | ");
        for (j = j-16; j < i; j++) {
            printf("%c", isprint(buf[j]) ? buf[j] : '.');
        }
    }

    printf("\n");
}

#ifndef x_strcat
/*----------------------------------------------------------------------------
 * Function: x_strcat()
 *
 * Description:
 *      this API concatenates ps-from to ps_to. it performs
 *      1. parse argument and return ps_to if either is NULL.
 *      2. move temp pointer to the end of ps_to.
 *      3. copy character by character from ps_from to temp pointer until
 *         '\0' is encountered.
 *
 * Inputs:
 *      ps_to : null ('\0') terminated character string.
 *      ps_append : null ('\0') terminated character string.
 *
 * Outputs: -
 *
 * Returns:
 *      pointer to ps_to
 *---------------------------------------------------------------------------*/
CHAR *
x_strcat(CHAR *ps_to, const CHAR *ps_append)
{
    CHAR *ps_c;

    if ((ps_to == (CHAR *) NULL) || (ps_append == (CHAR *) NULL))
    {
        return(ps_to);
    }

    /* get the end of "to" */
    ps_c = ps_to;
    while (*ps_to != '\0')
    {
        ++ps_to;
    }

    while ((*ps_to = *ps_append) != '\0')
    {
        ++ps_to;
        ++ps_append;
    }
    return(ps_c);
}
#endif

void *memmove(void *dst, const void *src, size_t len)
{
    if (dst <= src)
        return memcpy(dst, src, len);

    size_t i;
    char *d = dst;
    const char *s = src;

    i = len;
    while (i != 0) {
        i--;
        d[i] = s[i];
    }
    return dst;
}
#ifndef x_strtoll
static inline bool isspace(char c)
{
    return c == ' ' || c == '\t';
}

static inline bool isdigit(char c)
{
    return '0' <= c && c <= '9';
}

static inline bool isupper(char c)
{
    return 'A' <= c && c <= 'Z';
}

static inline bool islower(char c)
{
    return 'a' <= c && c <= 'z';
}

static inline bool isalpha(char c)
{
    return islower(c) || isupper(c);
}

INT64 x_strtoll (const CHAR*  nptr,
                 CHAR**       endptr,
                 UINT8        base)
{
    register const char *s = nptr;
    register unsigned long acc;
    register int c;
    register unsigned long cutoff;
    register int neg = 0, any, cutlim;

    /*
     * Skip white space and pick up leading +/- sign if any.
     * If base is 0, allow 0x for hex and 0 for octal, else
     * assume decimal; if base is already 16, allow 0x.
     */
    do {
        c = *s++;
    } while (isspace(c));
    if (c == '-') {
        neg = 1;
        c = *s++;
    } else if (c == '+')
        c = *s++;
    if ((base == 0 || base == 16) &&
        c == '0' && (*s == 'x' || *s == 'X')) {
        c = s[1];
        s += 2;
        base = 16;
    } else if ((base == 0 || base == 2) &&
        c == '0' && (*s == 'b' || *s == 'B')) {
        c = s[1];
        s += 2;
        base = 2;
    }
    if (base == 0)
        base = c == '0' ? 8 : 10;

    /*
     * Compute the cutoff value between legal numbers and illegal
     * numbers.  That is the largest legal value, divided by the
     * base.  An input number that is greater than this value, if
     * followed by a legal input character, is too big.  One that
     * is equal to this value may be valid or not; the limit
     * between valid and invalid numbers is then based on the last
     * digit.  For instance, if the range for longs is
     * [-2147483648..2147483647] and the input base is 10,
     * cutoff will be set to 214748364 and cutlim to either
     * 7 (neg==0) or 8 (neg==1), meaning that if we have accumulated
     * a value > 214748364, or equal but the next digit is > 7 (or 8),
     * the number is too big, and we will return a range error.
     *
     * Set any if any `digits' consumed; make it negative to indicate
     * overflow.
     */
    cutoff = neg ? -(unsigned long)LONG_MIN : LONG_MAX;
    cutlim = cutoff % (unsigned long)base;
    cutoff /= (unsigned long)base;
    for (acc = 0, any = 0;; c = *s++) {
        if (isdigit(c))
            c -= '0';
        else if (isalpha(c))
            c -= isupper(c) ? 'A' - 10 : 'a' - 10;
        else
            break;
        if (c >= base)
            break;
        if (any < 0 || acc > cutoff || (acc == cutoff && c > cutlim))
            any = -1;
        else {
            any = 1;
            acc *= base;
            acc += c;
        }
    }
    if (any < 0) {
        acc = neg ? LONG_MIN : LONG_MAX;
//      errno = ERANGE;
    } else if (neg)
        acc = -acc;
    if (endptr != 0)
        *endptr = (char *)(any ? s - 1 : nptr);
    return (acc);
}
#endif

#ifndef x_strdup
char *x_strdup(const char *s)
{
    int size = strlen(s)+1;
    char *dest = x_mem_alloc(size);
    memcpy(dest, s, size);
    return dest;
}
#endif

INT32 x_sema_delete (HANDLE_T  h_sema_hdl)
{
    return 0;
}

static U32 _state[5] = { 1, 1, 1, 1, 1 };
/* The state array must be initialized to not be all zero in the first four words */
uint32_t BSP_rand(void)
{
    /* Algorithm "xorwow" from p. 5 of Marsaglia, "Xorshift RNGs" */
    uint32_t s, t = _state[3];
    t ^= t >> 2;
    t ^= t << 1;
    _state[3] = _state[2]; _state[2] = _state[1]; _state[1] = s = _state[0];
    t ^= s;
    t ^= s << 4;
    _state[0] = t;
    return t + (_state[4] += 362437);
}

void BSP_srand(U32 seed)
{
    _state[0] = _state[1] = _state[2] = _state[3] = _state[4] = seed;
}

void abort(void)
{
    printf("!!!!!! ABORT !!!!!!\n");
    /* stop here and loop forever */
    while (1)
        ;
}
