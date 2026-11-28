/******************************************************************************
 *
 * This file is provided under a dual license.  When you use or
 * distribute this software, you may choose to be licensed under
 * version 2.1 of the GNU Lesser General Public License
 * ("LGPLv2 License") or a proprietary license agreement with
 * MediaTek Inc.
 *
 * LGPLv2.1 License
 *
 * Copyright(C) 2019 MediaTek Inc.
 *
 * This program is free software; you can redistribute it and/or modify
 * it under the terms of version 2.1 of the GNU Lesser General Public
 * License as published by the Free Software Foundation.
 *
 * This program is distributed in the hope that it will be useful, but
 * WITHOUT ANY WARRANTY; without even the implied warranty of
 * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.
 * See https://www.gnu.org/licenses/old-licenses/lgpl-2.1.html for more
 * details.
 *
 * Mediatek proprietary license
 *
 * MediaTek Inc. (C) 2019. All rights reserved.
 * Copyright Statement:
 * This software/firmware and related documentation ("MediaTek Software") are
 * protected under relevant copyright laws. The information contained herein is
 * confidential and proprietary to MediaTek Inc. and/or its licensors. Without
 * the prior written permission of MediaTek inc. and/or its licensors, any
 * reproduction, modification, use or disclosure of MediaTek Software, and
 * information contained herein, in whole or in part, shall be strictly
 * prohibited.
 * BY OPENING THIS FILE, RECEIVER HEREBY UNEQUIVOCALLY ACKNOWLEDGES AND AGREES
 * THAT THE SOFTWARE/FIRMWARE AND ITS DOCUMENTATIONS ("MEDIATEK SOFTWARE")
 * RECEIVED FROM MEDIATEK AND/OR ITS REPRESENTATIVES ARE PROVIDED TO RECEIVER
 * ON AN "AS-IS" BASIS ONLY. MEDIATEK EXPRESSLY DISCLAIMS ANY AND ALL
 * WARRANTIES, EXPRESS OR IMPLIED, INCLUDING BUT NOT LIMITED TO THE IMPLIED
 * WARRANTIES OF MERCHANTABILITY, FITNESS FOR A PARTICULAR PURPOSE OR
 * NONINFRINGEMENT. NEITHER DOES MEDIATEK PROVIDE ANY WARRANTY WHATSOEVER WITH
 * RESPECT TO THE SOFTWARE OF ANY THIRD PARTY WHICH MAY BE USED BY,
 * INCORPORATED IN, OR SUPPLIED WITH THE MEDIATEK SOFTWARE, AND RECEIVER AGREES
 * TO LOOK ONLY TO SUCH THIRD PARTY FOR ANY WARRANTY CLAIM RELATING THERETO.
 * RECEIVER EXPRESSLY ACKNOWLEDGES THAT IT IS RECEIVER'S SOLE RESPONSIBILITY TO
 * OBTAIN FROM ANY THIRD PARTY ALL PROPER LICENSES CONTAINED IN MEDIATEK
 * SOFTWARE. MEDIATEK SHALL ALSO NOT BE RESPONSIBLE FOR ANY MEDIATEK SOFTWARE
 * RELEASES MADE TO RECEIVER'S SPECIFICATION OR TO CONFORM TO A PARTICULAR
 * STANDARD OR OPEN FORUM. RECEIVER'S SOLE AND EXCLUSIVE REMEDY AND MEDIATEK'S
 * ENTIRE AND CUMULATIVE LIABILITY WITH RESPECT TO THE MEDIATEK SOFTWARE
 * RELEASED HEREUNDER WILL BE, AT MEDIATEK'S OPTION, TO REVISE OR REPLACE THE
 * MEDIATEK SOFTWARE AT ISSUE, OR REFUND ANY SOFTWARE LICENSE FEES OR SERVICE
 * CHARGE PAID BY RECEIVER TO MEDIATEK FOR SUCH MEDIATEK SOFTWARE AT ISSUE.
 * The following software/firmware and/or related documentation ("MediaTek
 * Software") have been modified by MediaTek Inc. All revisions are subject to
 * any receiver's applicable license agreements with MediaTek Inc.
 *
 *****************************************************************************/

//////////////////////////////////////////////////////////////////////////////////////////////////
//
// @file   mdrv_ldm_io.h
// @brief  GFlip KMD Driver Interface
// @author MStar Semiconductor Inc.
//////////////////////////////////////////////////////////////////////////////////////////////////

