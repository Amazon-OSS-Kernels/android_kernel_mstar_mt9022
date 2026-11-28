//<MStar Software>
//******************************************************************************
// MStar Software
// Copyright (c) 2010 - 2012 MStar Semiconductor, Inc. All rights reserved.
// All software, firmware and related documentation herein ("MStar Software") are
// intellectual property of MStar Semiconductor, Inc. ("MStar") and protected by
// law, including, but not limited to, copyright law and international treaties.
// Any use, modification, reproduction, retransmission, or republication of all
// or part of MStar Software is expressly prohibited, unless prior written
// permission has been granted by MStar.
//
// By accessing, browsing and/or using MStar Software, you acknowledge that you
// have read, understood, and agree, to be bound by below terms ("Terms") and to
// comply with all applicable laws and regulations:
//
// 1. MStar shall retain any and all right, ownership and interest to MStar
//    Software and any modification/derivatives thereof.
//    No right, ownership, or interest to MStar Software and any
//    modification/derivatives thereof is transferred to you under Terms.
//
// 2. You understand that MStar Software might include, incorporate or be
//    supplied together with third party`s software and the use of MStar
//    Software may require additional licenses from third parties.
//    Therefore, you hereby agree it is your sole responsibility to separately
//    obtain any and all third party right and license necessary for your use of
//    such third party`s software.
//
// 3. MStar Software and any modification/derivatives thereof shall be deemed as
//    MStar`s confidential information and you agree to keep MStar`s
//    confidential information in strictest confidence and not disclose to any
//    third party.
//
// 4. MStar Software is provided on an "AS IS" basis without warranties of any
//    kind. Any warranties are hereby expressly disclaimed by MStar, including
//    without limitation, any warranties of merchantability, non-infringement of
//    intellectual property rights, fitness for a particular purpose, error free
//    and in conformity with any international standard.  You agree to waive any
//    claim against MStar for any loss, damage, cost or expense that you may
//    incur related to your use of MStar Software.
//    In no event shall MStar be liable for any direct, indirect, incidental or
//    consequential damages, including without limitation, lost of profit or
//    revenues, lost or damage of data, and unauthorized system use.
//    You agree that this Section 4 shall still apply without being affected
//    even if MStar Software has been modified by MStar in accordance with your
//    request or instruction for your use, except otherwise agreed by both
//    parties in writing.
//
// 5. If requested, MStar may from time to time provide technical supports or
//    services in relation with MStar Software to you for your use of
//    MStar Software in conjunction with your or your customer`s product
//    ("Services").
//    You understand and agree that, except otherwise agreed by both parties in
//    writing, Services are provided on an "AS IS" basis and the warranty
//    disclaimer set forth in Section 4 above shall apply.
//
// 6. Nothing contained herein shall be construed as by implication, estoppels
//    or otherwise:
//    (a) conferring any license or right to use MStar name, trademark, service
//        mark, symbol or any other identification;
//    (b) obligating MStar or any of its affiliates to furnish any person,
//        including without limitation, you and your customers, any assistance
//        of any kind whatsoever, or any information; or
//    (c) conferring any license or right under any intellectual property right.
//
// 7. These terms shall be governed by and construed in accordance with the laws
//    of Taiwan, R.O.C., excluding its conflict of law rules.
//    Any and all dispute arising out hereof or related hereto shall be finally
//    settled by arbitration referred to the Chinese Arbitration Association,
//    Taipei in accordance with the ROC Arbitration Law and the Arbitration
//    Rules of the Association by three (3) arbitrators appointed in accordance
//    with the said Rules.
//    The place of arbitration shall be in Taipei, Taiwan and the language shall
//    be English.
//    The arbitration award shall be final and binding to both parties.
//
//******************************************************************************
//<MStar Software>

//-------------------------------------------------------------------------------------------------
// Includes
//-------------------------------------------------------------------------------------------------
//#include <exports.h>
//#include <environment.h>
#include <errno.h>
#include <MsTypes.h>
#include <MsDebug.h>
//#include <MsRawIO.h>
#include <MsEnvironment.h>
#include <MsMmap.h>
//#include <MsUtility.h>
//#include <miu/MsDrvMiu.h>
#include <MsSystem.h>
//#include <MsApiSpi.h>

