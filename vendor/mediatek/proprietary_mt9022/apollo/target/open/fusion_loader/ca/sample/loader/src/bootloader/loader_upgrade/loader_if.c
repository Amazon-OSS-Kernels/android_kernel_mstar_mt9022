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

 //-----------------------------------------------------------------------------
 // Include files
 //-----------------------------------------------------------------------------
#include "MsTypes.h"
#include "wrap.h"
#include "loader_if.h"
#include <limits.h>

// dependency
#include "SysUtility.h" // for WriteByte and WriteRegBit
#include "drvPM.h" // for MDrv_PM_PowerOnMode
//-----------------------------------------------------------------------------
// Static variables
//-----------------------------------------------------------------------------
static LDR_DATA_T  _grLdrData;

//-----------------------------------------------------------------------------
/** LDR_GetLdrData(): get the loader data structure pointer.
 *
 *  @param  no parameter
 *  @retval LDR_DATA_T pointer. the pointer to loader data structure.
 */
//-----------------------------------------------------------------------------
LDR_DATA_T *LDR_GetLdrData(VOID)
{
    return &_grLdrData;
}

//-----------------------------------------------------------------------------
/** LDR_UsbVbusOn(): Turn on USB Vbus.
 *  This function is going to setup boot settings, such as GPIO_Init().
 *
 *  @param  void
 *  @retval void
 */
//-----------------------------------------------------------------------------
void LDR_UsbVbusOn(void)
{
    return;
}

//-----------------------------------------------------------------------------
/** LDR_isAndroidRecovery(): check android recovery tag in misc partition
 *
 *  @param  void
 *  @retval bool  0
 */
//-----------------------------------------------------------------------------
bool LDR_isAndroidRecovery(void)
{
    char *buf;
    const char *misc_name = "misc";
    UINT32 partId;
    int ret = FALSE;

    if (!Loader_GetPartIDByName(misc_name, &partId)) {
        buf = x_mem_alloc(512);
        Loader_ReadMsdc(partId, 0, buf, 512);
        if (!x_strcmp(buf, "boot-recovery") && buf[511] == 0) {
            buf[511] = 0xaa;
            Loader_WriteMsdc(partId, 0, buf, 512);
            ret = TRUE;
        }
        x_mem_free(buf);
    }

    return ret;
}

//-----------------------------------------------------------------------------
/** CHIP_Reboot(): reboot the platform by a watch dog.
 *  This function is going to reboot the platform after few ms.
 *
 *  @param  void
 *  @retval void
 */
//-----------------------------------------------------------------------------
void CHIP_Reboot(void)
{
    WriteRegBit( 0x1322, BIT0, BIT0);
    WriteByte( 0x2E5C, 0x79 );
    return;
}

//-----------------------------------------------------------------------------
/** CHIP_DisableWatchdog(): Disable watchdog
 *  This function is going to disable watchdog
 *
 *  @param  void
 *  @retval void
 */
//-----------------------------------------------------------------------------
void CHIP_DisableWatchdog(void)
{
    Write2Byte(0x300A,0x0000);
    Write2Byte(0x3008,0x0000);
    Write2Byte(0x3000,0x0001); //trigger
}

void LOADER_MtkEnvInitFunc(LDR_DATA_T *prLdrData, UINT32 fgValidFlag)
{
#ifdef CC_QUIET_HOT_BOOT_SUPPORT
    UINT32 u4Val;
    UINT32 u4Mode;

    u4Mode = ((prLdrData->rDtvCfg.u1Flags7 & DTVCFG_FLAG7_BOOT_MODE_BIT0) != 0) |
        (((prLdrData->rDtvCfg.u1Flags7 & DTVCFG_FLAG7_BOOT_MODE_BIT1) != 0) << 1);
    u4Val = MDrv_PM_PowerOnMode();
    if (u4Mode == 1 && u4Val == E_PM_POWERON_ACON)
    {
#ifndef CC_MTK_AUTO_TEST
        if (prLdrData->rDtvCfg.u1Flags & DTVCFG_FLAG_SYSTEM_STATE_ON)
        {
            Printf("\n[QHB] Previous system state is on, not enter QHB.\n");

            prLdrData->rDtvCfg.u1Flags4 &= (UINT8)~DTVCFG_FLAG4_QUIET_HOT_BOOT;
            UNUSED(EEPDTV_SetCfg(&prLdrData->rDtvCfg));
        }
        else
        {
            Printf("\n[QHB] Set QHB flag when AC on & Previous system state is off.\n");

            prLdrData->rDtvCfg.u1Flags4 |= (UINT8)DTVCFG_FLAG4_QUIET_HOT_BOOT;
            UNUSED(EEPDTV_SetCfg(&prLdrData->rDtvCfg));
        }
#else
        Printf("\n[QHB] Auto Test case, always not enter QHB.\n");

        prLdrData->rDtvCfg.u1Flags4 &= (UINT8)~DTVCFG_FLAG4_QUIET_HOT_BOOT;
        UNUSED(EEPDTV_SetCfg(&prLdrData->rDtvCfg));
#endif // CC_MTK_AUTO_TEST
    }

#endif // CC_QUIET_HOT_BOOT_SUPPORT
}
