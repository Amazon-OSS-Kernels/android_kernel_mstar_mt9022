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
#include "wrap.h"
#include "loader_if.h"
#include "eeprom_if.h"
#include "drvcust_if.h"
#include "musb3_if.h"
#include "msdc_if.h"
#include "x_dlm.h"

#include "eMMC.h" // todo

#include "x_fm.h"
#include "x_fm_fat.h"
#include "fm_ufs.h"
//#include "x_bim.h"
#include "x_ldr_env.h"
//#include "x_pwr_ctrl.h"
//#include "x_hal_io.h"

#include "x_pdwnc.h"
#include "handle.h"
#include "x_os.h"

#include "MsTypes.h"
#include "drvPWM.h"

#define BOOTLOADER_UPGRADE_TAGS 1
#define EMMC_WRITE_SKIP_ZERO 1
#define SKIP_INTEGRITY_CHECK 0
#define ROM_UPGRADE_MAGIC 0x4f9b7ee0

/* Preserve uboot env variable if it is in old uboot envs.
 * Separated by comma. e.g. ethaddr,macaddr */
#ifndef UBOOTENV_PRESERVED_STRING
#define UBOOTENV_PRESERVED_STRING ""
#endif
//-----------------------------------------------------------------------------
// Type definitions
//-----------------------------------------------------------------------------
typedef enum
{
    NAND = 0,   //  NAND also include eMMC type.
    NOR = 1,    // Unused now.
} LDR_UPG_FLASH_TYPE_T;

typedef struct _LDR_UPG_CFG_
{
    CHAR                    szTagName[5];
    LDR_UPG_FLASH_TYPE_T    eFlashType;
    UINT8                   u1PartitionID;
} LDR_UPG_CFG_T;

#define MAX_UPG_CFG_NUM         (64)
#define USB_ROOT_PATH           "/mnt/usb_0"
#define MSDC_ROOT_PATH          "mnt/msdc_0"

//upgrade led indicator
#define LED_LOOP_COUNT          500
static int upgrade_led_period = -1;
//-----------------------------------------------------------------------------
// Static variables
//-----------------------------------------------------------------------------

//For Identify USB or SD/MMC Upgrade
static UINT32 _fgDeviceType = 0;
static UINT64 _u8FileSize = 0;
static CHAR   _szFileName[64];
static UINT32 _u4BufSize;
static UINT64 _u8ImageStartAddr;
static UINT32 _u1CurrentPartitionId = 0xFF;
static BOOL   preloaderflag = 1;
static CHAR   is_loader_written = 0;
static INT32 upgrade_led_number = 0;

static LDR_UPG_CFG_T _arUpgCfg[MAX_UPG_CFG_NUM];
static UINT32 _u4NoOfTags;

#if defined(CC_SDMMC_SUPPORT) || defined(CC_EMMC_UPGRADE_SUPPORT)
static CHAR   _szPartitionName[40];
static UINT32 _u4UpgradeByEmmcRaw = 0xFF;
#endif
//-----------------------------------------------------------------------------
// external functions
//-----------------------------------------------------------------------------
extern UINT64 Loader_GetPartOffsetByPartID(UINT32 u4PartId);
extern UINT64 Loader_GetPartSizeByPartID(UINT32 u4PartId);
//extern void vDrvTurnOnBacklt(void);
extern UINT32 StrToInt(const CHAR*);

#if defined(CC_SDMMC_SUPPORT) || defined(CC_EMMC_UPGRADE_SUPPORT)
extern void FM_MSDC_Set_Part_ID(UINT32 ui4_part_id);
#endif

INT32 LDR_UpdateLEDIndicator(INT32 i4Val);

UINT32 _fgupgrading =0;
UINT32 _flash_verbose_log = 0;

//-----------------------------------------------------------------------------
// internal functions implement.
//-----------------------------------------------------------------------------
//-----------------------------------------------------------------------------
/** LDR_isBufferZero():
 *  This function scan input buffer and return true if buffer contains all zeros
 *
 *  @param  void   *pvMemPtr
 *  @param  UINT32  u4Size
 *  @retval bool
 */
//-----------------------------------------------------------------------------
static bool LDR_isBufferZero(void *pvMemPtr, UINT32 u4Size)
{
    return !(*(UINT32*)pvMemPtr || memcmp(pvMemPtr, pvMemPtr+sizeof(UINT32), u4Size-sizeof(UINT32)));
}

static INT32 _LdrSetUpgradeBit(LDR_DATA_T *prLdrData, UINT8 u1Ch)
{
    UINT32 i4Ret;

    if (u1Ch == 0)
    {
        prLdrData->rDtvCfg.u1Flags &= (UINT8)(~(DTVCFG_FLAG_USB_UPGRADE_ON));
    }
    else if (u1Ch == 1)
    {
        prLdrData->rDtvCfg.u1Flags |= (DTVCFG_FLAG_USB_UPGRADE_ON);
    }

    i4Ret = EEPDTV_SetCfg(&prLdrData->rDtvCfg);
    if (i4Ret)
    {
        printf("eeprom write failed, return %d.\n", (int)i4Ret);
    }

    return 0;
}

static INT32 _LdrSetUpgradeBit_1(LDR_DATA_T *prLdrData, UINT8 u1Ch)
{
    UINT32 i4Ret;

    if (u1Ch == 0)
    {
    	 printf("\n _LdrSetUpgradeBit_1 set to 0\n");
        prLdrData->rDtvCfg.u1Flags2 &= (UINT8)(~(DTVCFG_FLAG2_UPGRADE_GO));
    }
    else if (u1Ch == 1)
    {
    	printf("\n _LdrSetUpgradeBit_1 set to 1\n");
        prLdrData->rDtvCfg.u1Flags2 |= (DTVCFG_FLAG2_UPGRADE_GO);
    }

    i4Ret = EEPDTV_SetCfg(&prLdrData->rDtvCfg);
    if (i4Ret)
    {
        printf("_LdrSetUpgradeBit_1 EEP write failed, return %d\n", (unsigned int)i4Ret);
    }

    return 0;
}

static INT32 _LdrUsbMount(void)
{
    int i4_ret;
    UINT32 ui4_part_ns, ui4_cnt;
    VOID*          pv_mem_addr;
    SIZE_T         z_mem_size;

    /*  1. dev point creation */
    i4_ret = x_fm_create_dir(FM_ROOT_HANDLE, "/dev", 0666);

    if (i4_ret == FMR_OK)
    {
        printf("/dev is created.\n");
    }
    else if (i4_ret != FMR_OK)
    {
        if (i4_ret == FMR_EXIST)
        {
            printf("/dev is already existed, That is OK.\n");
        }
        else
        {
            printf("make /dev fail, return value: %d.\n", i4_ret);
            goto func_exit;
        }
    }

    /*  2. mount point creation */
    i4_ret = x_fm_create_dir(FM_ROOT_HANDLE, "/mnt", 0666);

    if (i4_ret == FMR_OK)
    {
        printf("/mnt is created.\n");
    }
    else if (i4_ret != FMR_OK)
    {
        if (i4_ret == FMR_EXIST)
        {
            printf("/mnt is already existed, That is OK.\n");
        }
        else
        {
            printf("make /mnt fail, return value: %d.\n", i4_ret);
            goto func_exit;
        }
    }

    /*  3. make entry for USB */
    i4_ret = x_fm_make_entry(FM_ROOT_HANDLE,
                             "/dev/usb",
                             FM_MODE_TYPE_BLK | FM_MODE_DEV_TRUE | 0660,
                             FM_DRVT_USB_MASS_STORAGE,
                             0);

    if (i4_ret == FMR_OK)
    {
        printf("/dev/usb is created.\n");
    }
    else if (i4_ret != FMR_OK)
    {
        if (i4_ret == FMR_EXIST)
        {
            printf("/dev/usb is already existed, That is OK.\n");
        }
        else
        {
            printf("make /dev/usb fail, return value: %d.\n", i4_ret);
            goto func_exit;
        }
    }

    /*  4. init handle library  */
    #undef MAX_NUM_HANDLES
    #undef HANDLE_MEM_SIZE
    #define MAX_NUM_HANDLES     (1024)
    #define HANDLE_MEM_SIZE     (64*1024)
    pv_mem_addr = x_mem_calloc(1, HANDLE_MEM_SIZE);
    z_mem_size = HANDLE_MEM_SIZE;

    i4_ret = handle_init(MAX_NUM_HANDLES,
                              &pv_mem_addr,
                              &z_mem_size);

    if (i4_ret != FMR_OK)
    {
        printf("init handle library error, return value: %d.\n", i4_ret);
        goto func_exit;
    }

    /*  5. parse drive  */
    i4_ret = x_fm_parse_drive(FM_ROOT_HANDLE,
                              "/dev/usb",
                              (VOID *) NULL);

    if (i4_ret != FMR_OK)
    {
        printf("parse drive error, return value: %d.\n", i4_ret);
        goto func_exit;
    }

    /*  6. get partition ns */
    i4_ret = x_fm_get_part_ns(FM_ROOT_HANDLE,
                              (const char *) "/dev/usb",
                              &ui4_part_ns);

    if (i4_ret != FMR_OK)
    {
        printf("get partition ns fail, return value: %d.\n", i4_ret);
        goto func_exit;
    }

    for (ui4_cnt = 0; ui4_cnt < ui4_part_ns; ui4_cnt++)
    {
        FM_PART_INFO_T t_part_info;

        char ps_dev_name[40];
        char ps_mnt_name[40];

        i4_ret = x_fm_get_part_info(FM_ROOT_HANDLE,
                                    (const char *) "/dev/usb",
                                    ui4_cnt,
                                    &t_part_info);

        if (i4_ret != FMR_OK)
        {
            printf("x_fm_get_part_info fail, return value: %d.\n", i4_ret);
            goto func_exit;
        }

        x_strlcpy((char *)ps_dev_name, "/dev/", sizeof(ps_dev_name));
        x_strlcpy((char *)ps_mnt_name, "/mnt/", sizeof(ps_mnt_name));

        x_strcat((char *) ps_dev_name, (const char *) t_part_info.ps_part_name);
        x_strcat((char *) ps_mnt_name, (const char *) t_part_info.ps_part_name);

        i4_ret = x_fm_create_dir(FM_ROOT_HANDLE, ps_mnt_name, 0666);

        if (i4_ret == FMR_OK)
        {
            printf("%s is created.\n", ps_mnt_name);
        }
        else
        {
            if (i4_ret == FMR_EXIST)
            {
                printf("%s is already existed, That is OK.\n", ps_mnt_name);
            }
            else
            {
                printf("make %s fail, return value: %d.\n", ps_mnt_name, i4_ret);
                goto func_exit;
            }
        }

        i4_ret = x_fm_mount(FM_ROOT_HANDLE, ps_dev_name, FM_ROOT_HANDLE, ps_mnt_name);

        if (i4_ret == FMR_OK)
        {
            printf("%s is mounted as %s.\n", ps_dev_name, ps_mnt_name);
#ifdef LOADER_ONLY_MOUNT_FIRST_FAT32_PARTITION
            break;
#endif
        }
        else
        {
            printf("ERR: mount %s as %s fail, return value: %d.\n", ps_dev_name, ps_mnt_name, i4_ret);
            goto func_exit;
        }
    }
    return 0;

func_exit:

    return 1;
}