#ifndef _MDRV_LDM_SYS_H
#define _MDRV_LDM_SYS_H

#include "mdrv_mstypes.h"


#ifndef INTERFACE
#define INTERFACE extern
#endif

//=============================================================================
// Includs
//=============================================================================


//=============================================================================
// Defines
//=============================================================================
#define     AS3824_NT50585                  1       // need to turn on mdrv_ldm AS3824_NT50585 define together


//=============================================================================
// Macros
//=============================================================================

#define LD_MAX_BW       (48)//(32)
#define LD_MAX_BH       (48)//(32)
#define LD_MAX_BLOCK    (10*1024)//(1024)

#define BUFF_LENGTH       64

#define LD_MAX_HEIGHT (64)
#define LD_MAX_WIDTH (36)
#define LDF_MAX_WIDTH (64)
#define LDF_MAX_HEIGHT (64)
#define LDB_MAX_WIDTH (64)
#define LDB_MAX_HEIGHT (64)
#define LD_MAX_BLOCK_SIZE (LD_MAX_HEIGHT*LD_MAX_WIDTH*2)

#define PACKET_MAX_LENGTH (128)


//IO Ctrl defines:
#define MDRV_LDM_IOC_INIT_NR        (0)
#define MDRV_LDM_IOC_DEINIT_NR      (MDRV_LDM_IOC_INIT_NR+1)

//#define MDRV_LDM_IOC_MAX_NR              (MDRV_LDM_IOC_DEINIT_NR+1)



