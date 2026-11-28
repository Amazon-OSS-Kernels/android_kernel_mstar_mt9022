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
 * $RCSfile: fm_buf.c,v $
 * $Revision: #1 $
 * $Date: 2015/05/29 $
 * $Author: brianpc.huang $
 * $CCRevision: /main/DTV_X_HQ_int/DTV_X_ATSC/2 $
 * $SWAuthor: Yuchien Chen $
 * $MD5HEX: 9136bddef0a6437bdc61af581c31d9d8 $
 *
 * Description: 
 *         This file implements the buffer cache system.
 *---------------------------------------------------------------------------*/

/*-----------------------------------------------------------------------------
                    include files
-----------------------------------------------------------------------------*/
#include "u_common.h"
#include "u_handle.h"
#include "fm_buf.h"
#include "fm_rootfs.h"

/*-----------------------------------------------------------------------------
                    macros, defines, typedefs, enums
-----------------------------------------------------------------------------*/
#ifdef DEBUG_FM_LOADER
#undef x_dbg_stmt
#define x_dbg_stmt(fmt, args...)  Printf (fmt ,##args)
#else
#undef x_dbg_stmt
#define x_dbg_stmt(fmt...)
#endif

#undef x_dbg_abort
#define x_dbg_abort(a, b)
#define x_dbg_ctrl_stmt(fmt...)
#define dbg_eval_dbg_level(a)   (0)

#ifdef DEBUG_FM_LOADER
#undef DBG_INFO
#define DBG_INFO(_stmt)  x_dbg_stmt _stmt
#else
#undef DBG_INFO
#define DBG_INFO(fmt...)
#endif

#undef ASSERT
#define ASSERT(x)		((void)0)

#ifndef DEBUG_FM_BUF

#undef  DEBUG_TRACE
#define DEBUG_TRACE()

#endif /* DEBUG_FM_BUF */

typedef struct _FM_BUF_REQ_T
{
    FM_RW_ARG_T *pt_rw_req;
} FM_BUF_REQ_T;

typedef enum _FM_BUF_THREAD_STATE
{
    FM_BUF_THREAD_INIT = 0,
    FM_BUF_THREAD_RUN,
    FM_BUF_THREAD_KILL,
    FM_BUF_THREAD_OVER
} FM_BUF_THREAD_STATE;

/*-----------------------------------------------------------------------------
                    data declarations
-----------------------------------------------------------------------------*/
#ifdef DEBUG_FM_BUF
static UINT32 ui4_lru_cnt = 0;
#endif /* DEBUG_FM_BUF */

#if 0
static BOOL     b_inited        = FALSE;
static UINT32   ui4_free_spc    = FM_MAX_BUF_SPACE;
static UINT16   ui2_used_blk    = 0;
static UINT16   ui2_dirty_buf   = 0;
static HANDLE_T h_buf_cache_mtx = NULL_HANDLE;
static HANDLE_T h_buf_thrd_mtx  = NULL_HANDLE;
static HANDLE_T h_buf_thrd      = NULL_HANDLE;
static HANDLE_T h_buf_timer     = NULL_HANDLE;
static DLIST_T(_FM_BUF_T)       t_lru_buf_q;
static DLIST_T(_FM_BUF_T)       t_free_buf_q;
static DLIST_T(_FM_BUF_T)       t_dirty_buf_q;
static DLIST_T(_FM_BUF_T)       t_retry_buf_q;
static FM_BUF_THREAD_STATE      e_buf_thrd_state = FM_BUF_THREAD_INIT;
#endif

UINT8 *pui1_fm_buffer;

#ifdef DEBUG_FM_BUF

static BOOL b_cache_locked;

#define _fm_buf_lock_cache() \
    do { \
    } while (0)
    
#define _fm_buf_unlock_cache() \
    do { \
    } while (0)