#if defined(CC_SDMMC_SUPPORT) || defined(CC_EMMC_UPGRADE_SUPPORT)
static INT32 _LdrSDMount(void)
{
    int i4_ret;
    UINT32 ui4_part_ns, ui4_cnt;
    VOID*          pv_mem_addr;
    SIZE_T         z_mem_size;

    /*  1. dev point creation */
    i4_ret = x_fm_create_dir(FM_ROOT_HANDLE, "/dev", 0666);

    if (i4_ret == FMR_OK)
    {
        printf("/dev is created.\n");
    }
    else if (i4_ret != FMR_OK)
    {
        if (i4_ret == FMR_EXIST)
        {
            printf("/dev is already existed, That is OK.\n");
        }
        else
        {
            printf("make /dev fail, return value: %d.\n", i4_ret);
            goto func_exit;
        }
    }

    /*  2. mount point creation */
    i4_ret = x_fm_create_dir(FM_ROOT_HANDLE, "/mnt", 0666);

    if (i4_ret == FMR_OK)
    {
        printf("/mnt is created.\n");
    }
    else if (i4_ret != FMR_OK)
    {
        if (i4_ret == FMR_EXIST)
        {
            printf("/mnt is already existed, That is OK.\n");
        }
        else
        {
            printf("make /mnt fail, return value: %d.\n", i4_ret);
            goto func_exit;
        }
    }

    /*  3. make entry for USB */
    i4_ret = x_fm_make_entry(FM_ROOT_HANDLE,
                             "/dev/msdc",
                             FM_MODE_TYPE_BLK | FM_MODE_DEV_TRUE | 0660,
                             FM_DRVT_MEM_CARD,
                             0);

    if (i4_ret == FMR_OK)
    {
        printf("/dev/msdc is created.\n");
    }
    else if (i4_ret != FMR_OK)
    {
        if (i4_ret == FMR_EXIST)
        {
            printf("/dev/msdc is already existed, That is OK.\n");
        }
        else
        {
            printf("make /dev/msdc fail, return value: %d.\n", i4_ret);
            goto func_exit;
        }
    }
    
    /*  4. init handle library  */
    #undef MAX_NUM_HANDLES
    #undef HANDLE_MEM_SIZE
    #define MAX_NUM_HANDLES     (1024)
    #define HANDLE_MEM_SIZE     (64*1024)

    pv_mem_addr = x_mem_calloc(1, HANDLE_MEM_SIZE);
    z_mem_size = HANDLE_MEM_SIZE;

    i4_ret = handle_init(MAX_NUM_HANDLES,
                              &pv_mem_addr,
                              &z_mem_size);

    if (i4_ret != FMR_OK)
    {
        printf("init handle library error, return value: %d.\n", i4_ret);
        goto func_exit;
    }

    /*  5. parse drive  */
    i4_ret = x_fm_parse_drive(FM_ROOT_HANDLE,
                              "/dev/msdc",
                              (VOID *) NULL);

    if (i4_ret != FMR_OK)
    {
        printf("parse drive error, return value: %d.\n", i4_ret);
        goto func_exit;
    }

    /*  6. get partition ns */
    i4_ret = x_fm_get_part_ns(FM_ROOT_HANDLE,
                              (const char *) "/dev/msdc",
                              &ui4_part_ns);

    if (i4_ret != FMR_OK)
    {
        printf("get partition ns fail, return value: %d.\n", i4_ret);
        goto func_exit;
    }

    for (ui4_cnt = 0; ui4_cnt < ui4_part_ns; ui4_cnt++)
    {
        FM_PART_INFO_T t_part_info;

        char ps_dev_name[40];
        char ps_mnt_name[40];

        i4_ret = x_fm_get_part_info(FM_ROOT_HANDLE,
                                    (const char *) "/dev/msdc",
                                    ui4_cnt,
                                    &t_part_info);

        if (i4_ret != FMR_OK)
        {
            printf("x_fm_get_part_info fail, return value: %d.\n", i4_ret);
            goto func_exit;
        }

        x_strlcpy((char *) ps_dev_name, "/dev/", sizeof(ps_dev_name));
        x_strlcpy((char *) ps_mnt_name, "/mnt/", sizeof(ps_mnt_name));

        x_strcat((char *) ps_dev_name, (const char *) t_part_info.ps_part_name);
        x_strcat((char *) ps_mnt_name, (const char *) t_part_info.ps_part_name);

        i4_ret = x_fm_create_dir(FM_ROOT_HANDLE, ps_mnt_name, 0666);

        if (i4_ret == FMR_OK)
        {
            printf("%s is created.\n", ps_mnt_name);
        }
        else
        {
            if (i4_ret == FMR_EXIST)
            {
                printf("%s is already existed, That is OK.\n", ps_mnt_name);
            }
            else
            {
                printf("make %s fail, return value: %d.\n", ps_mnt_name, i4_ret);
                goto func_exit;
            }
        }

        i4_ret = x_fm_mount(FM_ROOT_HANDLE, ps_dev_name, FM_ROOT_HANDLE, ps_mnt_name);

        if (i4_ret == FMR_OK)
        {
            printf("%s is mounted as %s.\n", ps_dev_name, ps_mnt_name);
        }
        else
        {
            printf("ERR: mount %s as %s fail, return value: %d.\n", ps_dev_name, ps_mnt_name, i4_ret);
            goto func_exit;
        }
    }

    return 0;

func_exit:

    return 1;
}
#endif

static INT32 _LdrUsbFileRead(void)
{
    char szFileNameWithPath[96];
    HANDLE_T rImgFile;
    FM_FILE_INFO_T  rFileInfo;
    HANDLE_T    h_dir;

    FM_DIR_ENTRY_T at_dir_entry[1];
    UINT32  ui4_num_entries;
    BOOL fgExactTarget = FALSE;
    UINT32 u4FuzzyTargetCount = 0;
    CHAR szFuzzyFileName[64];
    CHAR* szPrefix = "";
    CHAR* szSuffix = "";

    if (x_fm_open_dir(FM_ROOT_HANDLE, USB_ROOT_PATH, &h_dir) != FMR_OK)
    {
        printf("Open USB root directory fail, ");
        return 1;
    }

    x_memset(szFileNameWithPath, 0, sizeof(szFileNameWithPath));
    x_memset(szFuzzyFileName, 0, sizeof(szFuzzyFileName));

    if (DRVCUST_InitGetUptr(eUsbUpgradeFileNamePrefix) != 0)
    {
        szPrefix = (CHAR *)DRVCUST_InitGetUptr(eUsbUpgradeFileNamePrefix);
    }

    if (DRVCUST_InitGetUptr(eUsbUpgradeFileNameSuffix) != 0)
    {
        szSuffix = (CHAR *)DRVCUST_InitGetUptr(eUsbUpgradeFileNameSuffix);
    }

    // list all files
    while (x_fm_read_dir_entries(h_dir, at_dir_entry, 1, &ui4_num_entries) == FMR_OK)
    {
        UINT32 len = x_strlen(at_dir_entry[0].s_name);
        if (x_strcmp(at_dir_entry[0].s_name, _szFileName) == 0)
        {
            fgExactTarget = TRUE;
            break;
        }

        if (len < (x_strlen(szPrefix) + x_strlen(szSuffix)))
        {
            continue;
        }

        len -= x_strlen(szSuffix);

        // if filename starts with "upgrade" and ends with ".pkg"
        if ((x_strncmp(at_dir_entry[0].s_name, szPrefix, x_strlen(szPrefix)) == 0) &&
            (x_strcmp(&at_dir_entry[0].s_name[len], szSuffix) == 0))
        {
            if (u4FuzzyTargetCount == 0)
            {

                x_strncpy(szFuzzyFileName, at_dir_entry[0].s_name, sizeof(szFuzzyFileName));
                szFuzzyFileName[sizeof(szFuzzyFileName)-1] = '\0';
            }

            u4FuzzyTargetCount++;
        }
    }

    if (!fgExactTarget)
    {
        if (u4FuzzyTargetCount == 0)
        {
            x_fm_close(h_dir);
            printf("Error: No %sxxx%s was found\n", szPrefix, szSuffix);
            snprintf(_szFileName, sizeof(_szFileName),
                    "%s%s", szPrefix, szSuffix);
            return 1;
        }
        else if (u4FuzzyTargetCount > 1)
        {
            x_fm_close(h_dir);
            printf("Error: Multiple %sxxx%s were found\n", szPrefix, szSuffix);
            return 1;
        }
        else
        {

            if(x_strlen(szFuzzyFileName) < 64)
            x_strncpy(_szFileName, szFuzzyFileName, sizeof(_szFileName)-1);
            _szFileName[sizeof(_szFileName)-1] = '\0';
            printf("upgrade file %s was found\n", _szFileName);
        }
    }
    // end

    x_strlcpy(szFileNameWithPath, USB_ROOT_PATH, sizeof(szFileNameWithPath));
    x_strcat(szFileNameWithPath, "/");
    if(x_strlen(_szFileName) < 64)
    x_strcat(szFileNameWithPath, _szFileName);

    // Open upgrade image file
    if (x_fm_open(FM_ROOT_HANDLE, szFileNameWithPath, FM_READ_ONLY, 0777, FALSE, &rImgFile) != FMR_OK)
    {
        printf("\nError: Open file %s fail, ", _szFileName);
        return 1;
    }

    // Get file info
    if(x_fm_get_info_by_handle(rImgFile, &rFileInfo) != FMR_OK)
    {
        printf("\nError: Get file %s info fail, ", _szFileName);
        return 1;
    }
    _u8FileSize = (UINT64)rFileInfo.ui8_size;

    // Print file info
    printf("Upgrade File Name: %s\n", _szFileName);
    printf("Upgrade File Size: 0x%08x%08x Bytes\n", (unsigned int)(_u8FileSize>>32), (unsigned int)(_u8FileSize));

    if (_u8FileSize > MAX_UPGRADE_IMAGE_FILE_SIZE)
    {
        static UINT64 _u8MaxUpgradeFileSize = (UINT64)MAX_UPGRADE_IMAGE_FILE_SIZE;
        printf("\nError: File %s is over the maximum allowed size: 0x%08x%08x, ", _szFileName,
            (unsigned int)(_u8MaxUpgradeFileSize>>32), (unsigned int)(_u8MaxUpgradeFileSize));
        return 1;
    }

    x_fm_close(rImgFile);
    x_fm_close(h_dir);

    return 0;
}