// use 'L' as magic number
#define MDRV_LDM_IOC_MAGIC                  ('L')
#define MDRV_LDM_IOC_INIT                   _IO(MDRV_LDM_IOC_MAGIC, 0)
#define MDRV_LDM_IOC_DEINIT                 _IO(MDRV_LDM_IOC_MAGIC, 1)
#define MDRV_LDM_IOC_ENABLE                 _IOW(MDRV_LDM_IOC_MAGIC, 2, MS_U32)
#define MDRV_LDM_IOC_DISABLE                _IOW(MDRV_LDM_IOC_MAGIC, 3, MS_U32)
#define MDRV_LDM_IOC_SUSPEND                _IOW(MDRV_LDM_IOC_MAGIC, 4, MS_U32)
#define MDRV_LDM_IOC_RESUME                 _IOW(MDRV_LDM_IOC_MAGIC, 5, MS_U32)
#define MDRV_LDM_IOC_SET_STRENGTH           _IOW(MDRV_LDM_IOC_MAGIC, 6, MS_U32)
#define MDRV_LDM_IOC_GET_DATA               _IOR(MDRV_LDM_IOC_MAGIC, 7, MS_U32)
#define MDRV_LDM_IOC_DEBUG                  _IOW(MDRV_LDM_IOC_MAGIC, 8, MS_U32)
#define MDRV_LDM_IOC_CUS_PATH               _IOW(MDRV_LDM_IOC_MAGIC, 9, MS_U32)
#define MDRV_LDM_IOC_DEMO_PATTERN           _IOW(MDRV_LDM_IOC_MAGIC, 10, MS_U32)
#define MDRV_LDM_IOC_DUMP_DRAM              _IOW(MDRV_LDM_IOC_MAGIC, 11, MS_U32)
#define MDRV_LDM_IOC_SET_LOCALSTRENGTH      _IOW(MDRV_LDM_IOC_MAGIC, 12, MS_U32)
#define MDRV_LDM_IOC_UCD_ENABLE             _IOW(MDRV_LDM_IOC_MAGIC, 13, MS_U32)
#define MDRV_LDM_IOC_UCD_DISABLE            _IOW(MDRV_LDM_IOC_MAGIC, 14, MS_U32)
#define MDRV_LDM_IOC_UCD_CURVE              _IOW(MDRV_LDM_IOC_MAGIC, 15, ST_LDM_UCD_CURVE)
#define MDRV_LDM_IOC_GET_LDF_WH             _IOW(MDRV_LDM_IOC_MAGIC, 16, MS_U32)
#define MDRV_LDM_IOC_GET_LDF_DATA           _IOW(MDRV_LDM_IOC_MAGIC, 17, MS_U32)
#define MDRV_LDM_IOC_SET_LD_LEVEL           _IOW(MDRV_LDM_IOC_MAGIC, 18, MS_U32)
#define MDRV_LDM_IOC_SET_RTPM_LD_DEVICE_INIT  _IOW(MDRV_LDM_IOC_MAGIC, 19, MS_U32)
#define MDRV_LDM_IOC_OLED_SET_GSR_ENABLE    _IOW(MDRV_LDM_IOC_MAGIC, 20, MS_U32)
#define MDRV_LDM_IOC_OLED_SET_GSR_GAIN      _IOW(MDRV_LDM_IOC_MAGIC, 21, MS_U32)
#define MDRV_LDM_IOC_OLED_GET_GSR_APL       _IOWR(MDRV_LDM_IOC_MAGIC, 22, MS_U32)
#define MDRV_LDM_IOC_OLED_GET_GSR_ENABLE    _IOWR(MDRV_LDM_IOC_MAGIC, 23, MS_U32)
#define MDRV_LDM_IOC_OLED_SET_LSP_ENABLE    _IOW(MDRV_LDM_IOC_MAGIC, 24, MS_U32)
#define MDRV_LDM_IOC_OLED_GET_LSP_ENABLE    _IOWR(MDRV_LDM_IOC_MAGIC, 25, MS_U32)
#define MDRV_LDM_IOC_OLED_SET_GSP_ENABLE    _IOW(MDRV_LDM_IOC_MAGIC, 26, MS_U32)
#define MDRV_LDM_IOC_OLED_GET_GSP_ENABLE    _IOWR(MDRV_LDM_IOC_MAGIC, 27, MS_U32)
#define MDRV_LDM_IOC_OLED_SET_HBP_ENABLE    _IOW(MDRV_LDM_IOC_MAGIC, 28, MS_U32)
#define MDRV_LDM_IOC_OLED_GET_HBP_ENABLE    _IOWR(MDRV_LDM_IOC_MAGIC, 29, MS_U32)
#define MDRV_LDM_IOC_OLED_SET_CRP_ENABLE    _IOW(MDRV_LDM_IOC_MAGIC, 30, MS_U32)
#define MDRV_LDM_IOC_OLED_GET_CRP_ENABLE    _IOWR(MDRV_LDM_IOC_MAGIC, 31, MS_U32)
#define MDRV_LDM_IOC_OLED_ENABLE_CASE       _IOW(MDRV_LDM_IOC_MAGIC, 32, MS_U32)
#define MDRV_LDM_IOC_PRINT_3824_REG         _IOW(MDRV_LDM_IOC_MAGIC, 33, MS_U32)
#define MDRV_LDM_IOC_VR_INIT                _IOW(MDRV_LDM_IOC_MAGIC, 34, MS_U32)
#define MDRV_LDM_IOC_LED_PWM_TEST           _IOW(MDRV_LDM_IOC_MAGIC, 35, MS_U32)
#define MDRV_LDM_IOC_SET_COMPENSATION_EN    _IOW(MDRV_LDM_IOC_MAGIC, 36, MS_U32)
#define MDRV_LDM_IOC_SET_ENERGY_SAVING_EN   _IOW(MDRV_LDM_IOC_MAGIC, 37, MS_U32)
#define MDRV_LDM_IOC_SET_VCOM_EN            _IOW(MDRV_LDM_IOC_MAGIC, 38, MS_U32)

#define MDRV_LDM_IOC_MAX_NR                 (39)


//=============================================================================
// Type and Structure Declaration
//=============================================================================

typedef enum
{
    E_LD_DATA_TYPE_LDF=0x01,
    E_LD_DATA_TYPE_LDB=0x02,
    E_LD_DATA_TYPE_SPI=0x03,
    E_LD_DATA_TYPE_COMPENSATION=0x04,
    E_LD_DATA_TYPE_MCG=0x05,
    E_LD_DATA_TYPE_3842_VDAC_PLL =0x06,
    E_LD_DATA_TYPE_3842_BDAC =0x07,
    E_LD_DATA_TYPE_3842_PLL_Phase =0x08,
    E_LD_DATA_TYPE_APE5030_SPI_DATA=0x09,
    E_LD_DATA_TYPE_MAX
}EN_LD_GET_DATA_TYPE;

typedef enum
{
    E_LD_DEBUG_LEVEL_ERROR=0x01,
    E_LD_DEBUG_LEVEL_WARNING=0x02,
    E_LD_DEBUG_LEVEL_INFO=0x04,
    E_LD_DEBUG_LEVEL_ALL=0x07,
    E_LD_DEBUG_LEVEL_MAX
}EN_LD_DEBUG_LEVEL;

