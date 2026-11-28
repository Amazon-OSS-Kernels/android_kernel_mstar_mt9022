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
 * $RCSfile: ubootenv.c,v $
 * $Revision: #1 $
 *
 *---------------------------------------------------------------------------*/
#include <stdio.h>
#include <limits.h>
#include "u_common.h"
#include "x_bim.h"
#include "msdc_if.h"

extern char *x_strdup(const char *s);
extern void *memmove(void *dest, const void *src, size_t n);
extern char *strcpy(char *dest, const char *src);
extern int strncmp(const char *s1, const char *s2, size_t n);

#define UBOOT_PARTITION "MPOOL"
#define UBOOT_ENVSIZE (64*1024)

static char *_ubootenv;

/* Simple public domain implementation of the standard CRC32 checksum. */
static uint32_t crc32_for_byte(uint32_t r) {
    int j;
    for(j = 0; j < 8; ++j)
        r = (r & 1? 0: (uint32_t)0xEDB88320L) ^ r >> 1;
    return r ^ (uint32_t)0xFF000000L;
}

void crc32(const void *data, size_t n_bytes, uint32_t* crc) {
    static uint32_t *table = NULL;
    size_t i;
    uint32_t res = *crc;
    if(!table) {
        table = (uint32_t*)x_mem_alloc(sizeof(uint32_t)*0x100);
        for(i = 0; i < 0x100; ++i)
            table[i] = crc32_for_byte(i);
    }
    for(i = 0; i < n_bytes; ++i)
        res = table[(uint8_t)res ^ ((uint8_t*)data)[i]] ^ res >> 8;
    *crc = res;
}

static int _uenv_readraw(void)
{
    uint32_t pid;
    if (Loader_GetPartIDByName((char*)UBOOT_PARTITION, &pid)) {
        return ERR_UENV_NO_PARTITION;
    }
    int part_size = Loader_GetPartSizeByPartID(pid);
    int offset = part_size - UBOOT_ENVSIZE*2;
    if (offset < 0) {
        return ERR_UENV_WRONG_SIZE;
    }

    for (; offset < part_size; offset += UBOOT_ENVSIZE) {
        if (Loader_ReadMsdc(pid, offset, _ubootenv, UBOOT_ENVSIZE) != UBOOT_ENVSIZE)
            return ERR_UENV_WRONG_SIZE;
        uint32_t crc = 0;
        crc32(_ubootenv+4, UBOOT_ENVSIZE-4, &crc);
        if ( *(uint32_t*)_ubootenv == crc )
            return ERR_UENV_OK;
    }
    x_memset(_ubootenv, 0, UBOOT_ENVSIZE);
    return ERR_UENV_INVALID;
}

static int _uenv_writeraw(void)
{
    uint32_t pid;
    if (Loader_GetPartIDByName((char*)UBOOT_PARTITION, &pid)) {
        return ERR_UENV_NO_PARTITION;
    }
    int part_size = Loader_GetPartSizeByPartID(pid);
    int offset = part_size - UBOOT_ENVSIZE*2;
    if (offset < 0) {
        return ERR_UENV_WRONG_SIZE;
    }

    /* update uenv CRC */
    uint32_t crc = 0;
    crc32(_ubootenv+4, UBOOT_ENVSIZE-4, &crc);
    *(uint32_t*)_ubootenv = crc;

    for (; offset < part_size; offset += UBOOT_ENVSIZE) {
        if (Loader_WriteMsdc(pid, offset, _ubootenv, UBOOT_ENVSIZE) != UBOOT_ENVSIZE)
            return ERR_UENV_WRITE_FAIL;
    }
    return ERR_UENV_OK;
}

static int _uenv_find_tail(int *pos)
{
    int i=4;
    while (i < UBOOT_ENVSIZE && !(_ubootenv[i-1] == 0 && _ubootenv[i] == 0))
        i++;
    if (i >= UBOOT_ENVSIZE)
        return ERR_UENV_NOTFOUND;

    *pos = i;
    return ERR_UENV_OK;
}

static int _uenv_init(BOOL force)
{
    if (!force && _ubootenv)
        return ERR_UENV_OK;

    if (!_ubootenv)
        _ubootenv = (char *)x_mem_alloc(UBOOT_ENVSIZE);

    int ret = _uenv_readraw();
    if (ret)
        printf("uenv_init fail. return %d\n", ret);

    return ret;
}

static char *_find_next_string(char *p, char *endp)
{
    while (p && p < endp && *p != 0) {
            ++p;
    }
    p++;
    if (p >= endp)
        p = NULL;
    return p;
}

#if 0 // Debug print
int uenv_printall(void)
{
    int ret;

    if ((ret = _uenv_init(0)))
        return ret;

    char *p = _ubootenv + 4;
    char *endp = _ubootenv + UBOOT_ENVSIZE;
    while (p && p < endp && *p) {
        printf("uenv: %s\n", p);
        p = _find_next_string(p, endp);
    }
    return 0;
}
#endif

int uenv_get(const char *varstr, char **valstr)
{
    int ret;

    *valstr = NULL;
    if ((ret = _uenv_init(0)))
        return ret;

    int varlen = strlen(varstr);
    char *p = _ubootenv + 4;
    char *endp = _ubootenv + UBOOT_ENVSIZE;
    while (p && p < endp && *p) {
        if (!memcmp(varstr, p, varlen) && p[varlen] == '=') {
            *valstr = p+varlen+1;
            return ERR_UENV_OK;
        }
        p = _find_next_string(p, endp);
    }
    return ERR_UENV_NOTFOUND;
}