#if defined(CC_SDMMC_SUPPORT) || defined(CC_EMMC_UPGRADE_SUPPORT)
static INT32 _LdrSDFileRead(void)
{
    char szFileNameWithPath[96];
    HANDLE_T rImgFile;
    FM_FILE_INFO_T  rFileInfo;
    HANDLE_T    h_dir;

    FM_DIR_ENTRY_T at_dir_entry[1];
    UINT32  ui4_num_entries;
    BOOL fgExactTarget = FALSE;
    UINT32 u4FuzzyTargetCount = 0;
    CHAR szFuzzyFileName[64];
    CHAR* szPrefix = "";
    CHAR* szSuffix = "";

    if (x_fm_open_dir(FM_ROOT_HANDLE, MSDC_ROOT_PATH, &h_dir) != FMR_OK)
    {
        printf("Open MSDC root directory fail, ");
        return 1;
    }

    x_memset(szFileNameWithPath, 0, sizeof(szFileNameWithPath));
    x_memset(szFuzzyFileName, 0, sizeof(szFuzzyFileName));

    if (DRVCUST_InitGetUptr(eUsbUpgradeFileNamePrefix) != 0)
    {
        szPrefix = (CHAR *)DRVCUST_InitGetUptr(eUsbUpgradeFileNamePrefix);
    }

    if (DRVCUST_InitGetUptr(eUsbUpgradeFileNameSuffix) != 0)
    {
        szSuffix = (CHAR *)DRVCUST_InitGetUptr(eUsbUpgradeFileNameSuffix);
    }

    // list all files
    while (x_fm_read_dir_entries(h_dir, at_dir_entry, 1, &ui4_num_entries) == FMR_OK)
    {
        UINT32 len = x_strlen(at_dir_entry[0].s_name);
        if (x_strcmp(at_dir_entry[0].s_name, _szFileName) == 0)
        {
            fgExactTarget = TRUE;
            break;
        }

        if (len < (x_strlen(szPrefix) + x_strlen(szSuffix)))
        {
            continue;
        }

        len -= x_strlen(szSuffix);

        // if filename starts with "upgrade" and ends with ".pkg"
        if ((x_strncmp(at_dir_entry[0].s_name, szPrefix, x_strlen(szPrefix)) == 0) &&
            (x_strcmp(&at_dir_entry[0].s_name[len], szSuffix) == 0))
        {
            if (u4FuzzyTargetCount == 0)
            {
                x_strncpy(szFuzzyFileName, at_dir_entry[0].s_name, sizeof(szFuzzyFileName));
                szFuzzyFileName[sizeof(szFuzzyFileName)-1] = '\0';
            }

            u4FuzzyTargetCount++;
        }
    }

    if (!fgExactTarget)
    {
        if (u4FuzzyTargetCount == 0)
        {
            x_fm_close(h_dir);
            printf("Error: No %sxxx%s was found\n", szPrefix, szSuffix);
            return 1;
        }
        else if (u4FuzzyTargetCount > 1)
        {
            x_fm_close(h_dir);
            printf("Error: Multiple %sxxx%s were found\n", szPrefix, szSuffix);
            return 1;
        }
        else
        {
            if(x_strlen(szFuzzyFileName) < 64)
            x_strncpy(_szFileName, szFuzzyFileName, x_strlen(szFuzzyFileName));
            _szFileName[sizeof(_szFileName)-1] = '\0';
            printf("upgrade file %s was found\n", _szFileName);
        }
    }
    // end

    x_strlcpy(szFileNameWithPath, MSDC_ROOT_PATH, sizeof(szFileNameWithPath));
    x_strcat(szFileNameWithPath, "/");
    x_strcat(szFileNameWithPath, _szFileName);

    // Open upgrade image file
    if (x_fm_open(FM_ROOT_HANDLE, szFileNameWithPath, FM_READ_ONLY, 0777, FALSE, &rImgFile) != FMR_OK)
    {
        printf("\nError: Open file %s fail, ", _szFileName);
        return 1;
    }

    // Get file info
    if(x_fm_get_info_by_handle(rImgFile, &rFileInfo) != FMR_OK)
    {
        printf("\nError: Get file %s info fail, ", _szFileName);
        return 1;
    }
    _u8FileSize = (UINT64)rFileInfo.ui8_size;

    // Print file info
    printf("Upgrade File Name: %s\n", _szFileName);
    printf("Upgrade File Size: 0x%08x%08x Bytes\n", (unsigned int)(_u8FileSize>>32), (unsigned int)(_u8FileSize));

    if (_u8FileSize > MAX_UPGRADE_IMAGE_FILE_SIZE)
    {
        printf("\nError: File %s is over the maximum allowed size: 0x%08x%08x, ", _szFileName,
            (unsigned int)(MAX_UPGRADE_IMAGE_FILE_SIZE>>32), (unsigned int)(MAX_UPGRADE_IMAGE_FILE_SIZE));
        return 1;
    }

    x_fm_close(rImgFile);
    x_fm_close(h_dir);

    return 0;
}
#endif

#if defined(CC_SDMMC_SUPPORT) || defined(CC_EMMC_UPGRADE_SUPPORT)
static void UllToStr(UINT32 ui4Int, UCHAR* ucStr)
{
    UINT32 i = 0;
    UINT32 ui4Tmp = 10;

    while(ui4Int / ui4Tmp > 0)
    {
        ui4Tmp *= 10;
    }
    while(ui4Tmp > 1)
    {
        ui4Tmp /= 10;
        ucStr[i] = ui4Int / ui4Tmp + '0';
        ui4Int %= ui4Tmp;
        i++;
    }
    ucStr[i] = '\0';
}