#include <uboot_mmap.h>
#include <bootlogo/MsBootLogo.h>
#include <autoconf.h>
#include <ctype.h>
//-------------------------------------------------------------------------------------------------
//  Debug Functions
//-------------------------------------------------------------------------------------------------
#define CONFIG_SYS_CBSIZE       2048
#define ARRAY_SIZE(a)                      (sizeof(a) / sizeof((a)[0]))
//-------------------------------------------------------------------------------------------------
//  Local Defines
//-------------------------------------------------------------------------------------------------
#define MMAP_ID_LXMEM "E_LX_MEM"
#define MMAP_ID_EMAC "E_EMAC_MEM"
#define MMAP_ID_GMAC "E_GMAC_MEM"

#define MMAP_ID_GE "E_MST_GEVQ"
#define MMAP_ID_GOP "E_MST_GOP_REGDMA"
#define MMAP_ID_PM51_USAGE "E_MMAP_ID_PM51_USAGE_MEM"
#define MMAP_ID_FLUSH_BUFFER "E_MMAP_ID_FLUSH_BUFFER"
#define MMAP_ID_PM51_CODE "E_MMAP_ID_PM51_CODE_MEM"
#define MMAP_ID_XC_MAIN_FB "E_MMAP_ID_XC_MAIN_FB"
#define MMAP_ID_FRC_4K2K "E_MMAP_ID_FRC_4K2K"


#define ENV_DRAM_LEN      "DRAM_LEN"
#define ENV_LX_MEM_LEN    "LX_MEM"
#define ENV_EMAC_MEM_LEN  "EMAC_MEM"
#define ENV_GMAC_MEM      "GMAC_MEM"

#define ENV_LX_MEM2       "LX_MEM2"
#define ENV_LX_MEM3       "LX_MEM3"
#define ENV_LX_MEM4       "LX_MEM4"
#define ENV_PM51_ADDR     "PM51_ADDR"
#define ENV_PM51_LEN      "PM51_LEN"

#define ENV_MBOOT_ADDR   "E_MMAP_ID_MBOOT_MEM_USAGE_ADR"
#define ENV_MBOOT_LEN      "E_MMAP_ID_MBOOT_MEM_USAGE_LEN"

#define ENV_GE_MEM "GE_ADDR"
#define ENV_GE_LEN "GE_LEN"
#define ENV_GOP_MEM "GOP_ADDR"
#define ENV_GOP_LEN "GOP_LEN"
#define ENV_TEE_MODE "tee_mode"
#define ENV_SAR5 "SAR5"
#define ENV_PM_PATCH "pm_path"
#define ENV_SYNC_MMAP "sync_mmap"
#define ENV_RAM_LOG "RAMLOG"
#define ENV_RECOVER_BUFFER "recovery_fbaddr"
#define ENV_RT_PM "RTPM_INFO"
#define ENV_RT_FRC_R2 "FRC_R2_INFO"
#if defined(__ARM__)
#define MIU1_LOGIC_ADR_OFFSET 0xA0000000
#else
#define MIU1_LOGIC_ADR_OFFSET 0x60000000
#endif

#if (CONFIG_OAD_IN_MBOOT)
#define OAD_IN_MBOOT         "OAD_IN_MBOOT"
#endif

#define ENV_51ONRAM         "51OnRam"
#if ((ENABLE_BOOTING_FROM_EXT_SPI_WITH_PM51==1)||(ENABLE_BOOTING_FROM_OTP_WITH_PM51==1))
#define ENV_51ONRAM_CFG         "1"
#else
#define ENV_51ONRAM_CFG         "0"
#endif

#define BOOTARGS_ITEM_MAX_LEN   192
#define TEMP_BUFFER_SIZE 64

#define ANDROID_BOOT_STATE "androidboot.verifiedbootstate"

extern BOOLEAN bIsLoadMmapSuccess;
char miuID[][MAX_MMAP_ID_LEN]={
    "MIU0_GROUP_SELMIU",
    "MIU0_GROUP_PRIORITY",
    "MIU1_GROUP_SELMIU",
    "MIU1_GROUP_PRIORITY",
    "MIU2_GROUP_SELMIU",
    "MIU2_GROUP_PRIORITY"
};