static VOID _fm_buf_dump()
{
    FM_BUF_T *pt_buf;

    DBG_INFO(("[FM] Free buffer space:%d\n", (int)ui4_free_spc));
    DBG_INFO(("[FM] Dirty:\n"));
    DLIST_FOR_EACH(pt_buf, &t_dirty_buf_q, t_vlink)
    {
        DBG_INFO(("[FM] \t %s: %xh-%xh)\n",
                   pt_buf->pt_xent->ps_name,
                   (int)FM_BUF_ADDR(pt_buf->ui8_lbn),
                   (int)FM_BUF_ADDR(pt_buf->ui8_lbn) + (int)pt_buf->ui4_size));
    }

    DBG_INFO(("[FM] Clean:\n"));
    DLIST_FOR_EACH(pt_buf, &t_lru_buf_q, t_vlink)
    {
        DBG_INFO(("[FM] \t %s: %xh-%xh)\n",
                   pt_buf->pt_xent->ps_name,
                   (int)FM_BUF_ADDR(pt_buf->ui8_lbn),
                   (int)FM_BUF_ADDR(pt_buf->ui8_lbn) + (int)pt_buf->ui4_size));
    }
}

#else

#ifdef CC_MTK_LOADER

#ifdef x_crit_start
#undef x_crit_start
#endif

#ifdef x_crit_end
#undef x_crit_end
#endif

#define x_sprintf                   SPrintf
#define x_sema_create(a, b, c)      (OSR_OK)
#define x_sema_delete(a)
#define x_crit_start()              ((CRIT_STATE_T)0)
#define x_crit_end(a)
#ifdef DEBUG_FM_LOADER
#undef x_dbg_stmt
#define x_dbg_stmt(fmt, args...)  Printf (fmt ,##args)
#else
#undef x_dbg_stmt
#define x_dbg_stmt(fmt...)
#endif

#endif /* CC_MTK_LOADER */

#define _fm_buf_lock_cache() {}
#define _fm_buf_unlock_cache() {}

#endif /* DEBUG_FM_BUF */

#define _fm_buf_pause_buf_daemon() {}
    
#define _fm_buf_resume_buf_daemon() {}

/*-----------------------------------------------------------------------------
                    External functions implementations
 ----------------------------------------------------------------------------*/

/*-----------------------------------------------------------------------------
 * Name: fm_buf_read_write
 *
 * Description: Read/write function for upper layer file system.
 *
 * Inputs:  pt_rw_req
 *              Reference to FM_RW_ARG_T object.
 *          b_read
 *              Indicate if it is read or write operation.
 *
 * Outputs: -
 *
 * Returns: FMR_OK
 *              Success.
 *          Others
 *              Fail.
 ----------------------------------------------------------------------------*/