static INT32 _LdrEmmcRawRead()
{
    HANDLE_T        rImgFile;
    FM_FILE_INFO_T  rFileInfo;
    HANDLE_T        h_dir = NULL;
    VOID           *pv_mem_addr;
    SIZE_T          z_mem_size;
    UINT32          u4UpgradeId;
    char           *szOadPartitionName = "upgrade";
    static UCHAR   *pu1Buf;
    static UCHAR   *pu1Buf_Origin;
    UCHAR           Str[16];
    UINT32          u4Read = 0;
    int             i4_ret;

    if (Loader_GetPartIDByName(szOadPartitionName, &u4UpgradeId))
    {
        printf("Cannot find the <%s> parititon !\n", szOadPartitionName);
        return 1;
    }

    FM_MSDC_Set_Part_ID(u4UpgradeId);
    x_dlm_set_upgrade_partition_id(u4UpgradeId);

    x_strlcpy((char *)_szPartitionName, "/dev/mmcblk0p", sizeof(_szPartitionName));
    u4UpgradeId += 1;
    UllToStr(u4UpgradeId, Str);
    x_strcat((char *)_szPartitionName, (char *)Str);

    printf("%s, _szPartitionName is: %s\n", __FUNCTION__, _szPartitionName);

    #undef MAX_NUM_HANDLES
    #undef HANDLE_MEM_SIZE
    #define MAX_NUM_HANDLES     1024
    #define HANDLE_MEM_SIZE     64*1024

    /*1. init handle lib*/
    pv_mem_addr = x_mem_calloc(1, HANDLE_MEM_SIZE);
    z_mem_size = HANDLE_MEM_SIZE;

    i4_ret = handle_init(MAX_NUM_HANDLES, &pv_mem_addr, &z_mem_size);

    if (i4_ret != FMR_OK)
    {
        printf("init handle library error, return value: %d.\n", i4_ret);
        return 1;
    }

    /*  2. dev point creation */
    i4_ret = x_fm_create_dir(FM_ROOT_HANDLE, "/dev", 0666);

    if (i4_ret == FMR_OK)
    {
        printf("/dev is created.\n");
    }
    else if (i4_ret != FMR_OK)
    {
        if (i4_ret == FMR_EXIST)
        {
            printf("/dev is already existed. That is OK.\n");
        }
        else
        {
            printf("make /dev fail, ret = %d.\n", i4_ret);
            return i4_ret;
        }
    }

    /*3. create device node entry for open access*/
    i4_ret = x_fm_make_entry(   FM_ROOT_HANDLE,
                                _szPartitionName,
                                FM_MODE_TYPE_BLK | FM_MODE_DEV_TRUE | 0660,
                                FM_DRVT_MEM_CARD,
                                0);
    if (i4_ret == FMR_OK)
    {
        printf("%s is created.\n", _szPartitionName);
    }
    else if (i4_ret != FMR_OK)
    {
        if (i4_ret == FMR_EXIST)
        {
            printf("%s is already existed. That is OK.\n", _szPartitionName);
        }
        else
        {
            printf("make %s fail, ret = %d.\n", _szPartitionName, i4_ret);
            return i4_ret;
        }
    }

    // Open upgrade image file
    i4_ret = x_fm_open(FM_ROOT_HANDLE, _szPartitionName, FM_READ_ONLY, 0777, FALSE, &rImgFile);
    if ( i4_ret != FMR_OK)
    {
        printf("Error: Open file %s fail, i4_ret = %d.\n", _szPartitionName, i4_ret);
        return 1;
    }

    // Get file info
    i4_ret = x_fm_get_info_by_handle(rImgFile, &rFileInfo);
    if(i4_ret != FMR_OK)
    {
        printf("Error: Get file %s info fail, i4_ret = %d.\n", _szPartitionName, i4_ret);
        return 1;
    }

    pu1Buf = x_mem_alloc(512+0x40);
    pu1Buf_Origin = pu1Buf;

    if(pu1Buf == NULL)
    {
        printf("Error: Buffer allocated fail.\n");
        return 1;
    }

    // 64 Byte alignment.
    if((UINT32)pu1Buf % 0x40)
    {
        pu1Buf += 0x40 - ((UINT32)pu1Buf % 0x40);
    }

    // Read file into buffer
    i4_ret = x_fm_read(rImgFile, pu1Buf, 512, &u4Read);
    if (i4_ret != FMR_OK)
    {
        printf("Error: Read file %s fail, i4_ret = %d.\n", _szPartitionName, i4_ret);
        x_fm_close(rImgFile);
        x_fm_close(h_dir);
        x_mem_free(pu1Buf_Origin);
        pu1Buf_Origin = NULL;
        pu1Buf = NULL;
        return 1;
    }
    x_fm_close(rImgFile);
    x_fm_close(h_dir);
    if( pu1Buf[0]==0x75 &&
        pu1Buf[1]==0x70 &&
        pu1Buf[2]==0x67 &&
        pu1Buf[3]==0x72 &&
        pu1Buf[4]==0x61 &&
        pu1Buf[5]==0x64 &&
        pu1Buf[6]==0x65)
    {
        printf("\n##### %s, Find a valid OAD pkg #####\n\n", __FUNCTION__);
        _u4UpgradeByEmmcRaw = 1;
    }
    else
    {
        printf("pu1Buf[0] = 0x%02x.\n", pu1Buf[0]);
        printf("pu1Buf[1] = 0x%02x.\n", pu1Buf[1]);
        printf("pu1Buf[2] = 0x%02x.\n", pu1Buf[2]);
        printf("pu1Buf[3] = 0x%02x.\n", pu1Buf[3]);
        printf("pu1Buf[4] = 0x%02x.\n", pu1Buf[4]);
        printf("pu1Buf[5] = 0x%02x.\n", pu1Buf[5]);
        printf("pu1Buf[6] = 0x%02x.\n", pu1Buf[6]);
        printf("\n##### %s, Not a valid OAD pkg #####\n\n", __FUNCTION__);
        return 1;
    }

    return 0;
}
#endif

static INT32 _LdrFlashDynamicDataWrite(DLM_ACCESS_T e_flag, UCHAR *pauc_buffer, INT32 *ui4_len)
{
    VOID *pvMemPtr;
    UINT32 u4Size = 0;
    UINT64 u4Offset;
    UINT64 u4PartitionSize = 0;

    if (e_flag != DLM_WRITE)
    {
        printf("e_flag type error (DLM_WRITE only).\n");
        return DLM_OTHERS;
    }

    LDR_UpdateLEDIndicator(0);

    u4Size = *ui4_len;
    pvMemPtr = (VOID *)pauc_buffer;

    if (((UINT32)_u8ImageStartAddr & (_u4BufSize - 1)))
    {
        //printf("image write address is not %d Byte alignment.\n", _u4BufSize);
        //return -1;
    }

    u4Offset = _u8ImageStartAddr - Loader_GetPartOffsetByPartID(_u1CurrentPartitionId);
    u4PartitionSize = Loader_GetPartSizeByPartID(_u1CurrentPartitionId);

    if ((u4Offset >= u4PartitionSize) || ((u4Offset + u4Size) > u4PartitionSize))
    {
        printf("Flash write fail: write size overflow patition size Offset: 0x%08x%08x, Size: 0x%08x.\n",
               (unsigned int)(_u8ImageStartAddr >> 32), (unsigned int)_u8ImageStartAddr, (unsigned int)u4Size);
        while (1);
    }

    int u4tmp;
    static int last_skip_zero = 0;
#if EMMC_WRITE_SKIP_ZERO
    if (LDR_isBufferZero(pvMemPtr, u4Size)) {
        if (!last_skip_zero) {
            if (_flash_verbose_log)
                printf("skip zero buffer...\n");
        }
        last_skip_zero = 1;
    } else
#endif
    {
        last_skip_zero = 0;
        if ((u4tmp=Loader_WriteMsdc(_u1CurrentPartitionId, u4Offset, pvMemPtr, u4Size)) != u4Size)
        {
            printf("Flash write fail: Offset: 0x%08x%08x, Size: 0x%08x.\n",
                   (unsigned int)(_u8ImageStartAddr >> 32), (unsigned int)_u8ImageStartAddr, (unsigned int)u4Size);
            ASSERT(0);
        }
        if (_flash_verbose_log) {
            printf("Flash write complete: Offset: 0x%08x%08x, Size: 0x%08x.\n",
                    (unsigned int)(_u8ImageStartAddr >> 32), (unsigned int)_u8ImageStartAddr, (unsigned int)u4Size);
        }
    }

    _u8ImageStartAddr += u4Size;

    return DLM_OK;
}

static INT32 _LdrPreLoaderFlashDynamicDataWrite(DLM_ACCESS_T e_flag, UCHAR *pauc_buffer, INT32 *ui4_len)
{
    UINT32 u4Size;
    UINT64 u8Offset = 0;
    VOID *pvMemPtr;

    if (e_flag != DLM_WRITE)
    {
        printf("e_flag type error (DLM_WRITE only).\n");
        return DLM_OTHERS;
    }

    pvMemPtr = (VOID *)pauc_buffer;
    u4Size = PRELOADER_MAX_SIZE;
    u8Offset = 0;
    if (MsdcWriteCard((UINT32 *)pvMemPtr, u8Offset, u4Size) != 0)
    {
        printf("Flash write fail: Offset: 0x%08x%08x, Size: 0x%08x.\n",
               (unsigned int)(u8Offset >> 32), (unsigned int)u8Offset, (unsigned int)u4Size);
        ASSERT(0);
    }

    printf("Flash write complete: Offset: 0x%08x%08x, Size: 0x%08x.\n",
           (unsigned int)(u8Offset >> 32), (unsigned int)u8Offset, (unsigned int)u4Size);

    return DLM_OK;
}

static INT32 _LdrFlashWrite(DLM_ACCESS_T e_flag, UCHAR *pauc_buffer, INT32* ui4_len)
{
    return _LdrFlashDynamicDataWrite(e_flag, pauc_buffer, ui4_len);
}

static INT32 _LdrPreLoaderFlashWrite(DLM_ACCESS_T e_flag, UCHAR *pauc_buffer, INT32* ui4_len)
{
    return _LdrPreLoaderFlashDynamicDataWrite(e_flag, pauc_buffer, ui4_len);
}

static INT32 _LdrAllUpgrade(DLM_ACCESS_T e_flag, UCHAR *pauc_buffer, INT32* ui4_len)
{
    static UINT32 u4Flag = 0;

    if (!u4Flag)
    {
        _u8ImageStartAddr = 0;
        u4Flag = 1;
    }

    return _LdrFlashWrite(e_flag, pauc_buffer, ui4_len);
}

static INT32 _LdrLoaderUpgrade(UCHAR *tag_name, DLM_ACCESS_T e_flag, UCHAR *pauc_buffer, INT32* ui4_len)
{
#if BOOTLOADER_UPGRADE_TAGS
    const CHAR load[] = "mbt";
    const CHAR rom[] = "rom";
    size_t sectors = (*ui4_len+eMMC_SECTOR_BYTECNT-1)/eMMC_SECTOR_BYTECNT;
    UCHAR *buf = x_mem_calloc(sectors, eMMC_SECTOR_BYTECNT);

    if (!x_memcmp(tag_name, rom, 4)) {
        if (eMMC_ReadBootPart(buf, *ui4_len, 0, 1) != 0){
            printf("read eMMC Boot Part fail.\n");
        }
        if (x_memcmp(buf, pauc_buffer, *ui4_len) != 0) {
            uint32_t crc1=0, crc2=0;
            crc32(buf, *ui4_len, &crc1);
            crc32(pauc_buffer, *ui4_len, &crc2);
            printf("boot area mismatch[%d]: crc(emmc_sboot) = 0x%08x, crc(pkg_sboot) = 0x%08x\n",
                *ui4_len, crc1, crc2);
            if (eMMC_WriteBootPart(pauc_buffer, *ui4_len, 0, 1) == 0)
                printf("!!! eMMC boot area was upgraded.\n");
            else
                printf("!!! upgrade eMMC boot area fail.\n");
            is_loader_written |= 0x1;
        }
    } else if (!x_memcmp(tag_name, load, 4)) {
        static U32 _load_written = 0;
        U32 offset = Loader_GetPartOffsetByPartID(0) + _load_written;
        MSDCPART_Read(offset, (U32)buf, *ui4_len);
        if (x_memcmp(buf, pauc_buffer, *ui4_len) != 0) {
            uint32_t crc1=0, crc2=0;
            crc32(buf, *ui4_len, &crc1);
            crc32(pauc_buffer, *ui4_len, &crc2);
            printf("mboot mismatch[%d]: crc(emmc_mboot) = 0x%08x, crc(pkg_mboot) = 0x%08x\n",
                (int)*ui4_len, crc1, crc2);

            _u1CurrentPartitionId = 0;
            _u8ImageStartAddr = Loader_GetPartOffsetByPartID(0) + _load_written;
            _LdrFlashWrite(e_flag, pauc_buffer, ui4_len);
            printf("!!! MBOOT partition was upgraded\n");
            is_loader_written |= 0x2;
        }
        _load_written += *ui4_len;
    }
    x_mem_free(buf);
#else
    printf("FUNCTION NOT READY. SKIP UPGRADING '%c%c%c%c' SESSION\n",
        tag_name[0], tag_name[1], tag_name[2], tag_name[3]);
#endif
    return 0;
}