typedef enum
{
    E_LD_DEMO_PATTERN_SWITCH_SINGLE_LED=0x00,
    E_LD_DEMO_PATTERN_LEFT_RIGHT_HALF=0x01,
    E_LD_DEMO_PATTERN_MARQUEE=0x02,
    E_LD_DEMO_PATTERN_LEFT_RIGHT_COLOR_SHELTER=0x03,
    E_LD_DEMO_PATTERN_FACTORY_TEST=0x04,
    E_LD_DEMO_PATTERN_CUSTOMIZE=0x05,
    E_LD_DEMO_PATTERN_LEFT_COMPEN_RIGHT_NO_COMPEN=0x06,
    E_LD_DEMO_PATTERN_LEFT_NORMAL_LD_RIGHT_NO_LD=0x07,
    E_LD_DEMO_PATTERN_LEFT_NORMAL_LD_RIGHT_LEFT_BACKLIGHT=0x08,
    E_LD_DEMO_PATTERN_MAX
}EN_LD_DEMO_PATTERN;

/// Vizio Picture mode enum from MI
typedef enum
{
    E_MTVDO_PANEL_STANDARD = 0,
    E_MTVDO_PANEL_VIVID,
    E_MTVDO_PANEL_SPORTS,
    E_MTVDO_PANEL_MOVIE,
    E_MTVDO_PANEL_GAME,
    E_MTVDO_PANEL_BRIGHT,
    E_MTVDO_PANEL_VIVID_SHOP,
    E_MTVDO_PANEL_Calibrated,
    E_MTVDO_PANEL_Calibrated_Dark,
    E_MTVDO_PANEL_PIC_MODE_MAX
}MTVDO_PanelColorPictureMode_e; 
/// Vizio Picture mode enum from MI

typedef struct __attribute__((packed))
{
    MS_U16 u16size;
    MS_U8 *u8OLED_GSR_APL;
}ST_DRV_LDM_OLED_GET_GSR_APL;


typedef struct __attribute__((packed))
{
    MS_U16 u16size;
    MS_U16 *u16OLED_GSR_GAIN;
}ST_DRV_LDM_OLED_SET_GSR_GAIN;

typedef struct __attribute__((packed))
{
    MS_U8 aCusPath[64];
    MS_U8 aCusPathU[64];
}ST_DRV_LD_CUS_PATH;

typedef struct __attribute__((packed))
{
    EN_LD_GET_DATA_TYPE enDataType;
    MS_PHY phyAddr;
}ST_DRV_LD_GET_DATA;

typedef struct __attribute__((packed))
{
    MS_BOOL bOn;
    EN_LD_DEMO_PATTERN enDemoPattern;
    MS_U16 u16LEDNum;
}ST_DRV_LD_DEMO_PATTERN;

typedef struct
{
    MS_U8 u8DCMaxType;
    MS_U8 u8LDF_W;
    MS_U8 u8LDF_H;
}ST_DRV_LD_GET_LDF_WH;

typedef struct
{
    MS_U8 *pLdfBlocks;
}ST_DRV_LD_GET_LDF_DATA;

typedef struct __attribute__((packed))
{
    MS_U64 u64pu8AnchorVal;
    MS_U16 u16AnchorCount;
    MS_U8 u8Index;
}ST_LDM_UCD_CURVE;

typedef struct __attribute__((packed))
{
    MS_BOOL bGLL;
    MS_BOOL bMEMC;
    MS_BOOL bPureCinama;
    MS_BOOL bCAR;
    MS_BOOL bHDR;
    MS_U8 u8InputFrameRate;
    MTVDO_PanelColorPictureMode_e enPictureMode;
}ST_LDM_SET_MEMU_INFO;

typedef struct __attribute__((packed))
{
    MS_BOOL bOnOff;
    MS_U32 u32LedZones;
    MS_U16 u16LedArray[1024];
}ST_DRV_LD_LED_PWM_TEST;

typedef enum
{
    E_LD_STATUS_SUCCESS = 0,
    E_LD_STATUS_FAIL = 1,
    E_LD_STATUS_NOT_SUPPORTED,
    E_LD_STATUS_PARAMETER_ERROR,
    E_LD_OBTAIN_MUTEX_FAIL,            ///< obtain mutex timeout when calling this function
    E_LD_OBTAIN_MMIO_FAIL,            ///< obtain mutex timeout when calling this function
} EN_LD_RETURN;