INT32 fm_buf_read_write(
    FM_RW_ARG_T     *pt_rw_req,
    BOOL            b_read)
{
    FM_RW_ARG_T     *pt_new_req;
    INT32           i4_ret = FMR_OK;
    ROOTFS_ENTRY_T  *pt_rent;
    UINT32 ui4_ofst_shift;

    ASSERT(pt_rw_req != NULL);
    ASSERT(pt_rw_req->pt_xent != NULL);
    ASSERT(pt_rw_req->pt_xent->pt_dev != NULL);
    ASSERT(pt_rw_req->pt_xent->pt_dev->h_driver != NULL_HANDLE);
    ASSERT(pt_rw_req->ui4_done_bytes == 0);
    ASSERT(pt_rw_req->pt_xent->pt_dev->ui8_space > pt_rw_req->ui8_offset);

    if ((pt_rw_req->ui2_flag & FM_IO_SYNC) == 0)
    {
#if 0 // [5391 loader]
        pt_new_req = x_mem_alloc(sizeof(FM_RW_ARG_T));
        if (pt_new_req == NULL)
        {
            return FMR_CORE;
        }
        *pt_new_req = *pt_rw_req;

        pt_rw_req = pt_new_req;
#else
        ASSERT(0);
#endif
    }

    pt_rent = ROOTFS_GET_ENT(pt_rw_req->pt_xent);

    if (IS_XENTRY_BLK(pt_rw_req->pt_xent))
    {
        if (IS_XENTRY_VIRT(pt_rw_req->pt_xent))   /* virtual device needs offset */
        {
            pt_rw_req->ui8_offset += 
                ((UINT64)pt_rent->u.pt_part->ui4_start_lba) * 
                pt_rw_req->pt_xent->pt_dev->t_blk.ui4_sec_size;
        }
    }
    else if (IS_XENTRY_CHR(pt_rw_req->pt_xent))
    {
        if (IS_XENTRY_VIRT(pt_rw_req->pt_xent))   /* virtual device needs offset */
        {
            pt_rw_req->ui8_offset += 
                ((UINT64)pt_rent->u.pt_part->ui4_start_lba) * 512;
        }
    }
    else
    {
        ASSERT(0);
    }

#if 0 // [5391 loader]
    i4_ret = _fm_buf_read_write_cache(pt_rw_req, b_read);
#else

  /*
        copied logic from _buf_read_write
  */

    if (pt_rw_req->ui2_flag & FM_IO_DIRECT)
    {
        pt_new_req = pt_rw_req;
    }
    else
    {
        pt_new_req = x_mem_alloc(sizeof(FM_RW_ARG_T));

        if (pt_new_req == NULL)
        {
            return FMR_CORE;
        }

        *pt_new_req = *pt_rw_req;

        pt_new_req->pv_data = pui1_fm_buffer;
 
        pt_new_req->ui8_offset = 
            (UINT64)((pt_new_req->ui8_offset / pt_new_req->pt_xent->pt_dev->t_blk.ui4_sec_size)
                * pt_new_req->pt_xent->pt_dev->t_blk.ui4_sec_size);

        ui4_ofst_shift = (UINT32)(pt_rw_req->ui8_offset - pt_new_req->ui8_offset);
        
        pt_new_req->ui4_count += ui4_ofst_shift;
        
        pt_new_req->ui4_count = 
            ((pt_new_req->ui4_count / pt_new_req->pt_xent->pt_dev->t_blk.ui4_sec_size)
            + ((TRUE == (pt_new_req->ui4_count % pt_new_req->pt_xent->pt_dev->t_blk.ui4_sec_size != 0))?(1):(0))) 
                * pt_new_req->pt_xent->pt_dev->t_blk.ui4_sec_size;

        ASSERT(pt_new_req->ui4_count <= (128 * 1024));

        pt_new_req->ui2_flag |= FM_IO_DIRECT;
    }

    if ((pt_new_req->ui8_offset + (UINT64)pt_new_req->ui4_count) >
        pt_new_req->pt_xent->pt_dev->ui8_space)
    {
        pt_new_req->ui4_count = (UINT32)(pt_new_req->pt_xent->pt_dev->ui8_space - 
                                  pt_new_req->ui8_offset);
    }

    ASSERT(pt_new_req->ui2_flag & FM_IO_DIRECT);
    ASSERT(pt_new_req->ui2_flag & FM_IO_SYNC);

    if (b_read)
    {
        ASSERT(pt_new_req->pt_xent->pt_xent_ops != NULL);
        ASSERT(pt_new_req->pt_xent->pt_xent_ops->pf_read != NULL);

        i4_ret = XENTRY_OP_READ(pt_new_req->pt_xent)(pt_new_req);
    }
    else
    {
#if 0
        ASSERT(pt_rw_req->pt_xent->pt_xent_ops != NULL);
        ASSERT(pt_rw_req->pt_xent->pt_xent_ops->pf_write != NULL);

        i4_ret = XENTRY_OP_WRITE(pt_new_req->pt_xent)(pt_new_req);
#else
        ASSERT(0);
#endif
    }

    ASSERT(pt_new_req->ui4_done_bytes == pt_new_req->ui4_count);

    if (!(pt_rw_req->ui2_flag & FM_IO_DIRECT))
    {
        ui4_ofst_shift = (UINT32)(pt_rw_req->ui8_offset - pt_new_req->ui8_offset);
    
        x_memcpy((void *) pt_rw_req->pv_data, 
                 (const void *) ((UINT32)pt_new_req->pv_data + ui4_ofst_shift), 
                 (SIZE_T) pt_rw_req->ui4_count);

        x_mem_free(pt_new_req);
    }

#endif
    /*
    if (pt_rw_req->e_async_cond == FM_ASYNC_COND_FAIL)
    {
        i4_ret = FMR_DEVICE_ERROR;
    }
    */

    return i4_ret;
}

#if 0
/*-----------------------------------------------------------------------------
 * Name: fm_buf_flush
 *
 * Description: Flush dirty buffers of the specified xentry.
 *
 * Inputs:  pt_xent
 *              Reference to xentry.
 *          b_sync
 *              Indicate if it is synchronous or asynchronous operation.
 *
 * Outputs: -
 *
 * Returns: FMR_OK
 *              Success.
 *          Others
 *              Fail.
 ----------------------------------------------------------------------------*/