static INT32 _LdrGPTUpgrade(DLM_ACCESS_T e_flag, UCHAR *pauc_buffer, INT32* ui4_len)
{
    if (!pauc_buffer)
    {
        printf("Memory buffer is NULL !\n");
        return DLM_OTHERS;
    }

    if (*ui4_len > 63*512) {
        printf("Wrong sector size %d\n", (int)(*ui4_len));
        return DLM_OTHERS;
    }

    printf("Update partition table\n");
    MSDCPART_Write(512, (U32)pauc_buffer, *ui4_len);

    return DLM_OK;
}

static INT32 _LdrCfigUpgrade(DLM_ACCESS_T e_flag, UCHAR *pauc_buffer, INT32* ui4_len)
{
    CHAR *szBuf, szTmp[32];
    INT32 i4Size = *ui4_len;
    UINT32 u4BufIdx = 0, u4TmpIdx = 0;

    if (!pauc_buffer)
    {
        printf("Memory buffer is NULL !\n");
        return DLM_OTHERS;
    }

    szBuf = (CHAR *)pauc_buffer;
    while(0 != (x_strncmp(&szBuf[u4BufIdx], "START", 5)))
    {
        if (u4BufIdx >= i4Size-5)
        {
            printf("START not found at cfig.\n");
            return DLM_OTHERS;
        }

        u4BufIdx++;
    }

    u4BufIdx+= 6;

    for ( ; u4BufIdx < i4Size; _u4NoOfTags++)
    {
        if (_u4NoOfTags >= MAX_UPG_CFG_NUM)
        {
            printf("warning! cfg partition number is over limitation(=%d)!\n", MAX_UPG_CFG_NUM);
            break;
        }

        for (u4TmpIdx = 0; szBuf[u4BufIdx] != '\n'; u4TmpIdx++, u4BufIdx++)
        {
            szTmp[u4TmpIdx] = szBuf[u4BufIdx];
        }

        u4BufIdx++;
        szTmp[u4TmpIdx] = '\0';

        x_strncpy(_arUpgCfg[_u4NoOfTags].szTagName, szTmp, 4);
        _arUpgCfg[_u4NoOfTags].szTagName[4] = '\0';

        for (u4TmpIdx = 0; szBuf[u4BufIdx] != '\n'; u4TmpIdx++, u4BufIdx++)
        {
            szTmp[u4TmpIdx] = szBuf[u4BufIdx];
        }

        u4BufIdx++;
        szTmp[u4TmpIdx] = '\0';
        if (x_strcmp(szTmp, "nand") == 0)
        {
            _arUpgCfg[_u4NoOfTags].eFlashType = NAND;
        }
        else if (x_strcmp(szTmp, "nor") == 0)
        {
            _arUpgCfg[_u4NoOfTags].eFlashType = NOR;
        }
        else
        {
            printf("FlashType not support.\n");
        }

        for (u4TmpIdx = 0; szBuf[u4BufIdx] != '\n'; u4TmpIdx++, u4BufIdx++)
        {
            szTmp[u4TmpIdx] = szBuf[u4BufIdx];
        }

        u4BufIdx++;
        szTmp[u4TmpIdx] = '\0';
        _arUpgCfg[_u4NoOfTags].u1PartitionID = (UINT8)StrToInt(szTmp);

        if (x_strncmp(&szBuf[u4BufIdx], "END", 3) == 0)
        {
            _u4NoOfTags++;
            break;
        }
    }

    return DLM_OK;
}

static INT32 _LdrDynamicUpgrade(UCHAR* s_tag_name, DLM_ACCESS_T e_flag, UCHAR *pauc_buffer, INT32 *pi4_len)
{
    UINT32 u4Idx = 0;
    INT32 i4_ret = DLM_OTHERS;

    for (u4Idx = 0; u4Idx < _u4NoOfTags; u4Idx++)
    {
        if (x_strncmp(_arUpgCfg[u4Idx].szTagName, (const char *)s_tag_name, 4) == 0)
        {
            /* Tag matched, use _arUpgCfg[u4Idx].szTagName.eFlashType and _arUpgCfg[u4Idx].u1PartitionID */
            /* To do something here. */

            if (_arUpgCfg[u4Idx].eFlashType == NAND)
            {
                if (_u1CurrentPartitionId != _arUpgCfg[u4Idx].u1PartitionID)
                {
                    _u1CurrentPartitionId = _arUpgCfg[u4Idx].u1PartitionID;
                    _u8ImageStartAddr = Loader_GetPartOffsetByPartID(_u1CurrentPartitionId);

                    UINT64 u8size = Loader_GetPartSizeByPartID(_u1CurrentPartitionId);
                    /* At first, erase the whole partition */
                    Loader_EraseMsdc(_u1CurrentPartitionId, 0, u8size);
                    printf("Erase partId: %d, offset 0x%08x%08x, size 0x%08x%08x\n",
                            (int)_u1CurrentPartitionId,
                            (unsigned int)(_u8ImageStartAddr>>32), (unsigned int)(_u8ImageStartAddr & 0xffffffff),
                            (unsigned int)(u8size>>32), (unsigned int)(u8size & 0xffffffff));
                }
                if(_LdrFlashDynamicDataWrite(e_flag, pauc_buffer, pi4_len) != DLM_OK )
                {                 
                    printf("_LdrFlashDynamicDataWrite error, stop update.\n");
                    return DLM_WRITE_DATA_FAILED;
                }
            }
            i4_ret = DLM_OK;
        }
    }

    if (i4_ret == DLM_OK)
    {
        return DLM_OK;
    }
    else
    {
        printf("No matched tag found !\n");
        return DLM_OTHERS;
    }
}

INT32 _PkgVerChk(UINT32 new_version, char update_uenv)
{
    struct ctimeval {
        int ct_sec;
        int ct_min;
        int ct_hour;
        int ct_day;
        int ct_mon;
        int ct_year;
    } ctm;

    UINT32 local_version;
    static UINT32 version_buff = 0;
    char *current_version;
    char *force_upgrade;

    char *dw_version = malloc(128);
    if(dw_version == NULL) {
        printf("%s:%d:malloc fail.",__func__,__LINE__);
        return DLM_VERSION_NOT_MATCH;
    }

    if(update_uenv) new_version = version_buff;
    else version_buff = new_version;

/*    if (uenv_get("force_upgrade",&force_upgrade) == ERR_UENV_OK) {
        if (x_strcmp(force_upgrade, "on") == 0 && update_uenv == 0) {
            printf("force upgrade.");
            return DLM_OK;
        }
    }
*/
    memset(dw_version, 0, 128);
    times_cycle(new_version,&ctm);

    snprintf(dw_version,128,"%04d-%02d-%02d %02d:%02d:%02d",
        ctm.ct_year, ctm.ct_mon, ctm.ct_day,
        ctm.ct_hour, ctm.ct_min, ctm.ct_sec );

    printf("Download firmware version - %s\n", dw_version);
    if (uenv_get("pkg_version",&current_version) == ERR_UENV_OK) {

        printf("Current firmware version - %s\n", current_version);

        if(x_strncmp(dw_version,current_version,x_strlen(dw_version)) > 0) {
            printf("Current version less than the Download version.\n");
            if (update_uenv) uenv_update_value("pkg_version",dw_version);
            free(dw_version);
            return DLM_OK;
        }
    }
    else {
        if (update_uenv) {
            uenv_update_value("pkg_version",dw_version);
            printf("new version number written:%s\n",dw_version);
        }
        else
            printf("Current firmware version not found.\n");
        free(dw_version);
        return DLM_OK;
    }
    printf("Current version is larger than the Download version.\n");

    free(dw_version);
    return DLM_VERSION_NOT_MATCH;
}

static INT32 _LdrDlmVerChkFn(char *ps_version)
{
    printf("Download firmware version - %s\n", ps_version);

    return DLM_OK;  // zero to allow upgrade
}

static VOID _LdrDlmInstallCallBack(UINT32 u4Upgrade)
{
    UCHAR   all[]   = "all";
	UCHAR   load[]  = "mbt";
	UCHAR   rom[]   = "rom";

    // Set version compare callback function.
    x_dlm_reg_version_compare_callback((dlm_ver_chk_fn)_LdrDlmVerChkFn);

    // Check upgrade bit.
    if (u4Upgrade & PC_UPGRADE_CTRL_NOR_1)
    {
        INT32 i4MsdcEraseSize;

        i4MsdcEraseSize = Loader_GetMsdcEraseSize();
        if(i4MsdcEraseSize <= 0)
        {
            _u4BufSize = 128*1024;
        }
        else
        {
            _u4BufSize = (UINT32)i4MsdcEraseSize;
        }

        printf("Msdc Erase Unit: 0x%x.\n", (unsigned int)_u4BufSize);
        if (_u4BufSize > 0x80000) {
            _u4BufSize = 0x80000;
            printf("Upgrade Write Unit: 0x%x.\n", (unsigned int)_u4BufSize);
        }

        x_dlm_reg_append_callback(all,  _u4BufSize, _LdrAllUpgrade);
        x_dlm_reg_append_callback2(load, _u4BufSize, _LdrLoaderUpgrade);
        x_dlm_reg_append_callback2(rom, _u4BufSize, _LdrLoaderUpgrade);
    }
}