typedef enum
{
    E_LD_SPI_DATA_16_BIT_LH = 0x00,//don't convert
    E_LD_SPI_DATA_8_BIT = 0x01,   //16-bit --> 8-bit: AB CD --> CD
    E_LD_SPI_DATA_12_BIT = 0x02,  //16-bit --> 12-bit  etc 4 bytes: aa bc de fg --> aa bd ef
    E_LD_SPI_DATA_12_BIT_HL = 0x03,
    E_LD_SPI_DATA_12_BIT_LH = 0x04,
    E_LD_SPI_DATA_16_BIT_HL = 0x05,  //16-bit --> 16-bit  AB CD --> CD AB
    E_LD_SPI_DATA_CUS_BIT = 0x06, //customer format
    E_LD_SPI_DATA_MAX
}EN_LD_SPI_DATA_BITS;

typedef enum
{
    E_LD_PROTECT_IS_OFF    = 0x00,
    E_LD_PROTECT_IS_ON     = 1<<0,
    E_LD_PROTECT_RESET_CNT = 1<<1,
    E_LD_PROTECT__MAX
}EN_LD_PROTECT_BITS;

typedef struct
{
    MS_U16 u16PanelWidth;
    MS_U16 u16PanelHeight;
    MS_U16 u16PackLength;
    MS_PHY u32BaseAddr;
}ST_DRV_LD_INFO;

//=============================================================================
// Variable
//=============================================================================

extern EN_LD_DEBUG_LEVEL enDbgLevel;


//=============================================================================
// Debug Macros
//=============================================================================


#define CHECK_POINTER_I(ptr)   \
    if((NULL == ptr) || ((void*)((size_t)-1) == ptr))  \
    {   \
        printk("error! %s:%d, parametre error Pointer is null \n", __FUNCTION__, __LINE__); \
        return -1;    \
    }

#define CHECK_POINTER_V(ptr)   \
    if((NULL == ptr) || ((void*)((size_t)-1) == ptr))  \
    {   \
        printk("error! %s:%d, parametre error Pointer is null \n", __FUNCTION__, __LINE__); \
        return;    \
    }

#define LD_ERROR(msg...)\
    do{\
        if(enDbgLevel >= E_LD_DEBUG_LEVEL_ERROR) \
        { \
            printk(KERN_ERR "\033[0;31m[LDM ERROR] %s:%d: \033[0m",__FUNCTION__,__LINE__);\
            printk(KERN_ERR msg);\
        } \
    }while(0)

#define LD_INFO(msg...) \
    do{\
        if(enDbgLevel >= E_LD_DEBUG_LEVEL_INFO) \
        { \
            printk(KERN_INFO "\033[0;33m[LDM INFO] %s:%d: \033[0m",__FUNCTION__,__LINE__);\
            printk(KERN_INFO msg);\
        } \
    }while(0)

#define LD_WARN(msg...)\
    do{\
        if(enDbgLevel >= E_LD_DEBUG_LEVEL_WARNING) \
        { \
            printk(KERN_WARNING "\033[0;34m[LDM WARNING] %s:%d: \033[0m",__FUNCTION__,__LINE__);\
            printk(KERN_WARNING msg);\
        } \
    }while(0)


#define MIN(a,b)            (((a) < (b)) ? (a) : (b))
#define MAX(a,b)            (((a) > (b)) ? (a) : (b))
#define minmax(v,a,b)       (((v)<(a))? (a) : ((v)>(b)) ? (b) : (v))
#define diff(a, b)  (((a) > (b)) ? ((a) - (b)) : ((b) - (a)))
#define Posdiff(a,b)    (((a) > (b)) ? ((a) - (b)) : 0)