char mmapID[][MAX_MMAP_ID_LEN]={
        "E_LX_MEM",
        "E_LX_MEM2",
        "E_LX_MEM3",
        "E_LX_MEM4",
        "E_EMAC_MEM",
        "E_GMAC_MEM",
        "E_MMAP_ID_KERNEL_RANGE0",
        "E_MMAP_ID_NUTTX_MEM",
        "E_MMAP_ID_HW_AES_BUF",
        "E_MMAP_ID_PM51_CODE_MEM",
        "E_MMAP_ID_PM51_USAGE_MEM",
        "E_MMAP_ID_MAD_R2",
        "E_MMAP_ID_MAD_SE",
        "E_MMAP_ID_XC_MLG",
        "E_MMAP_ID_MAD_DEC",
        "E_MMAP_ID_MAD_COMMON",
        "E_MMAP_ID_JPD_READ",
        "E_MMAP_ID_JPD_WRITE",
        "E_MMAP_ID_PHOTO_INTER",
        "E_DFB_FRAMEBUFFER",
        "E_MMAP_ID_GOP_FB",
        "E_MMAP_ID_XC_MAIN_FB",
        "E_MMAP_ID_FRC_4K2K",
        "E_MMAP_ID_VE",
        "E_MMAP_ID_VDEC_CPU",
        "E_MMAP_ID_VDEC_BITSTREAM",
        "E_MMAP_ID_VDEC_SUB_BITSTREAM",
        "E_MMAP_ID_VDEC_FRAMEBUFFER", // VDEC_FRAMEBUFFER
        "E_MMAP_ID_MBOOT_MEM_USAGE",
        "E_MMAP_ID_DIP_10M_2",
        "E_MMAP_ID_CAMERA",
        "E_MMAP_ID_BOOTLOGO_BUFFER",
        "E_MMAP_ID_RECOVERY_BUFFER",
        "E_MMAP_ID_LZO_MEM_USAGE",
        "E_MMAP_ID_XC_FRC_PQ",
        "E_MMAP_ID_XC_FRC_R",
        "E_MMAP_ID_XC_FRC_L",
        "E_MMAP_ID_XC1_MAIN_FB",
        "E_MMAP_ID_XC_SELF",
#if (CONFIG_LOCAL_DIMMING==1)
        "E_MMAP_ID_LOCAL_DIMMING", // local dimming_BUFFER
#endif
#if (CONFIG_ENABLE_DEMURA==1)
        "E_MMAP_ID_DEMURA",
#endif
#if (CONFIG_URSA12_VB1_FRC_BRINGUP)
        "E_MMAP_ID_FRC_R2",
#endif
#if (CONFIG_MSTAR_FAST_STR)
        "E_MMAP_ID_FAST_STR_BUFFER",
        "E_MMAP_ID_NUTTX_STR_STATUS",
#endif
#if (CONFIG_MSTAR_R2_STR)
        "E_MMAP_ID_NUTTX_STR_STATUS",
#endif
        "E_MMAP_ID_DMX_SECBUF",
#if (CONFIG_BOOTVIDEO == 1)
    "E_MMAP_ID_VDEC_AEON",
    "E_MMAP_ID_VDEC_FRAME_BUF",
    "E_MMAP_ID_VDEC_BITSTREAM",
    "E_MMAP_ID_XC_MENULOAD_BUF",
    "E_MMAP_ID_VIDEO_FILE_IN",
#endif
    "E_MMAP_ID_TEE_RAMLOG",
    "E_MMAP_ID_RECOVERY_BUFFER_ADR",
    "E_MMAP_ID_MBOOT_GOP_SPINNER_BUFFER",
    "E_MMAP_ID_XC_AUTODOWNLOAD",
    };

#if (ENABLE_MODULE_ENV_IN_SERIAL)
#define SECTOR_SIZE   0x10000
#define ENV_SECTOR_SIZE   SECTOR_SIZE
#elif (ENABLE_MODULE_ENV_IN_NAND)
extern  int ubi_get_volume_size(char *, size_t* );
extern int ubi_get_leb_size(void);
#define SECTOR_SIZE   ubi_get_leb_size()
#define ENV_SECTOR_SIZE   SECTOR_SIZE
#elif (ENABLE_MODULE_ENV_IN_MMC)
#define SECTOR_SIZE   0x200
#define ENV_SECTOR_SIZE   0x10000
#elif (ENABLE_MODULE_ENV_IN_UFS)
#include "MsUfs.h"
#define SECTOR_SIZE   0x1000
#define ENV_SECTOR_SIZE   0x10000
#endif

