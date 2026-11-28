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
 * $Date: 2018/06/22 $
 * $RCSfile: wrap.h,v $
 * $Revision: #1 $
 *
 *---------------------------------------------------------------------------*/

/** @file wrap.h
 *  wrap mtk types and funcstions
 */
#ifndef __WRAP_H__
#define __WRAP_H__

#include "datatype.h"
#include <stdlib.h>
#include <string.h>

/* set 1 if HEAP starts at 0x60000000, non-cached area */
#define HEAP_NONCACHED 0

#define MTK_PROFILE_DECL()  U32 _t1=0, _t2=0
#define MTK_PROFILE_ON()    _t1 = MsOS_GetSystemTime()
#define MTK_PROFILE_OFF(fmt)   do { \
        _t2 = MsOS_GetSystemTime(); \
        printf("%s[%d]: MTK_PROFILE %d ms for " fmt "\n", __func__, __LINE__, _t2-_t1); \
    } while (0)

#define EXTERN extern

#define x_align(ptr, size) (((uint8_t)(ptr)+(size)-1) & ~(size-1))

#ifndef KSEG02KSEG1
#define KSEG02KSEG1(addr)       ((void *)((U32)(addr)|0x20000000))  //cached -> unchched
#endif
#ifndef KSEG12KSEG0
#define KSEG12KSEG0(addr)       ((void *)((U32)(addr)&~0x20000000)) //unchched -> cached
#endif

#define MEM_CACHED      KSEG12KSEG0
#define MEM_NONCACHED   KSEG02KSEG1

#if HEAP_NONCACHED
inline static void *x_mem_align(size_t alignment, size_t size) {
    void *ptr = memalign(alignment, size);
    if (ptr) ptr = MEM_CACHED(ptr);
    return ptr;
}
inline static void *x_mem_alloc(size_t size) {
    void *ptr = malloc(size);
    if (ptr) ptr = MEM_CACHED(ptr);
    return ptr;
}
inline static void x_mem_free(void *ptr) { if (ptr) free(MEM_NONCACHED(ptr)); }
inline static void *x_mem_calloc(U32 nmemb, size_t size) {
    void *ptr = malloc(nmemb*size);
    if (ptr) {
        ptr = MEM_CACHED(ptr);
        memset(ptr, 0, nmemb*size);
    }
    return ptr;
}
inline static void *x_mem_realloc(void *ptr, size_t size) {
    if (ptr) {
        void *new_ptr = realloc(MEM_NONCACHED(ptr), size);
        if (new_ptr && new_ptr != MEM_NONCACHED(ptr))
            memcpy(MEM_CACHED(new_ptr), ptr, size);
        ptr = new_ptr;
    }
    else
        ptr = malloc(size);
    if (ptr) ptr = MEM_CACHED(ptr);
    return ptr;
}
#else
#define x_mem_calloc    calloc
#define x_mem_alloc     malloc
#define x_mem_realloc   realloc
#define x_mem_free      free
#define x_mem_align     memalign
#endif
#define x_memset        memset
#define x_memcpy        memcpy
#define x_memcmp        memcmp

#define x_strlen        strlen
//#define x_strcat        strcat
#define x_strcpy        strcpy
#define x_strncpy       strncpy
#define x_strcmp        strcmp
#define x_strncmp       strncmp
#define x_strncat       strncat
//#define x_strtoll       strtoll

extern size_t x_strlcpy(char *dst, const char *src, size_t siz);

// Maxim:  MsOS_DelayTask : 17.5ms , MsOS_DelayTaskUs: 1us
#if defined(CONFIG_MSTAR_MAXIM)
    #define mdelay(x)       MsOS_DelayTaskUs((x)*1000L)
    #define udelay          MsOS_DelayTaskUs
#elif defined(CONFIG_MSTAR_M5621)
    #define mdelay          MsOS_DelayTask
    #define udelay          MsOS_DelayTaskUs
#else
    #define mdelay          MsOS_DelayTask
    #define udelay          MsOS_DelayTaskUs
#endif
#define HAL_Delay       mdelay
#define HAL_Delay_us    udelay
void MsOS_DelayTask (U32 u32Ms);
void MsOS_DelayTaskUs (U32 u32Us);
static inline void x_thread_delay(UINT32 ms) { mdelay(ms); }

#define Printf          printf
#define SPrintf         sprintf
#define SNPrintf         snprintf

#define VERIFY(x)       ((void)(x))

typedef long long INT64;
typedef unsigned long long UINT64;
typedef S16 INT16;
#ifndef _TYPEDEF_INT32_
#define _TYPEDEF_INT32_
typedef S32 INT32;
#endif
typedef char CHAR;
typedef bool BOOL;
typedef unsigned short UINT16;
typedef UINT32 HANDLE_T;

typedef UINT8* UPTR;

#ifndef VOID
#define VOID void
#endif

typedef struct {
    UINT32      u4Seconds;          // Number of seconds from startup
    UINT32      u4Micros;           // Remainder in microsecond
} HAL_TIME_T;

extern UINT32 MsOS_GetSystemTime (void);
static inline void HAL_GetTime(HAL_TIME_T *ht)
{
    UINT32 t = MsOS_GetSystemTime();

    ht->u4Seconds = t / 1000;
    ht->u4Micros = (t - ht->u4Seconds*1000)*1000;
}

static inline void HalFlushInvalidateDCacheMultipleLine(UCHAR* src, int size)
{
}

extern char *strtok(char *str, const char *delim);
extern INT64 x_strtoll (const CHAR* nptr, CHAR** endptr, UINT8 base);

static inline UINT32 StrToInt(const CHAR* str) {
    return (UINT32)x_strtoll(str, NULL, 10);
}

#define ASSERT(cond) do { if (!(cond)) { printf("%s:%s[%d] ASSERT(" #cond ") FAIL!!\n", __FILE__, __func__, __LINE__); } } while (0)

#define pr_warn(fmt, ...)      do { printf("[%s:%d]: " fmt, __func__, __LINE__, ##__VA_ARGS__); } while (0)

#endif