typedef struct
{
    MS_BOOL (*fpMDrv_LD_ProcessIRQ)(ktime_t ktime_ldm_sys_current);
    void (*fpMDrv_LD_CScontrol_ProcessIRQ)(void);
    MS_S8 (*fpMDrv_LD_InitLED_Device)(void);
    MS_S8 (*fpMDrv_LD_Init)(MS_PHY mmapaddr);
    MS_S8 (*fpMDrv_LD_Setup)(void);
    void (*fpMDrv_LD_Enable)(MS_BOOL bOn, MS_U8 u8Luma);
    void (*fpMDrv_LD_CleanupModule)(void);
//#if UCD_EN  
#if (defined(CONFIG_MSTAR_M7322)||defined(CONFIG_MSTAR_M7221))
    void (*fpMDrv_Ucd_SetEnable)(BOOL en);
    MS_S8 (*fpMDrv_Ucd_SetCurve)(MS_U8 u8CurveIndex,MS_U8 *pu8AnchorVal,MS_U16 u16AnchorCount);
#endif
    void (*fpMDrv_LD_Suspend)(void);
    void (*fpMDrv_LD_Resume)(void);
    void (*fpMDrv_LD_SetGlobalStrength)(MS_U8 u8Strength);
    void (*fpMDrv_LD_SetLocalStrength)(MS_U8 u8Strength);
    MS_PHY (*fpMDrv_LD_GetDataAddr)(EN_LD_GET_DATA_TYPE type);
    void (*fpMDrv_LD_SetDemoPattern)(MS_U8 u8Pattern, MS_BOOL bOn, MS_U16 u16LEDNum);
    void (*fpMDrv_LD_DumpDRAM)(EN_LD_GET_DATA_TYPE type);
    void (*fpMDrv_LD_SetLdLevel)(MS_U8 u8Level);
    void (*fpMDrv_LD_SetRtpmLdDeviceInit)(void);
    U8 (*fpMHal_LD_GetLDFBacklightWidth)(void);
    U16 (*fpMHal_LD_GetLDFBacklightHeight)(void);
    BOOL (*fpMHal_LD_GetLDFWriteDCMaxOFEn)(void);
    BOOL (*fpMHal_LD_GetLDFWriteDCMaxEn)(void);
    BOOL (*fpMHal_LD_Get_LDF_LDFtenBitEn)(void);
    void (*fpMDrv_LD_OutputLDFFrameStatistics)(MS_U8* LdfBlocks);
    void (*fpMDrv_LD_SetLdDbgLevel)(MS_U8 u8Level);
    void (*fpMDrv_LD_SetLD_SetgbOledEn)(MS_U8 u8En);
    void (*fpMDrv_LD_SetLD_SetVRInit)(void);
//#if OLED_EN
#if (defined(CONFIG_MSTAR_M7642)|| defined(CONFIG_MSTAR_MT5889))
    U8 (*fpMHal_OLED_Get_MCG_Height)(void);
    U8 (*fpMHal_OLED_Get_MCG_Width)(void);
    void (*fpMDrv_OLED_Set_LGE_GSR_En)(MS_U8 u8En);
    void (*fpMDrv_OLED_Set_LGE_GSR_GAIN)(ST_DRV_LDM_OLED_SET_GSR_GAIN *GSRGAIN);
    void (*fpMDrv_OLED_Get_LGE_GSR_APL)(ST_DRV_LDM_OLED_GET_GSR_APL *GSRAPL);
    MS_U8 (*fpMDrv_OLED_Get_LGE_GSR_En)(void);
    void (*fpMDrv_OLED_Set_LSP_En)(MS_U8 u8en);
    MS_U8 (*fpMDrv_OLED_Get_LSP_En)(void);
    void (*fpMDrv_OLED_Set_GSP_En)(MS_U8 u8en);
    MS_U8 (*fpMDrv_OLED_Get_GSP_En)(void);
    void (*fpMDrv_OLED_Set_HBP_En)(MS_U8 u8en);
    MS_U8 (*fpMDrv_OLED_Get_HBP_En)(void);
    void (*fpMDrv_OLED_Set_CRP_En)(MS_U8 u8en);
    MS_U8 (*fpMDrv_OLED_Get_CRP_En)(void);
#endif
#if AS3824_NT50585
    MS_U8 (*fpMDrv_LD_Print_3824_REG)(MS_U8 AS3824_ID);
    void (*fpMDrv_LD_LedPwmTest)(ST_DRV_LD_LED_PWM_TEST *pstLedPwmTest);
#endif
    void (*fpMDrv_LD_Set_Compensation_En)(MS_U8 u8en);
    void (*fpMDrv_LD_Set_EnergySaving_En)(MS_BOOL bEn);
    void (*fpMDrv_LD_Set_VCOM_En)(MS_BOOL bEn);
} ST_KDRV_LD_ALGO_INTERFACE ;

#endif //_MDRV_LDM_IO_H