static MMAP_MAPING staUbootMapMaping[] = {
    { E_ID_NULL                , NULL                                                     , NULL},

    { E_LX_MEM                , "E_LX_MEM"                                           , "MI_KERNEL_POOL1"},
    { E_LX_MEM2              , "E_LX_MEM2"                                          , "MI_KERNEL_POOL2"},
    { E_LX_MEM3              , "E_LX_MEM3"                                          , "MI_KERNEL_POOL3"},
    { E_LX_MEM4              , "E_LX_MEM4"                                          , "MI_KERNEL_POOL4"},
    { E_EMAC_MEM           , "E_EMAC_MEM"                                       , "EMAC_MEM"},

    { E_GMAC_MEM          , "E_GMAC_MEM"                                       , "GMAC_MEM"},
    { E_NUTTX_MEM         , "E_MMAP_ID_NUTTX_MEM"                       , NULL},
    { E_HW_AES_BUF       , "E_MMAP_ID_HW_AES_BUF"                     , NULL},
    { E_PM51_MEM           , "E_MMAP_ID_PM51_USAGE_MEM"             , "MI_PM51_MEM"},
    { E_MAD_R2               , "E_MMAP_ID_MAD_R2"                             , "MI_MAD_ADV_BUF"},

    { E_MAD_SE                , "E_MMAP_ID_MAD_SE"                             , "MI_MAD_SE_BUF"},
    { E_MAD_DEC             , "E_MMAP_ID_MAD_DEC"                           , "MI_MAD_DEC_BUF"},
    { E_JPD_READ             , "E_MMAP_ID_JPD_READ"                                  , "MI_JPD_READ_BUF"},
    { E_JPD_WRITE            , "E_MMAP_ID_JPD_WRITE"                        , "MI_JPD_OUT"},
    { E_PHOTO_INTER        , "E_MMAP_ID_PHOTO_INTER"                    , "MI_JPD_INTER_BUF"},

    { E_DFB_FRAMEBUFFER , "E_DFB_FRAMEBUFFER"                          , "MI_GOP_GWIN_RB"},
    { E_XC_MAIN_FB          , "E_MMAP_ID_XC_MAIN_FB"                    , "MI_XC_MAIN_FRAME_BUF"},
    { E_XC_FRC_PQ           , "E_MMAP_ID_XC_FRC_PQ"                     , NULL},
    { E_XC_FRC_R             , "E_MMAP_ID_XC_FRC_R"                       , NULL},
    { E_XC_FRC_L              , "E_MMAP_ID_XC_FRC_L"                       , NULL},

    { E_XC1_MAIN_FB         , "E_MMAP_ID_XC1_MAIN_FB"                , "MI_XC1_MAIN_FRAME_BUF"},
    { E_XC_SELF                 , "E_MMAP_ID_XC_SELF"                        , NULL},
    { E_VE                          , "E_MMAP_ID_VE"                                 , "MI_VE_FRAME_BUF"},
    { E_BOOTLOGO_BUFFER , "E_MMAP_ID_BOOTLOGO_BUFFER"       , "MI_BOOTLOGO_BUF"},
    { E_VDEC_BITSTREAM   , "E_MMAP_ID_VDEC_BITSTREAM"          , "MI_VDEC_BITSTREAM"},

    { E_VDEC_SUB_BITSTREAM, "E_MMAP_ID_VDEC_SUB_BITSTREAM", "MI_VDEC1_BITSTREAM"},
    { E_MBOOT_MEM_USAGE     , "E_MMAP_ID_MBOOT_MEM_USAGE"   ,"MI_MBOOT_MEM_USAGE"},
    { E_RECOVERY_BUFFER       , "E_MMAP_ID_RECOVERY_BUFFER"     ,"MI_AN_RECOVERY_BUF"},
    { E_LZO_MEM_USAGE          , "E_MMAP_ID_LZO_MEM_USAGE"       , "MI_AN_LZO_MEM_USAGE"},
    { E_LOCAL_DIMMING           , "E_MMAP_ID_LOCAL_DIMMING"        , NULL},

    { E_DEMURA                      , "E_MMAP_ID_DEMURA"                       ,NULL},
    { E_FRC_R2                       , "E_MMAP_ID_FRC_R2"                        ,NULL},
    { E_FAST_STR_BUFFER       , "E_MMAP_ID_FAST_STR_BUFFER"        ,NULL},
    { E_NUTTX_STR_STATUS    , "E_MMAP_ID_NUTTX_STR_STATUS"     ,NULL},
    { E_DMX_SECBUF              , "E_MMAP_ID_DMX_SECBUF"                , "MI_TSP_SECT_BUF"},

    { E_VDEC_AEON                , "E_MMAP_ID_VDEC_AEON"                 ,"MI_VDEC_AEON"},
    { E_VDEC_FRAME_BUF       , "E_MMAP_ID_VDEC_FRAME_BUF"         ,"MI_VDEC_FRAME_BUF"},
    { E_XC_MENULOAD_BUF     , "E_MMAP_ID_XC_MENULOAD_BUF"      ,"MI_MENULOAD_BUF"},
    { E_VIDEO_FILE_IN            , "E_MMAP_ID_VIDEO_FILE_IN"             ,NULL},
    { E_TEE_RAMLOG               , "E_MMAP_ID_TEE_RAMLOG"                ,NULL},

    { E_VDEC_CPU                 , "E_MMAP_ID_VDEC_CPU"                     ,NULL},
    { E_OAD_DOWNLOAD        , "E_MMAP_ID_OAD_DOWNLOAD"           ,NULL},
    { E_ID_XC_FRC_L_MEDS        , "E_MMAP_ID_XC_FRC_L_MEDS"           ,NULL},
    { E_ID_XC_FRC_R_MEDS        , "E_MMAP_ID_XC_FRC_R_MEDS"           ,NULL},
    { E_ID_XC_AUTODOWNLOAD ,"E_MMAP_ID_XC_AUTODOWNLOAD", NULL},
    { E_ID_OPTEE_MEM_SHM ,"E_MMAP_ID_OPTEE_MEM_SHM", "E_MMAP_ID_OPTEE_MEM_SHM"},
};
#define MMAP_PATH_ONESN "MMAP_PATH"