#define is_digit(c) ((c) >= '0' && (c) <= '9')
static int skip_atoi(const char *s)
{
    int i=0;

    while (is_digit(*s))
        i = i*10 + (*s++) - '0';
    return i;
}

static float get_led_freq()
{
    float led_freq = 0;
    char *env;
    char *integer,*fractional;
    int i;

    if (!uenv_get("upgrade_led_freq",&env) && env) {
        integer = env;
        fractional = x_strchr(env,'.');
        led_freq = skip_atoi(integer);
        if (fractional != NULL) {
            int len = strlen(fractional) - 1;
            float number = skip_atoi(fractional + 1);
            for (i = 0; i < len; i++)
                number /= 10;
            led_freq += number;
        }
    }
    else
        led_freq = 1;

    if (led_freq <= 0) {
        printf("failed to get led frequency. upgrade_led_freq=%s\n", env);
        led_freq = 1;
    }
    return led_freq;
}
#define LOADER_PM_PWM_CLOCK (float)12000000
#define LOADER_PM_PWM_DIVISION 0xff
static void set_pm_pwm(BOOLEAN b_en)
{
    float led_freq = 0;
    float pwm_period,pwm_count;
    float time_period;

    if (b_en == TRUE) {
        led_freq = get_led_freq();
        pwm_count = LOADER_PM_PWM_CLOCK / led_freq;
        pwm_period = pwm_count / 0xff;      //div set max
        if (pwm_period > 0xffff || pwm_period < 1)
            pwm_period = 0xffff;
        time_period = (LOADER_PM_PWM_CLOCK / LOADER_PM_PWM_DIVISION) / pwm_period;
        time_period = 1000 / time_period;
        printf("upgrade led(pm pwm) period = %dms\n", (unsigned int)(time_period));
        MDrv_PWM_Init(E_PWM_DBGLV_NONE);
        MDrv_PM_PWM_Enable_Ex(0, TRUE);
        MDrv_PM_PWM_DutyCycle_Ex(0, (unsigned int)(pwm_period / 2));
        MDrv_PM_PWM_Period_Ex(0, (unsigned int)pwm_period);
        MDrv_PM_PWM_Div_Ex(0, LOADER_PM_PWM_DIVISION);
    }
    else {
        MDrv_PM_PWM_Enable_Ex(0, FALSE);
        MDrv_PM_PWM_DutyCycle_Ex(0, 0);
        MDrv_PM_PWM_Period_Ex(0, 0);
        MDrv_PM_PWM_Div_Ex(0, 0);
    }
}

static void set_upgrade_led(BOOLEAN b_en)
{
    float freq;
    char *led_str;

    if (b_en == ENABLE) {
        if (uenv_get("upgrade_led", &led_str) || !led_str) {
            upgrade_led_number = -1;
            return -1;
        }
        upgrade_led_number = skip_atoi(led_str + 4);
        if (upgrade_led_number <= 0 || upgrade_led_number > 200) {
            upgrade_led_number = -1;
            return -1;
        }
        freq = get_led_freq();
        upgrade_led_period = 1000 / freq;
        printf("upgrade led(gpio) period = %dms\n", (unsigned int)(upgrade_led_period));
    }

    if (upgrade_led_number > 0)
        mdrv_gpio_set_high(upgrade_led_number);
}

INT32 Upgrade_led_init(BOOLEAN b_en)
{
    char * led_str = NULL;
    int ret;

    ret = uenv_get("upgrade_led", &led_str);
    if (ret != 0 || led_str == NULL) {
        upgrade_led_number = -1;
        return -1;
    }

    if (!strcmp(led_str, "pm_pwm")) {
        set_pm_pwm(b_en);
    }
    else if (!strncmp(led_str, "GPIO", 4) || !strncmp(led_str, "gpio", 4)) {
        set_upgrade_led(b_en);
    }

    return 0;
}

INT32 LDR_UpdateLEDIndicator(INT32 i4Val)
{
    static INT32 led_staus = 0;
    static UINT32 HW_CounterBuff = 0;
    UINT32 HW_Counter;

    if (upgrade_led_number <= 0)
        return -1;

    if (i4Val <= 0) {
        if (upgrade_led_period > 0)
            i4Val = upgrade_led_period / 2;
        else
            i4Val = LED_LOOP_COUNT;
    }

    HW_Counter = MsOS_GetSystemTime();
    if(HW_Counter - HW_CounterBuff < i4Val)
        return 0;

    HW_CounterBuff = HW_Counter;

    if (led_staus) {
        mdrv_gpio_set_high(upgrade_led_number);
        led_staus = 0;
    }
    else {
        mdrv_gpio_set_low(upgrade_led_number);
        led_staus = 1;
    }

//  printf("%s%d: HW_Counter = %d\n", __func__, __LINE__, HW_Counter);
    return 0;
}

static INT32 LDR_UpdateProgressPercentage(INT32 i4Val)
{
    static INT32 u4Percent = -1;

    if(u4Percent != i4Val)
    {
        u4Percent = i4Val;
		show_Upgrading(u4Percent, 100);
        printf("Package upgrade: %d%% completed.\n", (int)u4Percent);
    }

    return u4Percent;
}

static void _LdrLoaderUpgradeReboot(void)
{
/*
    #define REG_RW_WATCHDOG_TMR 0x0110 // Watchdog Timer Register
    #define REG_RW_WATCHDOG_EN 0x0100  // Watchdog Timer Control Register
    #define PDWNC_WRITE32(offset, value) IO_WRITE32(PDWNC_BASE, (offset), value)
    #define PDWNC_READ32(offset) IO_READ32(PDWNC_BASE, (offset))

    if ((BIM_READ32(REG_RW_GPRDW6) == DUALLOADER_B) || PDWNC_READ32(REG_RW_WATCHDOG_EN) == 0)
    {
        BIM_WRITE32(REG_RW_GPRDW6, 0);
        PDWNC_WRITE32(REG_RW_WATCHDOG_TMR, 0xffff0000);
        PDWNC_WRITE32(REG_RW_WATCHDOG_EN, 0xff0000);
        while(1); //wait for system reboot.
    }
*/
    CHIP_Reboot();
}

EXTERN void Loader_PartInit(int force);

LDR_ENV_T g_LdrEnv;

int upgrade_mpool_partition(char *filenamepath)
{
    UCHAR mpol[] = "mpol";
    struct uenv_preserved_t uenv_ctx;
    struct uenv_preserved_t uenv_ctx2;
    char *env_val = NULL;

    if (!uenv_get("preserved_uenv",&env_val) && env_val)
        uenv_preserved_init(&uenv_ctx2, env_val);
    uenv_preserved_init(&uenv_ctx, UBOOTENV_PRESERVED_STRING);

    if (x_dlm_download_by_tag(filenamepath, mpol, NULL) != DLM_OK)
    {
        return -1;
    }

    x_dlm_unreg_append_callback(mpol);

    if (env_val) {
        uenv_preserved_append(&uenv_ctx2);
        uenv_preserved_deinit(&uenv_ctx2);
    }
    uenv_preserved_append(&uenv_ctx);
    uenv_preserved_deinit(&uenv_ctx);

    return 0;
}