INT32 fm_buf_flush(FM_XENTRY_T *pt_xent, BOOL b_sync)
{
    FM_BUF_T *pt_buf;
    INT32    i4_ret  = FMR_OK;
    
    ASSERT(pt_xent != NULL);
    ASSERT(IS_XENTRY_LOCKED(pt_xent));
    ASSERT(IS_XENTRY_BLK(pt_xent) || IS_XENTRY_CHR(pt_xent));

    _fm_buf_pause_buf_daemon();

    if (ui2_dirty_buf > 0)
    {
        DLIST_FOR_EACH(pt_buf, &pt_xent->t_buf_list, t_hlink)
        {
            i4_ret = _fm_buf_lock_buf(pt_buf, X_SEMA_OPTION_WAIT);
            if (i4_ret != FMR_OK)
            {
                break;
            }

            if (IS_BUF_DIRTY(pt_buf))
            {
                _fm_buf_lock_cache();

                if (IS_BUF_RETRY(pt_buf))
                {
                    DLIST_REMOVE(pt_buf, &t_retry_buf_q, t_vlink);
                    pt_buf->ui2_flags &= ~FM_BUF_FLAG_RETRY;
                }
                else
                {
                    DLIST_REMOVE(pt_buf, &t_dirty_buf_q, t_vlink);
                    ui2_dirty_buf--;
                }

                _fm_buf_unlock_cache();

                i4_ret = _fm_buf_flush_data(pt_buf);
            
                if (i4_ret != FMR_OK)
                {
                    DBG_ERROR(("[FM] ERR: Fail to flush buffer: %s: %xh-%xh\n",
                                 pt_buf->pt_xent->ps_name,
                                 (int)FM_BUF_ADDR(pt_buf->ui8_lbn),
                                 (int)FM_BUF_ADDR(pt_buf->ui8_lbn) + (int)pt_buf->ui4_size));

                    x_sema_unlock(pt_buf->h_sync);
                
                    _fm_buf_lock_cache();

                    DLIST_INSERT_TAIL(pt_buf, &t_dirty_buf_q, t_vlink);
                    ui2_dirty_buf++;
                
                    _fm_buf_unlock_cache();
                }
            }

            _fm_buf_unlock_buf(pt_buf);

            if (i4_ret != FMR_OK)
            {
                break;
            }
        }
    }

    _fm_buf_resume_buf_daemon();

    return i4_ret;
}


/*-----------------------------------------------------------------------------
 * Name: fm_buf_reclaim
 *
 * Description: Purge all used buffer blocks of the specified xentry. It is
 *              usually called when the xentry is no more referenced.
 *
 * Inputs:  pt_xent
 *              Reference to xentry.
 *          b_sync
 *              Indicate if it is synchronous or asynchronous operation.
 *
 * Outputs: -
 *
 * Returns: FMR_OK
 *              Success.
 *          Others
 *              Fail.
 ----------------------------------------------------------------------------*/
VOID fm_buf_reclaim(FM_XENTRY_T *pt_xent, BOOL b_sync)
{
    FM_BUF_T *pt_buf;
    INT32    i4_ret;
    
    ASSERT(pt_xent != NULL);
    ASSERT(IS_XENTRY_LOCKED(pt_xent));
    ASSERT(IS_XENTRY_BLK(pt_xent) || IS_XENTRY_CHR(pt_xent));

    _fm_buf_pause_buf_daemon();

    while ((pt_buf = DLIST_HEAD(&pt_xent->t_buf_list)) != NULL)
    {
        i4_ret = _fm_buf_lock_buf(pt_buf, X_SEMA_OPTION_WAIT);
        if (i4_ret != FMR_OK)
        {
            DBG_ERROR(("[FM] ERR: Fail to lock buffer\n"));
            break;
        }

        DLIST_REMOVE(pt_buf, &pt_xent->t_buf_list, t_hlink);

        _fm_buf_lock_cache();

        ASSERT(!IS_BUF_INVAL(pt_buf));
        
        if (!IS_BUF_DIRTY(pt_buf))
        {
            DLIST_REMOVE(pt_buf, &t_lru_buf_q, t_vlink);
        }
        else if (IS_BUF_RETRY(pt_buf))
        {
            DLIST_REMOVE(pt_buf, &t_retry_buf_q, t_vlink);
            pt_buf->ui2_flags &= ~(FM_BUF_FLAG_RETRY|FM_BUF_FLAG_DIRTY);
        }
        else
        {
            DLIST_REMOVE(pt_buf, &t_dirty_buf_q, t_vlink);
            pt_buf->ui2_flags &= ~FM_BUF_FLAG_DIRTY;
            ui2_dirty_buf--;
        }

        _fm_buf_unlock_cache();

        _fm_buf_release(pt_buf);

        _fm_buf_unlock_buf(pt_buf);
    }

    _fm_buf_resume_buf_daemon();
}