//-------------------------------------------------------------------------------------------------
//  Global Variables
//-------------------------------------------------------------------------------------------------
extern unsigned int cfg_env_offset;
extern unsigned long gOpteeFailFlag;
//-------------------------------------------------------------------------------------------------
//  Local Variables
//-------------------------------------------------------------------------------------------------

//-------------------------------------------------------------------------------------------------
//  Extern Functions
//-------------------------------------------------------------------------------------------------
extern int snprintf(char *str, size_t size, const char *fmt, ...);
//-------------------------------------------------------------------------------------------------
//  Private Functions
//-------------------------------------------------------------------------------------------------
static int get_mmap_range_by_id(char *mmap_id, MS_U64 *pmap_begin, MS_U64 *pmap_end);
static void get_mmap_range(char *mmap_addr_str, char *mmap_len_str, MS_U64 *pmap_begin, MS_U64 *pmap_end);
MS_BOOL is_overlap_mboot_mmap(char *mmap_id);


int get_value_from_env(char *id, unsigned int defval, MS_PHYADDR *addr)
{
    char *pEnv=NULL;

    UBOOT_TRACE("IN\n");
    if((id==NULL))
    {
        UBOOT_ERROR("One of the parameters is a null pointer\n");
        return -1;
    }
    UBOOT_DEBUG("id=%s\n",id);

    uenv_get(id,&pEnv);
    if(pEnv)
    {
//		printf("%s:%d : %s=%s\n", __func__, __LINE__, id, pEnv);
        *addr = (MS_PHYADDR)simple_strtoull(pEnv, NULL, 16);
        UBOOT_DEBUG("*addr=0x%x from environment\n",(unsigned int)(*addr));

        if (is_overlap_mboot_mmap(id) != TRUE)
        {
            UBOOT_TRACE("OK\n");
            return -1;
        }
    }
    else
    {
        if(defval!=NO_DEFAULT_MMAP_VALUE)
        {
            *addr = defval;
	        UBOOT_DEBUG("*addr=0x%llx from defval\n",(MS_U64)*addr);
		}
		else
		{
	        UBOOT_DEBUG("no mmap(%s) information!!\n",id);
            return -1;
		}
    }

    UBOOT_TRACE("OK\n");
    return 0;
}