static INT32 _LdrDlmHandler(UINT32 u4Upgrade)
{
    DEFAULT_CODE_FILE_HDR_T t_code_hdr;
    char szFileNameWithPath[96];
    UINT32 u4Idx = 0;
    INT32 i4Ret = 0;

#if 0
    LDR_ENV_T* prLdrEnv = (LDR_ENV_T*)CC_LDR_ENV_OFFSET;
#else
    static const unsigned char aes_key_set2[] = {
        0x55, 0x55, 0x55, 0x55, 0x55, 0x55, 0x55, 0x55, 0x55, 0x55, 0x55, 0x55,
        0x55, 0x55, 0x55, 0x55, 0xaa, 0xaa, 0xaa, 0xaa, 0xaa, 0xaa, 0xaa, 0xaa,
        0xaa, 0xaa, 0xaa, 0xaa, 0xaa, 0xaa, 0xaa, 0xaa
    };

    static const unsigned char public_key2[] = {
        0x73, 0x3e, 0x8d, 0x9b, 0x65, 0x39, 0xd7, 0xaa, 0x94, 0x45, 0x12, 0xb1,
        0xc6, 0x87, 0x2e, 0xd2, 0x64, 0xc2, 0x93, 0x76, 0x0b, 0x59, 0xda, 0xbf,
        0xbe, 0x16, 0xb4, 0x63, 0x0e, 0x09, 0x1a, 0x07, 0x23, 0xb0, 0x7e, 0x25,
        0x80, 0xac, 0xe6, 0xf6, 0xde, 0x01, 0x89, 0x8f, 0xd7, 0x72, 0xc5, 0x95,
        0xc4, 0xac, 0x20, 0xf8, 0x52, 0x91, 0xf5, 0x06, 0xad, 0x9b, 0xee, 0x46,
        0xf0, 0xa7, 0xf6, 0xde, 0xbe, 0xfd, 0x6e, 0x06, 0x12, 0x6e, 0x3e, 0x38,
        0x32, 0xa1, 0xb6, 0x87, 0x8b, 0x0d, 0x0f, 0x25, 0x71, 0x98, 0xe6, 0xb7,
        0x42, 0x84, 0x24, 0x9c, 0x09, 0x03, 0x59, 0x48, 0x7c, 0xe5, 0xe9, 0x7a,
        0x7c, 0x59, 0x6c, 0x4d, 0x3f, 0xfa, 0xd7, 0xaf, 0xec, 0x45, 0xa6, 0xf2,
        0xe3, 0x60, 0x3c, 0xd1, 0xda, 0x5c, 0x25, 0xf0, 0x78, 0x6a, 0xed, 0xac,
        0x23, 0xde, 0x5a, 0xa7, 0x7b, 0x1a, 0x2e, 0x88, 0xce, 0x97, 0xa0, 0xf6,
        0x95, 0xc3, 0x14, 0x65, 0xa9, 0xc0, 0x51, 0xe3, 0x89, 0xb1, 0x28, 0x02,
        0x26, 0xdd, 0x67, 0x77, 0x89, 0x54, 0xaf, 0xb8, 0x31, 0xd1, 0x4b, 0x5b,
        0x09, 0x7a, 0x55, 0x21, 0xfb, 0x34, 0x7d, 0x6e, 0x74, 0x1b, 0x52, 0xf5,
        0x5f, 0x5b, 0x77, 0x38, 0xdf, 0xd6, 0x20, 0xfd, 0x2b, 0x22, 0xb7, 0x53,
        0x26, 0x43, 0xa1, 0x89, 0xd9, 0x5a, 0xec, 0x81, 0x5b, 0x80, 0xc8, 0x2f,
        0xda, 0x43, 0xeb, 0xef, 0x56, 0x48, 0x03, 0x4a, 0x9d, 0x8e, 0x2d, 0x81,
        0x8b, 0xf4, 0xfe, 0xb1, 0xc3, 0x22, 0xbf, 0x23, 0x8e, 0xb1, 0x3f, 0xb5,
        0x7d, 0x6c, 0xd5, 0x58, 0xea, 0x08, 0x84, 0x43, 0x56, 0x23, 0xfd, 0x7c,
        0x85, 0x4d, 0x74, 0xed, 0x58, 0x81, 0x1a, 0x70, 0x34, 0xcc, 0x4d, 0xaf,
        0x66, 0xfd, 0x85, 0xe1, 0xbd, 0xab, 0x52, 0x8d, 0x5b, 0x95, 0xdf, 0x7f,
        0xb3, 0xf0, 0x0c, 0xa6
    };

    LDR_ENV_T *prLdrEnv = (LDR_ENV_T*)CC_LDR_ENV_OFFSET;
    x_memcpy(prLdrEnv->au4CustKey, public_key2, sizeof(prLdrEnv->au4CustKey));
    x_memcpy(prLdrEnv->aes_key2, aes_key_set2, 16);
    x_memcpy(prLdrEnv->aes_iv2, aes_key_set2+16, 16);

#endif

    x_memcpy(t_code_hdr.uac_id, (void *)(prLdrEnv->u.rHdr.szCustomer), 4);
    x_memcpy(t_code_hdr.s_model, (void *)(prLdrEnv->u.rHdr.szModel), 32);
#if (defined(DLM_USE_AES_MODE) || (!defined(CC_MTK_LOADER)))
    x_strncpy((char *)t_code_hdr.s_version, (void *)(prLdrEnv->u.rHdr.szVersion), 56);
    t_code_hdr.s_version[55] = '\0';
#else
    x_strncpy((char *)t_code_hdr.s_version, (void *)(prLdrEnv->u.rHdr.szVersion), 64);
    t_code_hdr.s_version[63] = '\0';
#endif
    if((_fgDeviceType == 0x01) || (_fgDeviceType == 0x00))
    {
        x_strlcpy(szFileNameWithPath, MSDC_ROOT_PATH, sizeof(szFileNameWithPath));
    }
    else
    {
        x_strlcpy(szFileNameWithPath, USB_ROOT_PATH, sizeof(szFileNameWithPath));
    }
    x_strcat(szFileNameWithPath, "/");
    x_strcat(szFileNameWithPath, _szFileName);

#if defined(CC_SDMMC_SUPPORT) || defined(CC_EMMC_UPGRADE_SUPPORT)
    if(_u4UpgradeByEmmcRaw == 1)
    {
        x_memset(szFileNameWithPath, 0, sizeof(szFileNameWithPath));
        x_strlcpy(szFileNameWithPath, _szPartitionName, sizeof(szFileNameWithPath));
    }
#endif

    /* register dlm callback API */
    _LdrDlmInstallCallBack(u4Upgrade);

    x_dlm_set_buffer(0x800000); // 8MB.
    x_dlm_boot_init((CHAR*)&t_code_hdr);

    x_dlm_set_customer_key(prLdrEnv->au4CustKey);
    x_dlm_set_customer_aes_key(prLdrEnv->aes_key2, 16, prLdrEnv->aes_iv2, 16);

    x_dlm_register_progress_notify(LDR_UpdateProgressPercentage);

    Upgrade_led_init(TRUE);
	upgrade_osd_init();
	show_StartUpgrading(0);

#if !SKIP_INTEGRITY_CHECK
    if ((x_dlm_integrity_check((CHAR*)szFileNameWithPath, NULL)) == DLM_OK)
#else
    if (1)
#endif
    {
        printf("Do loader usb upgrade...\n");

        UCHAR cfig[]= "cfig";

        x_dlm_reg_append_callback(cfig, 1024, _LdrCfigUpgrade);
        x_dlm_download_by_tag(szFileNameWithPath, cfig, NULL);
        x_dlm_unreg_append_callback(cfig);

        for (u4Idx = 0; u4Idx < _u4NoOfTags; u4Idx++)
        {
            printf("Dynamic Tag No: %d\n", (int)u4Idx);
            printf("\tTagName: %s\n", _arUpgCfg[u4Idx].szTagName);
            printf("\tFlashType: %d\n", _arUpgCfg[u4Idx].eFlashType);
            printf("\tPartitionID: %d\n", _arUpgCfg[u4Idx].u1PartitionID);

            i4Ret = x_dlm_reg_append_callback2((UCHAR *)_arUpgCfg[u4Idx].szTagName, _u4BufSize, _LdrDynamicUpgrade);
            if (i4Ret != DLM_OK)
            {
                printf("Warning: x_dlm_reg_append_callback2 return: %d.\n", (int)i4Ret);
            }
        }

        _fgupgrading = 1;

        /* Find "mgpt" section then update partition table */
        UCHAR mgpt[] = "mgpt";
        x_dlm_reg_append_callback(mgpt, 63*512, _LdrGPTUpgrade);
        if (x_dlm_download_by_tag(szFileNameWithPath, mgpt, NULL) == DLM_OK)
        {
            x_dlm_unreg_append_callback(mgpt);
            Loader_PartInit(1);
        }

        // Update preloader data in boot partiton1..
        // trigger loader partition first
#if BOOTLOADER_UPGRADE_TAGS
        UCHAR rom[] = "rom";
        if (x_dlm_download_by_tag(szFileNameWithPath, rom, NULL) == DLM_OK)
        {
            x_dlm_unreg_append_callback(rom);
        }
        UCHAR load[] = "mbt";
        if (x_dlm_download_by_tag(szFileNameWithPath, load, NULL) == DLM_OK)
        {
            x_dlm_unreg_append_callback(load);
        }
#endif

        // if upgrade loader.bin successful, reboot TV for the others upgrade.
        if (is_loader_written)
        {
            uenv_update_value("pkg_upgrade_flag","continue");
            printf("@@@ NEW BOOTLOADER was updated. Reboot and use new bootloader\n");
            _LdrLoaderUpgradeReboot();
        }

        upgrade_mpool_partition(szFileNameWithPath);

        if ((x_dlm_download((CHAR *)szFileNameWithPath, NULL, 0)) != DLM_OK)
        {
            printf("loader upgrade failed !\n");
            _fgupgrading = 0;
            ASSERT(0);
        }
        if(uenv_verctl() == 0) {
            if (_PkgVerChk(t_code_hdr.ui4_time, 1)) {
                printf("set new version number fail\n.");
            }
        }
        Upgrade_led_init(FALSE);
        uenv_update_value("pkg_upgrade_flag","success");
		show_Finish(0);

        _fgupgrading =0;
        printf("Success!\n");
    }
    else
    {
		show_Error(0);
        printf("No proper firmware exist, ");
        return 1;
    }

    return 0;
}

#if defined(CC_SDMMC_SUPPORT) || defined(CC_EMMC_UPGRADE_SUPPORT)
static INT32 __ClearEMMCUpgradeFlag(LDR_DATA_T *prLdrData)
{
    prLdrData->rDtvCfg.u1Upgrade_Ext = 0x79;
    if (EEPDTV_SetCfg(&prLdrData->rDtvCfg))
    {
        printf("\nError: write DtvCfg to eeprom fail.\n");
        return 1;
    }
    MSDC_EmmcHostSet(0);

    return 0;
}
#endif

static INT32 _Delay_time_for_Uenv(void)
{
    int u4delaytime = 200;
    char *uvalue = NULL;

    if (!uenv_get("MUSB_DelayTime", &uvalue) && uvalue) {
        u4delaytime = (INT32)x_strtoll(uvalue, NULL, 10);
        printf("uenv MUSB_DelayTime=%d\n", u4delaytime);
        if(u4delaytime < 0 || u4delaytime > 10000)
            u4delaytime = 200;
    }

    mdelay(u4delaytime);

    return u4delaytime;
}