static void _uenv_preserved_dump(struct uenv_preserved_t *ctx)
{
    int i;
    for (i=0; i<ctx->size; i++) {
        if (ctx->values[i])
            printf("[uboot env] SAVE '%s=%s'\n",
                    ctx->names[i], ctx->values[i]);
    }
}

void uenv_preserved_init(struct uenv_preserved_t *ctx, char *preserved_str)
{
    // init ctx before return. It's safe to call uenv_preserved_deinit() later
    memset(ctx, 0, sizeof(*ctx));

    if (preserved_str == NULL || preserved_str[0] == 0)
        return;

    char *str = x_strdup(preserved_str);

    ctx->size = 1;
    int i = 0;
    while (str[i]) {
        if (str[i] == ',')
            ctx->size++;
        i++;
    }
    ctx->names = x_mem_calloc(sizeof(char*), ctx->size);
    ctx->values = x_mem_calloc(sizeof(char*), ctx->size);

    int n = 0;
    i = 0;
    ctx->names[n++] = str;
    while (str[i]) {
        if (str[i] == ',') {
            str[i] = 0;
            ctx->names[n++] = str+i+1;
        }
        i++;
    }
    ctx->str = str;

    for (i=0; i<ctx->size; i++) {
        char *val;
        if (!uenv_get(ctx->names[i], &val))
            ctx->values[i] = x_strdup(val);
    }
    _uenv_preserved_dump(ctx);
}

void uenv_preserved_deinit(struct uenv_preserved_t *ctx)
{
    int i;

    for (i=0; i<ctx->size; i++)
        x_mem_free(ctx->values[i]);

    if (ctx->names)
        x_mem_free(ctx->names);

    if (ctx->values)
        x_mem_free(ctx->values);

    if (ctx->str)
        x_mem_free(ctx->str);

    x_memset(ctx, 0, sizeof(*ctx));
}

int uenv_preserved_append(struct uenv_preserved_t *ctx)
{
    int pos;
    int ret;
    int i;
    int changed = 0;

    /* reload uboot env from eMMC */
    if ((ret = _uenv_init(1)))
        return ret;

    /* the preserved uenv strings are appended to the end of env buffer.
     * TODO: use uenv_delvalue() and uenv_addvalue() to rewrite this
     */
    if ((ret = _uenv_find_tail(&pos)))
        return ret;

    for (i=0; i<ctx->size; i++) {
        char *oldval;
        int oldpos = pos;
        if (ctx->values[i] == NULL)
            continue;
        if (!uenv_get(ctx->names[i], &oldval)) {
            printf("[uboot env] SKIP '%s=%s' because '%s=%s' is in new uboot env\n",
                    ctx->names[i], ctx->values[i], ctx->names[i], oldval);
            continue;
        }
        snprintf(_ubootenv+pos, UBOOT_ENVSIZE-pos,
                "%s=%s", ctx->names[i], ctx->values[i]);
        pos += strlen(_ubootenv+pos)+1;
        printf("[uboot env] RESTORE '%s'\n", _ubootenv+oldpos);
        changed = 1;
    }
    if (changed) {
        return _uenv_writeraw();
    }
    return ERR_UENV_OK;
}

static char *get_uenv_tail()
{
    char *p = _ubootenv + 4;
    char *endp = _ubootenv + UBOOT_ENVSIZE;

    do {
        p = _find_next_string(p, endp);
    } while(*p != 0);

    return p;
}

static int uenv_delvalue(char *name)
{
    char *p = _ubootenv + 4;
    char *endp = _ubootenv + UBOOT_ENVSIZE;
    int name_len = strlen(name);

    while(p != 0 && *p != 0){
        if (strncmp(p, name, name_len) == 0 && p[name_len] == '='){
            char *next_entry = p + strlen(p) + 1;
            memmove(p, next_entry, (size_t)(endp - next_entry));
            break;
        }
        p = _find_next_string(p,endp);
    }
    return 0;
}

static int uenv_addvalue(char *name,char *value)
{
    char *p = _ubootenv + 4;
    char *endp = _ubootenv + UBOOT_ENVSIZE;
    char *tailp;
    char *buff = malloc(128);

    if(buff == NULL) {
        printf("%s:%d: malloc fail.\n", __func__, __LINE__);
        return -1;
    }
    memset(buff,0,128);

    while (p != NULL && *p != '\0' && strcmp(p, name) < 0) {
        p = _find_next_string(p, endp);
    }

    if (p == NULL) {
        free(buff);
        printf("%s:%d: p is a NULL pointer.\n", __func__, __LINE__);
        return -1;
    }

    snprintf(buff, 128, "%s=%s", name, value);

    tailp = get_uenv_tail();
    memmove(p + strlen(buff) + 1, p, (size_t)(tailp - p));
    memcpy(p, buff, strlen(buff) + 1);

    free(buff);

    return 0;
}

int uenv_update_value(char * name,char * newvalue)
{
    int ret;
    if ((ret = _uenv_init(0)))
        return ret;

    if (name == NULL) {
        printf("name cannot be empty.\n");
        return -1;
    }

    uenv_delvalue(name);

    if (newvalue != NULL)
        uenv_addvalue(name,newvalue);

    return _uenv_writeraw();
}

int uenv_verctl()
{
    char *verctl;

    if (uenv_get("version_control",&verctl) != ERR_UENV_OK)
        return -1;

    if(strcmp(verctl,"on") == 0)
        return 0;
    else
        return 1;
}