static int get_map_ID(UBOOT_MMAP_ID id, char *mapID,char * type)
{
    char *pEnv=NULL;
    char *tempID = NULL;

    UBOOT_TRACE("IN\n");
    if((id==NULL)||(type==NULL))
    {
        UBOOT_ERROR("One of the parameters is a null pointer\n");
        return -1;
    }
    uenv_get("MAP_TYPE",&pEnv);
   if(pEnv!=NULL && strcmp(pEnv, "MI")==0) //mi3.0 format
    {
        UBOOT_DEBUG(" MI ID=%s\n",staUbootMapMaping[id].miMapID);
        if((staUbootMapMaping[id].miMapID)==NULL)
        {
            UBOOT_ERROR("Map ID maping to [%d] a null pointer !!\n",staUbootMapMaping[id].u8MapID);
            UBOOT_TRACE("OK\n");
            return -1;
        }
        tempID=staUbootMapMaping[id].miMapID;
    }
   else //SN AN other map format...
    {
        UBOOT_DEBUG(" SN ID=%s\n",staUbootMapMaping[id].snMapID);
        if((staUbootMapMaping[id].snMapID)==NULL)
        {
            UBOOT_ERROR("Map ID maping to [%d] a null pointer !!\n",staUbootMapMaping[id].u8MapID);
            UBOOT_TRACE("OK\n");
            return -1;
        }
        tempID=staUbootMapMaping[id].snMapID;
    }
    snprintf(mapID,TEMP_BUFFER_SIZE,"%s%s",tempID,type);
    UBOOT_DEBUG("newID: %s\n",mapID);

    UBOOT_TRACE("OK\n");
    return 0;
}
static int _get_new_map_format_from_env(UBOOT_MMAP_ID id, unsigned int defval, MS_PHYADDR *addr,char * type)
{
    char newID[TEMP_BUFFER_SIZE]="\0";
    int ret=0;

    UBOOT_TRACE("IN\n");
    ret=get_map_ID(id,newID,type);
    UBOOT_DEBUG("buffer: %s\n",newID);
    if(ret!=0)
    {
        UBOOT_ERROR("One of the parameters is a null pointer\n");
        return -1;
    }
    ret=get_value_from_env(newID,defval,addr);
    if(ret!=0)
    {
            UBOOT_ERROR("get %s fail\n",newID);
            return -1;
    }
    UBOOT_TRACE("OK\n");
    return 0;

}

int get_map_addr_from_env(UBOOT_MMAP_ID id, unsigned int defval, MS_PHYADDR *addr)
{

    int ret=0;
    UBOOT_TRACE("IN\n");
    ret=_get_new_map_format_from_env(id,defval,addr,"_ADR");
    UBOOT_TRACE("OK\n");
    return ret;

}
int get_map_size_from_env(UBOOT_MMAP_ID id, unsigned int defval, MS_PHYADDR *size)
{

    int ret=0;
    UBOOT_TRACE("IN\n");
    ret=_get_new_map_format_from_env(id,defval,size,"_LEN");
    UBOOT_TRACE("OK\n");
    return ret;

}
static void get_mmap_range(char *mmap_addr_str, char *mmap_len_str, MS_U64 *pmap_begin, MS_U64 *pmap_end)
{
    char *pEnv;
    MS_U64 temp;

    uenv_get(mmap_addr_str,&pEnv);
    if(pEnv)
    {
        *pmap_begin = simple_strtoull(pEnv, NULL, 16);
    }
    uenv_get(mmap_len_str,&pEnv);
    if(pEnv)
    {
        temp = simple_strtoull(pEnv, NULL, 16);
        *pmap_end = *pmap_begin + temp;
    }
}