/*-----------------------------------------------------------------------------
 * Name: fm_buf_init
 *
 * Description: Initialize the buffer cache system.
 *
 * Inputs:  -
 *
 * Outputs: -
 *
 * Returns: FMR_OK
 *              Success.
 *          FMR_CORE
 *              OSAI error.
 ----------------------------------------------------------------------------*/
#endif

INT32 fm_buf_init(VOID)
{
#if 0
    INT32 i4_ret;

    if (b_inited == TRUE)
    {
        return FMR_OK;
    }

    DLIST_INIT(&t_lru_buf_q);
    DLIST_INIT(&t_free_buf_q);
    DLIST_INIT(&t_dirty_buf_q);
    DLIST_INIT(&t_retry_buf_q);

    i4_ret = x_sema_create(&h_buf_cache_mtx,
                           X_SEMA_TYPE_MUTEX,
                           X_SEMA_STATE_UNLOCK);
    if (i4_ret != OSR_OK)
    {
        DEBUG_TRACE();
        goto FAIL;
    }

    i4_ret = x_sema_create(&h_buf_thrd_mtx,
                           X_SEMA_TYPE_MUTEX,
                           X_SEMA_STATE_UNLOCK);
    if (i4_ret != OSR_OK)
    {
        DEBUG_TRACE();
        goto FAIL;
    }

    i4_ret = x_timer_create(&h_buf_timer);
    if (i4_ret != OSR_OK)
    {
        DEBUG_TRACE();
        goto FAIL;
    }

    i4_ret = x_timer_start(h_buf_timer,
                           FM_BUF_FLUSH_TIME,
                           X_TIMER_FLAG_REPEAT,
                           _fm_buf_wakeup_daemon,
                           NULL);
    if (i4_ret != OSR_OK)
    {
        DEBUG_TRACE();
        goto FAIL;
    }

    i4_ret = x_thread_create(&h_buf_thrd,
                             "fm_buf_thread",
                             (SIZE_T) 1024,
                             128,
                             _fm_buf_daemon_thread,
                             sizeof(FM_BUF_THREAD_STATE),
                             &e_buf_thrd_state);
    if (i4_ret != OSR_OK)
    {
        DEBUG_TRACE();
        goto FAIL;
    }

    while (e_buf_thrd_state == FM_BUF_THREAD_INIT)
    {
        x_thread_delay(1);
    }

    b_inited = TRUE;

    return FMR_OK;

FAIL:

    if (h_buf_timer != NULL_HANDLE)
    {
        x_timer_delete(h_buf_timer);
        h_buf_timer = NULL_HANDLE;
    }
    if (h_buf_thrd_mtx != NULL_HANDLE)
    {
        x_timer_delete(h_buf_thrd_mtx);
        h_buf_thrd_mtx = NULL_HANDLE;
    }
    if (h_buf_cache_mtx != NULL_HANDLE)
    {
        x_sema_delete(h_buf_cache_mtx);
        h_buf_cache_mtx = NULL_HANDLE;
    }

    return FMR_CORE;
#else

    // modify 32 to 64 for DCache alignment, please modify FM_MSDC_Get() pu4Data at the same time.
    //pui1_fm_buffer = x_mem_alloc(128 * 1024 + 32);
    pui1_fm_buffer = x_mem_alloc(128 * 1024 + 64);

    if (pui1_fm_buffer == NULL)
    {
        return FMR_CORE;
    }

    //pui1_fm_buffer = (UINT8 *)((((UINT32)pui1_fm_buffer / 32) + 1) * 32);
    pui1_fm_buffer = (UINT8 *)((((UINT32)pui1_fm_buffer / 64) + 1) * 64);

    return FMR_OK;

#endif
}