static INT32 _LdrUsbUpgrade(LDR_DATA_T *prLdrData, char *szFileName, UINT32 u4Upgrade)
{
    INT32 i4Result;
    _fgDeviceType = 3;
    x_strlcpy(_szFileName, szFileName, sizeof(_szFileName));

    LDR_UsbVbusOn();
    if (MUSB3_Init(1))
    {
        printf("\nInit USB3 fail !\n\n");
        return 1;
    }
    _Delay_time_for_Uenv();
    // Check if usb device is inserted.
    MUSB3_poll();

    i4Result = MUSB3_GetInsert();
    if (i4Result != 1) //FIND_CLASS_MASS_STORAGE
    {
        _fgDeviceType |= 0x01;
        printf("\nNo USB device on U3 port.\n\n");
    }
    else
    {
        _fgDeviceType &= ~0x01;
        printf("\nFind USB device on U3 port.\n\n");
    }

#if defined(CC_SDMMC_SUPPORT) || defined(CC_EMMC_UPGRADE_SUPPORT)
    if ((prLdrData->rDtvCfg.u1Upgrade_Ext)==0x59)
    {
        _fgDeviceType &= ~0x02;
        printf("\nFind EMMC OAD flag,Priority to upgrade OAD.\n\n");
    }
    else
    {
        _fgDeviceType |= 0x02;
        printf("\nNo EMMC OAD flag.\n\n");
    }

    if ((_fgDeviceType & 0x02) == 0x00)
    {
        printf("Wait eMMC medium to be mounted...\n");
        MSDC_EmmcHostSet(1);
    }
    else
#endif
    if ((_fgDeviceType & 0x01) == 0x00)
    {
        printf("Wait USB medium to be mounted...\n");
    }
    else
    {
        printf("No USB or eMMC medium to mount !\n");
        return 1;
    }

    if (fm_init() != FMR_OK)
    {
        printf("\nError: Init FM fail.\n");
        return 1;
    }

    if (x_fm_fat_init(NULL) != FMR_OK)
    {
        printf("\nError: Init FAT fail.\n");
        return 1;
    }
#if defined(CC_SDMMC_SUPPORT) || defined(CC_EMMC_UPGRADE_SUPPORT)
    if ((_fgDeviceType & 0x02) == 0x00)
    {
        if(_LdrEmmcRawRead())
        {
            if (_LdrSDMount())
            {
                printf("\nError: SD/eMMC mount fail.\n");
                __ClearEMMCUpgradeFlag(prLdrData);
                return 1;
            }

            if(_LdrSDFileRead() == 1)
            {
                printf("\nError: No valid upgrade file found in SD/eMMC medium.\n");
                __ClearEMMCUpgradeFlag(prLdrData);
                return 1;
            }
        }
    }
    else
#endif
    if ((_fgDeviceType & 0x01) == 0x00)
    {
        if (_LdrUsbMount())
        {
            printf("\nError: USB mount fail.\n");
            return 1;
        }

        if(_LdrUsbFileRead() == 1)
        {
            printf("\nError: No valid upgrade file found in USB medium.\n");
            return 1;
        }
    }

    //show logo when upgrade.
    //LDR_LogoDisplay(prLdrData, 1);
    //vDrvTurnOnBacklt();

    // disable watchdog
    //vIO32Write4B(PDWNC_WDTCTL, 0);
    CHIP_DisableWatchdog();

    if (_LdrDlmHandler(u4Upgrade))
    {
#if defined(CC_SDMMC_SUPPORT) || defined(CC_EMMC_UPGRADE_SUPPORT)
        if ((prLdrData->rDtvCfg.u1Upgrade_Ext)==0x59)
        {
            __ClearEMMCUpgradeFlag(prLdrData);
            printf("\nError: EMMC upgrade fail.\n");
        }
        else
#endif
        {
            printf("\nError: USB upgrade fail.\n");
        }

        return 1;
    }

#if defined(CC_SDMMC_SUPPORT) || defined(CC_EMMC_UPGRADE_SUPPORT)
    if ((prLdrData->rDtvCfg.u1Upgrade_Ext)==0x59)
    {
        if (__ClearEMMCUpgradeFlag(prLdrData))
            return 1;
    }
#endif

    // To display logo for upgrade success.
    //LDR_LogoDisplay(prLdrData, 4);

    return 0;
}
#include "drvSWIR.h"
static int _LDR_Check_IR_Upgrade()
{
    struct IR_KEY_Value {
        unsigned char u8Protocol;
        unsigned int u32Headcode;
        unsigned short int u16Keycode;
        unsigned char u8Repeat;
    } IRValue;
    int cnt = 30;
    int IR_cnt = 0;
    char ret = 0;
    unsigned char Preset_IR_key;
    char * uvalue = NULL;
    int IR_Flag = 0 ,IR_Flag_bak = 0;

    if(uenv_get("CA_IR_Upgrade_Key", &uvalue) && !uvalue) {
        printf("IR upgrade key is not specified.\n");
        return 0;
    }

    drv_IR_SW_Initialize();
    mdelay(100);

    if (Get_IR_Upgrade_Flag() == 0) {
        printf("no ir key pressed, skip PKG upgrade.\n");
        return 0;
    }

    Preset_IR_key = (unsigned char)x_strtoll(uvalue, NULL, 10);
    printf("CA_IR_Upgrade_Key = %d\n", Preset_IR_key);

    while (cnt--) {
        ret = drv_IR_SW_GetKeyCode(&IRValue.u8Protocol, &IRValue.u32Headcode, &IRValue.u16Keycode, &IRValue.u8Repeat);
        if(ret) {
            if (IRValue.u16Keycode == Preset_IR_key)
                IR_cnt ++;
            printf("%s:%d IR_cnt = %d\n", __func__, __LINE__, IR_cnt);
        }

        mdelay(100);

        IR_Flag = Get_IR_Upgrade_Flag();
        if(IR_Flag <= IR_Flag_bak)
            break;
        IR_Flag_bak = IR_Flag;
    }

    switch (IRValue.u8Protocol) {
        case E_IR_TYPE_RC5:
        case E_IR_TYPE_RC6:
            if (IR_cnt >= 20)
                return 1;
            break;

        case E_IR_TYPE_NEC:
        default :
            if (Get_IR_Upgrade_Flag() > 100)
                return 1;
            break;
    }

    return 0;
}

static int _LDR_EnvSkipUpgrade(LDR_DATA_T *prLdrData)
{
    char *val = NULL;
    char *pkg_flag = NULL;

    //OAD Upgrade are always allowed
#if defined(CC_SDMMC_SUPPORT) || defined(CC_EMMC_UPGRADE_SUPPORT)
    if ((prLdrData->rDtvCfg.u1Upgrade_Ext)==0x59)
        return 0;
#endif
    if (!uenv_get("pkg_upgrade_flag",&pkg_flag) && pkg_flag) {
        if (!strcmp(pkg_flag,"continue"))
            return 0;
        else if (!strcmp(pkg_flag,"success")) {
            if (!LDR_isAndroidRecovery()) {
                _LdrSetUpgradeBit_1(prLdrData, 0);
                uenv_update_value("pkg_upgrade_flag","done");
                printf("\n@@@_LdrSetUpgradeBit_1 had set to 1: Upgrade success, clear flag to 0.\n\n");
            } else {
                printf("@@@   in android recovery mode. also ignore next time upgrade\n");
            }
           return 1;
        }
    }

    if (!uenv_get("do_pkg_upgrade", &val) && val) {
        if (!strcmp(val, "all"))
            return 0;

        if (!strcmp(val, "IR_Upgrade")) {
            if (_LDR_Check_IR_Upgrade()) {
                printf("IR Upgrade Check, IR startup upgrade.\n");
                return 0;
            }
            else {
                printf("IR Upgrade Check, skip PKG upgrade.\n");
                return 1;
            }
        }

        if (!strcmp(val, "0")) {
            printf("uenv 'do_pkg_upgrade=0', skip PKG upgrade\n");
            return 1;
        }
    }

    return 0;
}

static int _LDR_EnvFlashLog(void)
{
    char *val = NULL;
    if (!uenv_get("pkg_flash_log", &val) && val) {
        if (!strcmp(val, "1")) {
            printf("uenv 'pkg_flash_log=1', show verbose flash log\n");
            return 1;
        }
    }
    return 0;
}

UINT32 LDR_CheckUpgrade(LDR_DATA_T *prLdrData)
{
    if (_LDR_EnvSkipUpgrade(prLdrData))
        return 0;

    _flash_verbose_log = _LDR_EnvFlashLog();

    // Check DTVCFG_FLAG_USB_UPGRADE_ON for usb upgrade
    if ((DRVCUST_InitGet(eAutoUsbUpgradeEnable))
        ||((DRVCUST_InitGet(eEepromUsbUpgradeEnable)) && (prLdrData->rDtvCfg.u1Flags & (DTVCFG_FLAG_USB_UPGRADE_ON)))
        )
    {
        if (prLdrData->rDtvCfg.u1Flags2 & (DTVCFG_FLAG_USB_UPGRADE_ON))
        {
            printf("\n@@@_LdrSetUpgradeBit_1 had set to 1: ignore this time upgrade, then clear flag to 0.\n\n");
            if (!LDR_isAndroidRecovery()) {
                _LdrSetUpgradeBit_1(prLdrData, 0);
            } else {
                printf("@@@   in android recovery mode. also ignore next time upgrade\n");
            }
            return 0;
        }

        printf("\nDo USB upgrade ...\n\n");

        if (_LdrUsbUpgrade(prLdrData, (char *)DRVCUST_InitGetUptr(eUsbUpgradeFileName), PC_UPGRADE_CTRL_NOR_1))
        {
            printf("USB/EMMC upgrade stop !\n");
            _LdrSetUpgradeBit(prLdrData, 0);
            return 1;
        }

    #if defined(ANDROID)
        EepromFlag[0] = EEPROM_REBOOT_FLAG;
        UNUSED(EEPROM_Write(u4RebootEepromOffset, (UPTR)EEPROM_REBOOT_TAG, sizeof(EEPROM_REBOOT_TAG)));
        UNUSED(EEPROM_Write(u4RebootFlagEepromOffset, (UPTR)((void *)EepromFlag), 1));
    #endif

        _LdrSetUpgradeBit(prLdrData, 0);
        x_thread_delay(1000);
        _LdrSetUpgradeBit_1(prLdrData, 1);
        printf("\n@@@ upgrade finish _LdrSetUpgradeBit_1 set to 1: ignore next upgrade.\n");
        printf("\n@@@ === reboot ===\n");

        //BIM_WRITE32(REG_RW_GPRDW6, 0);

        CHIP_Reboot();
    }
    return 0;
}

/* LDR_ForceUpgrade: this function Not used in CA loader */
UINT32 LDR_ForceUpgrade(LDR_DATA_T *prLdrData)
{
    return 0;
}