static int get_mmap_range_by_id(char *mmap_id, MS_U64 *pmap_begin, MS_U64 *pmap_end)
{
#define  MMAP_ADR_STRING           "_ADR"
#define  MMAP_LEN_STRING           "_LEN"
#define  MMAP_ADR_STRING_LEN       4
#define  MMAP_ID_MIN_LEN           5
#define  MMAP_ID_MAX_LEN           512

    int len, sub_len;
    char str_buf[MMAP_ID_MAX_LEN];
    char *pstr, *paddr_str, *plen_str;

    len = strlen(mmap_id);
    if ((len < MMAP_ID_MIN_LEN) || (len > MMAP_ID_MAX_LEN - 1))
    {
        UBOOT_ERROR("%s is not a vaild mmap id\n", mmap_id);
        return -1;
    }
    sub_len = len - MMAP_ADR_STRING_LEN;
    pstr = mmap_id + sub_len;
    if (strcmp(pstr, MMAP_ADR_STRING) != 0)
    {
        // a mmap_id not endwith "_ADR"
        return -1;
    }

    paddr_str = mmap_id;
    // to generate mmap_id_len
    memcpy(str_buf, mmap_id, sub_len);
    memcpy(str_buf + sub_len, MMAP_LEN_STRING, MMAP_ADR_STRING_LEN);
    str_buf[sub_len + MMAP_ADR_STRING_LEN] = NULL;
    plen_str = str_buf;

    get_mmap_range(paddr_str, plen_str, pmap_begin, pmap_end);
    return 0;

#undef  MMAP_ADR_STRING
#undef  MMAP_ADR_STRING_LEN
#undef  MMAP_ID_MIN_LEN
#undef  MMAP_ID_MAX_LEN
}

MS_BOOL is_overlap_mboot_mmap(char *mmap_id)
{
    int i;
    static int init_flag = 0;
    MS_U64 mmap_a_begin = 0, mmap_a_end = 0;
    static MS_U64 mboot_mmap_begin = 0,  mboot_mmap_end = 0;

    UBOOT_TRACE("IN\n");
    UBOOT_MMAP_ID skip_id[] = { E_MBOOT_MEM_USAGE, E_LX_MEM, E_LX_MEM2, E_LX_MEM3, E_LX_MEM4 };

    for (i = 0; i < ARRAY_SIZE(skip_id); i++)
    {
        char MapID[TEMP_BUFFER_SIZE] = "\0";
        memset(MapID, 0, sizeof(MapID));
        if(get_map_ID(skip_id[i], MapID,"_ADR") == 0)
        {
            if (strcmp(mmap_id, MapID) == 0)
            {
                // No Need to check MBOOT/LX Memory
                UBOOT_TRACE("OK\n");
                return TRUE;
            }
        }
    }

    if (init_flag == 0)
    {
        init_flag = 1;
        get_mmap_range(ENV_MBOOT_ADDR, ENV_MBOOT_LEN, &mboot_mmap_begin, &mboot_mmap_end);
    }
    if (get_mmap_range_by_id(mmap_id, &mmap_a_begin, &mmap_a_end) != 0)
    {
        // When mmap_id endwith '_LEN', then no need to check it.
        UBOOT_TRACE("OK\n");
        return TRUE;
    }

    if (mmap_a_end <= mboot_mmap_begin)        // On the left side of mboot_mmap ?
    {
        UBOOT_TRACE("OK\n");
        return TRUE;
    }else if (mmap_a_begin >= mboot_mmap_end)  // On the right side of mboot_mmap ?
    {
        UBOOT_TRACE("OK\n");
        return TRUE;
    }

    // Neither on left or right sides, it should overlap mboot_mmap;
    UBOOT_ERROR("The range of \033[31;1m%s \033[33;1moverlaps \033[31;1m%s\033[0m\n", mmap_id, ENV_MBOOT_ADDR);
    UBOOT_INFO("%-40s --> begin : 0x%llx, end : 0x%llx\n", ENV_MBOOT_ADDR, (MS_U64)mboot_mmap_begin, (MS_U64)mboot_mmap_end);
    UBOOT_INFO("%-40s --> begin : 0x%llx, end : 0x%llx\n", mmap_id, (MS_U64)mmap_a_begin, (MS_U64)mmap_a_end);
    UBOOT_TRACE("OK\n");
    return FALSE;
}

