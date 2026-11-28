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
// @file   mdrv_ldm_sys.c
// @brief  LDM KMD Driver Interface
// @author MStar Semiconductor Inc.
//////////////////////////////////////////////////////////////////////////////////////////////////

//=============================================================================
// Include Files
//=============================================================================
#include <linux/types.h>
#include <linux/fs.h>
#include <linux/module.h>
#include <asm/io.h>
#include <asm/string.h>
#include <linux/cdev.h>
#include <linux/interrupt.h>
#include <linux/platform_device.h>
#include <linux/version.h>
#include <linux/ktime.h>
#include "mdrv_mstypes.h"
#include "chip_int.h"
#include "mst_devid.h"
#include <linux/debugfs.h>
#include <linux/err.h>
#include "mdrv_ldm_interrupt.h"
#include "mdrv_ldm_sys.h"
#include "mdrv_ldm_stdlib.h"
#include "mdrv_ldm_config_file.h"
#include <linux/slab.h>
#if LINUX_VERSION_CODE >= KERNEL_VERSION(4,19,0)
#include <linux/uaccess.h>
#include <linux/of.h>
#else
#include <asm/uaccess.h>
#endif
//#include "drvSYS.h"
//=============================================================================
// Macros
//=============================================================================

#define     MDRV_LDM_DEVICE_COUNT           1
//#define     MDRV_LDM_NAME                   "LDM"



//-------------------------------------------------------------------------------------------------
// declaration
//-------------------------------------------------------------------------------------------------


//--------------------------------------------------------------------------------------------------
// IOCtrl functions declaration
//--------------------------------------------------------------------------------------------------
static int          _mod_ld_open (struct inode *inode, struct file *filp);
static int          _mod_ld_release(struct inode *inode, struct file *filp);
//static ssize_t      _mod_ld_read(struct file *filp, char __user *buf, size_t count, loff_t *f_pos);
//static ssize_t      _mod_ld_write(struct file *filp, const char __user *buf, size_t count, loff_t *f_pos);

#if defined(CONFIG_COMPAT)
static long Compat_mod_ld_ioctl(struct file *filp, unsigned int cmd, unsigned long arg);
#endif


#if LINUX_VERSION_CODE >= KERNEL_VERSION(2,6,36)
static long                 _mod_ld_ioctl(struct file *filp, unsigned int cmd, unsigned long arg);
#else
static int                  _mod_ld_ioctl(struct inode *inode, struct file *filp, unsigned int cmd, unsigned long arg);
#endif
static void platform_device_test_release(struct device *dev);

static void platform_device_test_release(struct device *dev)
{
}
//=============================================================================
// Local Variables: Device handler
//=============================================================================
MS_BOOL gbLdInit = FALSE;
static MS_U8 u8IrqCounter = 0;

static struct class *mld_class;

static ST_KDRV_LD_ALGO_INTERFACE _stLDAlgoInterface = {NULL, };

EN_LD_DEBUG_LEVEL enDbgLevel = E_LD_DEBUG_LEVEL_INFO;//E_LD_DEBUG_LEVEL_ERROR;//EN_DEBUG_LEVEL_ALL;

ST_DRV_LD_CUS_PATH stCusPath;

typedef struct
{
    int s32Major;
    int s32Minor;
    int refCnt;
    int refIndex;
    struct cdev cdev;
    struct file_operations fops;
}ST_LDM_DEV;

ST_LDM_DEV devLDM =
{
    .s32Major = MDRV_MAJOR_LDM,
    .s32Minor = MDRV_MINOR_LDM,
    .refCnt = 0,
    .refIndex =0,
    .cdev =
    {
        .kobj = {.name= MDRV_NAME_LDM, },
        .owner = THIS_MODULE,
    },
    .fops =
    {
        .open =                     _mod_ld_open,
        .release =                  _mod_ld_release,
        .unlocked_ioctl =           _mod_ld_ioctl,
#ifdef CONFIG_COMPAT
        .compat_ioctl =                 Compat_mod_ld_ioctl,
#endif
    }
};

static struct platform_device ldm_dev = {
    .name       = "Mstar-localdimming-system",
    .id     = 0,
    .dev={
        .release=platform_device_test_release,
    },
};

//static struct platform_device *ldm_devices[] __initdata = {
//  &ldm_dev,
//};


//=============================================================================
// Local Function Prototypes
//=============================================================================
MS_S8 _KDrv_LDAlgo_LD_Init(MS_PHY mmapaddr)
{
    MS_S8 err = 0;
    err = _stLDAlgoInterface.fpMDrv_LD_Init(mmapaddr);
    return err;
}

MS_S8 _KDrv_LDAlgo_LD_Setup(void)
{
    MS_S8 err = 0;
    err = _stLDAlgoInterface.fpMDrv_LD_Setup();
    return err;
}

void _KDrv_LDAlgo_Enable(MS_BOOL bOn, MS_U8 u8Luma)
{   
    _stLDAlgoInterface.fpMDrv_LD_Enable(bOn, u8Luma);
    return;
}

void _KDrv_LDAlgo_CleanupModule(void)
{
    _stLDAlgoInterface.fpMDrv_LD_CleanupModule();
    return;
}

//#if UCD_EN
#if (defined(CONFIG_MSTAR_M7322)||defined(CONFIG_MSTAR_M7221))
void _KDrv_LDAlgo_Ucd_SetEnable(BOOL en)
{
    _stLDAlgoInterface.fpMDrv_Ucd_SetEnable(en);
    return;
}

MS_S8 _KDrv_LDAlgo_Ucd_SetCurve(MS_U8 u8CurveIndex,MS_U8 *pu8AnchorVal,MS_U16 u16AnchorCount)
{
    MS_S8 err = 0;
    err = _stLDAlgoInterface.fpMDrv_Ucd_SetCurve(u8CurveIndex, pu8AnchorVal, u16AnchorCount);
    return err;
}
#endif
void _KDrv_LDAlgo_LD_Suspend(void)
{
    _stLDAlgoInterface.fpMDrv_LD_Suspend();
    return;
}

void _KDrv_LDAlgo_LD_Resume(void)
{
    _stLDAlgoInterface.fpMDrv_LD_Resume();
    return;
}

void _KDrv_LDAlgo_LD_SetGlobalStrength(MS_U8 u8Strength)
{
    _stLDAlgoInterface.fpMDrv_LD_SetGlobalStrength(u8Strength);
    return;
}

void _KDrv_LDAlgo_LD_SetLocalStrength(MS_U8 u8Strength)
{
    _stLDAlgoInterface.fpMDrv_LD_SetLocalStrength(u8Strength);
    return;
}

MS_PHY _KDrv_LDAlgo_LD_GetDataAddr(EN_LD_GET_DATA_TYPE type)
{
    MS_PHY phyAddr = 0;
    phyAddr = _stLDAlgoInterface.fpMDrv_LD_GetDataAddr(type);
    return phyAddr;
}

void _KDrv_LDAlgo_LD_SetDemoPattern(MS_U8 u8Pattern, MS_BOOL bOn, MS_U16 u16LEDNum)
{
    _stLDAlgoInterface.fpMDrv_LD_SetDemoPattern(u8Pattern, bOn, u16LEDNum);
    return;
}

void _KDrv_LDAlgo_LD_DumpDRAM(EN_LD_GET_DATA_TYPE type)
{
    _stLDAlgoInterface.fpMDrv_LD_DumpDRAM(type);
    return;
}

void _KDrv_LDAlgo_LD_SetLdLevel(MS_U8 u8Level)
{
    _stLDAlgoInterface.fpMDrv_LD_SetLdLevel(u8Level);
    return;
}

void _KDrv_LDAlgo_LD_SetRtpmLdDeviceInit(void)
{
    _stLDAlgoInterface.fpMDrv_LD_SetRtpmLdDeviceInit();
    return;
}

U8 _KDrv_LDAlgo_LD_GetLDFBacklightWidth(void)
{
    U8 u8BacklightWidth = 0;
    u8BacklightWidth = _stLDAlgoInterface.fpMHal_LD_GetLDFBacklightWidth();
    return u8BacklightWidth;
}
U16 _KDrv_LDAlgo_LD_GetLDFBacklightHeight(void)
{
    U16 u16BacklightHeight = 0;
    u16BacklightHeight = _stLDAlgoInterface.fpMHal_LD_GetLDFBacklightHeight();
    return u16BacklightHeight;
}
BOOL _KDrv_LDAlgo_LD_GetLDFWriteDCMaxOFEn(void)
{
    BOOL bDCMaxOFEn = false;
    bDCMaxOFEn = _stLDAlgoInterface.fpMHal_LD_GetLDFWriteDCMaxOFEn();
    return bDCMaxOFEn;
}
BOOL _KDrv_LDAlgo_LD_GetLDFWriteDCMaxEn(void)
{
    BOOL bDCMaxEn = false;
    bDCMaxEn = _stLDAlgoInterface.fpMHal_LD_GetLDFWriteDCMaxEn();
    return bDCMaxEn;
}
BOOL _KDrv_LDAlgo_LD_Get_LDF_LDFtenBitEn(void)
{
    BOOL bLDFtenBitEn = false;
    bLDFtenBitEn = _stLDAlgoInterface.fpMHal_LD_Get_LDF_LDFtenBitEn();
    return bLDFtenBitEn;
}
void _KDrv_LDAlgo_LD_OutputLDFFrameStatistics(MS_U8* LdfBlocks)
{
    _stLDAlgoInterface.fpMDrv_LD_OutputLDFFrameStatistics(LdfBlocks);
    return;
}

void _KDrv_LDAlgo_LD_SetLdDbgLevel(MS_U8 u8Level)
{
    _stLDAlgoInterface.fpMDrv_LD_SetLdDbgLevel(u8Level);
    return;
}
void _KDrv_LDAlgo_LD_SetgbOledEn(MS_U8 u8En)
{
    _stLDAlgoInterface.fpMDrv_LD_SetLD_SetgbOledEn(u8En);
    return;
}

void _KDrv_LDAlgo_LD_SetVRInit(void)
{
    _stLDAlgoInterface.fpMDrv_LD_SetLD_SetVRInit();
    return;
}

#if (defined(CONFIG_MSTAR_M7642)|| defined(CONFIG_MSTAR_MT5889))

void _KDrv_LDAlgo_OLED_Set_LGE_GSR_En(MS_U8 u8En)
{
    _stLDAlgoInterface.fpMDrv_OLED_Set_LGE_GSR_En(u8En);
    return;
}

U8 _KDrv_LDAlgo_MHal_OLED_Get_MCG_Height(void)
{
    U8 u8MCG_Height = 0;
    u8MCG_Height = _stLDAlgoInterface.fpMHal_OLED_Get_MCG_Height();
    return u8MCG_Height;
}

U8 _KDrv_LDAlgo_MHal_OLED_Get_MCG_Width(void)
{
    U8 u8MCG_Width = 0;
    u8MCG_Width = _stLDAlgoInterface.fpMHal_OLED_Get_MCG_Width();
    return u8MCG_Width;
}

void _KDrv_LDAlgo_OLED_Set_LGE_GSR_GAIN(ST_DRV_LDM_OLED_SET_GSR_GAIN *GSRGAIN)
{
    _stLDAlgoInterface.fpMDrv_OLED_Set_LGE_GSR_GAIN(GSRGAIN);
    return;
}

void _KDrv_LDAlgo_OLED_Get_LGE_GSR_APL(ST_DRV_LDM_OLED_GET_GSR_APL *GSRAPL)
{
    _stLDAlgoInterface.fpMDrv_OLED_Get_LGE_GSR_APL(GSRAPL);
    return;
}

MS_U8 _KDrv_LDAlgo_OLED_Get_LGE_GSR_En(void)
{
    U8 u8LGE_GSR_En = 0;
    u8LGE_GSR_En = _stLDAlgoInterface.fpMDrv_OLED_Get_LGE_GSR_En();
    return u8LGE_GSR_En;
}

void _KDrv_LDAlgo_OLED_Set_LSP_En(MS_U8 u8en)
{
    _stLDAlgoInterface.fpMDrv_OLED_Set_LSP_En(u8en);
    return;
}

MS_U8 _KDrv_LDAlgo_OLED_Get_LSP_En(void)
{
    U8 u8LSP_En = 0;
    u8LSP_En = _stLDAlgoInterface.fpMDrv_OLED_Get_LSP_En();
    return u8LSP_En;
}

void _KDrv_LDAlgo_OLED_Set_GSP_En(MS_U8 u8en)
{
    _stLDAlgoInterface.fpMDrv_OLED_Set_GSP_En(u8en);
    return;
}

MS_U8 _KDrv_LDAlgo_OLED_Get_GSP_En(void)
{
    U8 u8GSP_En = 0;
    u8GSP_En = _stLDAlgoInterface.fpMDrv_OLED_Get_GSP_En();
    return u8GSP_En;
}

void _KDrv_LDAlgo_OLED_Set_HBP_En(MS_U8 u8en)
{
    _stLDAlgoInterface.fpMDrv_OLED_Set_HBP_En(u8en);
    return;
}

MS_U8 _KDrv_LDAlgo_OLED_Get_HBP_En(void)
{
    U8 u8HBP_En = 0;
    u8HBP_En = _stLDAlgoInterface.fpMDrv_OLED_Get_HBP_En();
    return u8HBP_En;
}

void _KDrv_LDAlgo_OLED_Set_CRP_En(MS_U8 u8en)
{
    _stLDAlgoInterface.fpMDrv_OLED_Set_CRP_En(u8en);
    return;
}

MS_U8 _KDrv_LDAlgo_OLED_Get_CRP_En(void)
{
    U8 u8CRP_En = 0;
    u8CRP_En = _stLDAlgoInterface.fpMDrv_OLED_Get_CRP_En();
    return u8CRP_En;
}

#endif
#if AS3824_NT50585
MS_U8 _KDrv_LDAlgo_LD_Print_AS3824_REG(MS_U8 AS3824_ID)
{
    _stLDAlgoInterface.fpMDrv_LD_Print_3824_REG(AS3824_ID);
    return TRUE;
}

void _KDrv_LDAlgo_LD_LED_PWM_TEST(ST_DRV_LD_LED_PWM_TEST *pstLedPwmTest)
{
    _stLDAlgoInterface.fpMDrv_LD_LedPwmTest(pstLedPwmTest);
    return;
}
#endif

void _KDrv_LDAlgo_LD_Set_EnergySaving_En(MS_BOOL bEn)
{
    _stLDAlgoInterface.fpMDrv_LD_Set_EnergySaving_En(bEn);
    return;
}

void _KDrv_LDAlgo_LD_Set_VCOM_En(MS_U8 u8en)
{
    _stLDAlgoInterface.fpMDrv_LD_Set_VCOM_En(u8en);
    return;
}

void _KDrv_LDAlgo_LD_Set_Compensation_En(MS_U8 u8en)
{
    _stLDAlgoInterface.fpMDrv_LD_Set_Compensation_En(u8en);
    return;
}

MS_BOOL _KDrv_LDAlgo_ProcessIRQ(ktime_t ktime_ldm_sys_current)
{    
    if (_stLDAlgoInterface.fpMDrv_LD_ProcessIRQ == NULL)
    {
        LD_ERROR("LDAlgo Interface fpMDrv_LD_ProcessIRQ is NULL!!!\n");
        return FALSE;
    }
    
    _stLDAlgoInterface.fpMDrv_LD_ProcessIRQ(ktime_ldm_sys_current);
    return TRUE;
}
MS_BOOL _KDrv_LDAlgo_CScontrol_ProcessIRQ(void)
{
    _stLDAlgoInterface.fpMDrv_LD_CScontrol_ProcessIRQ();
    return TRUE;
}

MS_BOOL KDrv_LDAlgo_Interface(ST_KDRV_LD_ALGO_INTERFACE *pstLDAlgoInterface)
{
    if (pstLDAlgoInterface == NULL)
    {
        printk("%s: Error, pstLDAlgoInterface is NULL!\n", __func__);
        return FALSE;
    }

    memcpy(&_stLDAlgoInterface, pstLDAlgoInterface, sizeof(ST_KDRV_LD_ALGO_INTERFACE));

    return TRUE;
}

MS_BOOL KDrv_LD_RegisterLDAlgoInterface(ST_KDRV_LD_ALGO_INTERFACE *pstLDAlgoInterface)
{
    MS_BOOL bRet = FALSE;
    if (pstLDAlgoInterface == NULL)
    {
        printk(KERN_CRIT "#ERROR: LD Algo Interface is NULL!!!\n");
        return FALSE;
    }

    bRet = KDrv_LDAlgo_Interface(pstLDAlgoInterface);

    if (bRet == FALSE)
    {
        printk(KERN_CRIT "#ERROR: LD Algo Interface is not correct!!!\n");
    }

    return bRet;
}

//=============================================================================
// Extern Function Prototypes
//=============================================================================
MS_BOOL __attribute__((weak)) MDrv_SYS_Query(U16 id);



//-------------------------------------------------------------------------------------------------
// IOCtrl Driver functions
//-------------------------------------------------------------------------------------------------


MS_U32 MDrv_LD_RegisterInterrupt(void)
{
    if(1 == u8IrqCounter)
    {
        LD_INFO("Fail to request IRQ, irq is been requsted \n");
    }

#if (defined(CONFIG_MSTAR_M7632)||defined(CONFIG_MSTAR_M7642)||\
     defined(CONFIG_MSTAR_M7332)||defined(CONFIG_MSTAR_MT5872)||\
     defined(CONFIG_MSTAR_MT5889))  
    if(0 != (request_threaded_irq(E_IRQHYPL_SC_HK_INT, NULL,MDrv_LD_IntHandler, IRQF_SHARED | IRQF_ONESHOT, "local dimming", &ldm_dev)))  //for use vop2 interrupt 
    {
        LD_ERROR("Fail to request IRQ VOP2\n");
        return EFAULT;
    }
#elif(defined(CONFIG_MSTAR_M7322))
if(0 != (request_threaded_irq(E_IRQ_DISP, NULL,MDrv_LD_IntHandler, IRQF_SHARED | IRQF_ONESHOT, "local dimming", &ldm_dev)))  //for use vop2 interrupt
{
    LD_ERROR("Fail to request IRQ VOP2\n");
    return EFAULT;
}  
#else
    if(0 != (request_irq(E_IRQ_GOP, MDrv_LD_IntHandler, IRQF_SHARED, "local dimming", &ldm_dev)))
    {
        LD_ERROR("Fail to request IRQ \n");
        return EFAULT;
    }
#endif
    //DMA down interrupt
        //402   E_FIQ_LDM_DMA_INT0  = E_FIQH_START + 8,     //FIQ24
        //  1   E_FIQ_LDM_DMA_INT1  = E_FIQH_START + 9,     //FIQ25
        if(0 != (request_threaded_irq(E_FIQ_LDM_DMA_INT0, NULL,MDrv_LD_CSHandler, IRQF_SHARED | IRQF_ONESHOT, "local dimming", &ldm_dev)))  //use DMA done
        {
            LD_ERROR("Fail to request CS IRQ \n");
            return EFAULT;
        }

    u8IrqCounter = 1;

    LD_INFO("LD_RegisterInterrupt done\n");

    return 0;
}

MS_U32 MDrv_LD_DeRegisterInterrupt(void)
{
    if(1 == u8IrqCounter)
    {
#if (defined(CONFIG_MSTAR_M7632)||defined(CONFIG_MSTAR_M7642)||\
     defined(CONFIG_MSTAR_M7332)||defined(CONFIG_MSTAR_MT5872)||\
     defined(CONFIG_MSTAR_MT5889)) 
         free_irq(E_IRQHYPL_SC_HK_INT,&ldm_dev);  //E_IRQ_DISP
#elif(defined(CONFIG_MSTAR_M7322))
        free_irq(E_IRQ_DISP,&ldm_dev);  //E_IRQ_DISP
#else
        free_irq(E_IRQ_GOP,&ldm_dev);  //E_IRQ_DISP
#endif
        u8IrqCounter = 0;
    }
    else
    {
        LD_INFO("Fail to FREE IRQ, irq is been freed \n");
    }
    
    LD_INFO("LD_DeRegisterInterrupt done\n");
    
    return 0;
}

///////////////////////////////////////////////////////////////////////////////////////////////////
//-------------------------------------------------------------------------------------------------
// IOCtrl Driver interface functions
//-------------------------------------------------------------------------------------------------
static int _mod_ld_open(struct inode *inode, struct file *filp)
{
    return 0;
}

static int _mod_ld_release(struct inode *inode, struct file *filp)
{
    return 0;
}

#if defined(CONFIG_COMPAT)
static long Compat_mod_ld_ioctl(struct file *filp, unsigned int cmd, unsigned long arg)
{
    return filp->f_op->unlocked_ioctl(filp, cmd,(unsigned long)compat_ptr(arg));
}
#endif

#if LINUX_VERSION_CODE >= KERNEL_VERSION(2,6,36)
static long _mod_ld_ioctl(struct file *filp, unsigned int cmd, unsigned long arg)
#else
static int _mod_ld_ioctl(struct inode *inode, struct file *filp, unsigned int cmd, unsigned long arg)
#endif
{
    int err = 0;
    int ret = 0;

    #if (defined(CONFIG_MSTAR_MT5889)||defined(CONFIG_MSTAR_MT5872))
        MS_BOOL bEfuse;
    #endif

    if ((MDRV_LDM_IOC_MAGIC!= _IOC_TYPE(cmd)) || (_IOC_NR(cmd)> MDRV_LDM_IOC_MAX_NR))
    {
        return -ENOTTY;
    }

    if (_IOC_DIR(cmd) & _IOC_READ)
    {
        err = !access_ok(VERIFY_WRITE, (void __user *)arg, _IOC_SIZE(cmd));
    }
    else if (_IOC_DIR(cmd) & _IOC_WRITE)
    {
        err =  !access_ok(VERIFY_READ, (void __user *)arg, _IOC_SIZE(cmd));
    }

    if (err)
    {
        return -EFAULT;
    }

    switch(cmd)
    {
        case MDRV_LDM_IOC_INIT:
        {
            #if (defined(CONFIG_MSTAR_MT5889)||defined(CONFIG_MSTAR_MT5872))
                bEfuse = MDrv_SYS_Query(0x42F); // E_SYS_QUERY_48 = 0x42F, copy from utopia drvSYS.h
                LD_ERROR("LD efuse=%d\n",bEfuse);
            #endif


            #if (defined(CONFIG_MSTAR_MT5889)||defined(CONFIG_MSTAR_MT5872))
            if (bEfuse == TRUE)
            {
            #endif            
            MS_PHY mmapaddr = 0;
            if (TRUE == gbLdInit)
            {
                LD_ERROR(" INIT again, deinit first, pls \n");
                return -1;
            }
            LD_INFO(" trace! MDrv_LD_RegisterInterrupt \n");
            if(EFAULT == MDrv_LD_RegisterInterrupt())
            {
                LD_ERROR(" Startup LDM Driver RegisterInterrupt Failed! \n");

                return -ENOMEM;
            }
            ret = copy_from_user(&mmapaddr, (MS_PHY*)arg, sizeof(mmapaddr));
            LD_INFO(" MDRV_LDM_IOC_INIT CP ret:%d \n ", ret);
            if(MDrv_LD_PrepareConfigFile(&stCusPath) == false)
            {
                LD_ERROR("MDrv_LD_PrepareConfigFile fail\n");
                return -1;
            }
            err = _KDrv_LDAlgo_LD_Init(mmapaddr);
            if(E_LD_STATUS_SUCCESS != err)
            {
                LD_ERROR(" MDrv_LD_Init FAIL err:%d \n ", err);
                return -1;
            }
            err = _KDrv_LDAlgo_LD_Setup();
            if(E_LD_STATUS_SUCCESS != err)
            {
                LD_ERROR(" MDrv_LD_Setup FAIL err:%d \n ", err);
                return -1;
            }

            #if (defined(CONFIG_MSTAR_MT5889)||defined(CONFIG_MSTAR_MT5872))
            }
            else
            {
                return -19;//return no device
            }
            #endif
            break;
        }
        case MDRV_LDM_IOC_DEINIT:
        {
            MDrv_LD_DeRegisterInterrupt();
            _KDrv_LDAlgo_CleanupModule();
            /*
                    cdev_del(&devLDM.cdev);
                    unregister_chrdev_region(MKDEV(devLDM.s32Major, devLDM.s32Minor), MDRV_LDM_DEVICE_COUNT);
                    device_destroy(mld_class, MKDEV(devLDM.s32Major, devLDM.s32Minor));
                    class_destroy(mld_class);
                    */
            gbLdInit = FALSE;
            break;
        }
//#if UCD_EN
#if (defined(CONFIG_MSTAR_M7322)||defined(CONFIG_MSTAR_M7221))
        
        case MDRV_LDM_IOC_UCD_ENABLE:
        {
            _KDrv_LDAlgo_Ucd_SetEnable(TRUE);
            LD_INFO("Enable UCD\n");
            break;
        }

        case MDRV_LDM_IOC_UCD_DISABLE:
        {
            _KDrv_LDAlgo_Ucd_SetEnable(FALSE);
            LD_INFO("Disable UCD\n");
            break;
        }
        case MDRV_LDM_IOC_UCD_CURVE:
        {
            ST_LDM_UCD_CURVE stUcdCurve;
            MS_U8 au8AnchorVal[256];
            ret = copy_from_user(&stUcdCurve, (ST_LDM_UCD_CURVE*)arg, sizeof(stUcdCurve));
            if(ret)
            {
                LD_ERROR(" copy_from_user FAIL err:%d \n", ret);
                return -1;
            }
            LD_INFO("u8Index:%d,u64pu8AnchorVal:%p,u16AnchorCount%d\n",stUcdCurve.u8Index,(void*)(size_t)stUcdCurve.u64pu8AnchorVal,stUcdCurve.u16AnchorCount);
            if(stUcdCurve.u16AnchorCount <= 256)
            {
                ret = copy_from_user(&au8AnchorVal[0], (void*)(size_t)stUcdCurve.u64pu8AnchorVal, stUcdCurve.u16AnchorCount);
                if(ret)
                {
                    LD_ERROR(" copy_from_user FAIL err:%d \n", ret);
                    return -1;
                }
                {
                    if(_KDrv_LDAlgo_Ucd_SetCurve(stUcdCurve.u8Index,au8AnchorVal,stUcdCurve.u16AnchorCount))
                    {
                        LD_ERROR(" MDrv_Ucd_SetCurve FAIL error \n");
                        return -1;
                    }
                }
            }
            else
            {
                LD_ERROR(" u16AnchorCount error:out of size\n");
                return -1;
            }
            break;
        }
#else
        case MDRV_LDM_IOC_UCD_ENABLE:
        case MDRV_LDM_IOC_UCD_DISABLE:
        case MDRV_LDM_IOC_UCD_CURVE:
        LD_ERROR("UCD not support\n");
        break;
#endif

        case MDRV_LDM_IOC_ENABLE:
        {
            //MDrv_LD_Enable(TRUE,0);
            _KDrv_LDAlgo_Enable(TRUE, 0);
            break;
        }

        case MDRV_LDM_IOC_DISABLE:
        {
            MS_U8 luma = 0;

            ret = copy_from_user(&luma, (MS_U8 *)arg, sizeof(luma));
            if((0>luma)||(255<luma))
                luma = 0xff;
            _KDrv_LDAlgo_Enable(FALSE,luma);
            break;
        }

        case MDRV_LDM_IOC_SUSPEND:
        {
            _KDrv_LDAlgo_LD_Suspend();
            break;
        }

        case MDRV_LDM_IOC_RESUME:
        {
            _KDrv_LDAlgo_LD_Resume();
            break;
        }

        case MDRV_LDM_IOC_SET_STRENGTH:
        {
            MS_U8 strength = 0;

            ret = copy_from_user(&strength, (MS_U8 *)arg, sizeof(strength));
            _KDrv_LDAlgo_LD_SetGlobalStrength(strength);
            break ;
        }

        case MDRV_LDM_IOC_GET_DATA:
        {
            ST_DRV_LD_GET_DATA stData;
            memset(&stData,0,sizeof(ST_DRV_LD_GET_DATA));
            ret = copy_from_user(&stData, (ST_DRV_LD_GET_DATA*)arg, sizeof(stData));
            stData.phyAddr = _KDrv_LDAlgo_LD_GetDataAddr(stData.enDataType);
            ret = copy_to_user( (void *)arg, &stData, sizeof(stData));
            break ;
        }

        case MDRV_LDM_IOC_DEBUG:
        {
            MS_U8 dbg = 0;

            ret = copy_from_user(&dbg, (MS_U8 *)arg, sizeof(dbg));
            LD_INFO(" dbg:%d \n", dbg);
            _KDrv_LDAlgo_LD_SetLdDbgLevel(dbg);
            enDbgLevel = dbg;
            break ;
        }

        case MDRV_LDM_IOC_OLED_ENABLE_CASE:
        {
            MS_U8 u8En = 0;            
            ret = copy_from_user(&u8En, (MS_U8 *)arg, sizeof(u8En));

            LD_INFO(" LDM_OLED_ENABLE_CASE:%d \n", u8En);
            //gbOledEn = u8En;
            _KDrv_LDAlgo_LD_SetgbOledEn(u8En);
            break ;
        }

        case MDRV_LDM_IOC_CUS_PATH:
        {
            ST_DRV_LD_CUS_PATH stPath;
            memset(&stPath,0,sizeof(ST_DRV_LD_CUS_PATH));
            memset(&stCusPath,0,sizeof(ST_DRV_LD_CUS_PATH));
            ret = copy_from_user(&stPath, (ST_DRV_LD_CUS_PATH*)arg, sizeof(stPath));
            stPath.aCusPath[sizeof(stPath.aCusPath) - 1] = '\0';
            stPath.aCusPathU[sizeof(stPath.aCusPathU) - 1] = '\0';
            LD_INFO(" path:%s, pathU:%s \n", stPath.aCusPath, stPath.aCusPathU);

            if((strlen(stPath.aCusPath) > 0) || (strlen(stPath.aCusPathU) > 0))
            {
              strncpy(stCusPath.aCusPath, stPath.aCusPath, strlen(stPath.aCusPath));
              stCusPath.aCusPath[sizeof(stCusPath.aCusPath) - 1] = '\0';
              strncpy(stCusPath.aCusPathU, stPath.aCusPathU, strlen(stPath.aCusPathU));
              stCusPath.aCusPathU[sizeof(stCusPath.aCusPathU) - 1] = '\0';
            }
            else
            {
              LD_ERROR("Copy data path error !!!!!! \n");
            }

            break ;
        }

        case MDRV_LDM_IOC_DEMO_PATTERN:
        {
            ST_DRV_LD_DEMO_PATTERN stPattern;
            ret = copy_from_user(&stPattern, (ST_DRV_LD_DEMO_PATTERN*)arg, sizeof(stPattern));
            _KDrv_LDAlgo_LD_SetDemoPattern(stPattern.enDemoPattern, stPattern.bOn, stPattern.u16LEDNum);
            break ;
        }

        case MDRV_LDM_IOC_DUMP_DRAM:
        {
            EN_LD_GET_DATA_TYPE eDataType = 0;
            ret = copy_from_user(&eDataType, (EN_LD_GET_DATA_TYPE*)arg, sizeof(eDataType));
            _KDrv_LDAlgo_LD_DumpDRAM(eDataType);
            break ;
        }

        //for SZ request Allenwill Yao sync from ldm_86_c_cn_m7221_changhong_dtmb_an_my-cus //MI direct call kernel io ctl device_dispout_ldm
        case MDRV_LDM_IOC_GET_LDF_WH:  
        {
            ST_DRV_LD_GET_LDF_WH sLdfWH;
            memset(&sLdfWH,0,sizeof(ST_DRV_LD_GET_LDF_WH));
            ret = copy_from_user(&sLdfWH, (int*)arg, sizeof(sLdfWH));
            sLdfWH.u8LDF_W = _KDrv_LDAlgo_LD_GetLDFBacklightWidth(); // get LDF width
            sLdfWH.u8LDF_H = _KDrv_LDAlgo_LD_GetLDFBacklightHeight(); // get LDF height
            if (_KDrv_LDAlgo_LD_GetLDFWriteDCMaxOFEn()) // 4 bytes : OF[15:8] OF[7:0] Max DC
            {
                sLdfWH.u8DCMaxType = 4;
            }
            else if (_KDrv_LDAlgo_LD_GetLDFWriteDCMaxEn()) // 2 bytes : Max DC
            { 
                sLdfWH.u8DCMaxType = 2;
            }
//#ifdef LDF_TEN_BIT 
#if (defined(CONFIG_MSTAR_M7622)||defined(CONFIG_MSTAR_M7632)||defined(CONFIG_MSTAR_M7642)\
    ||defined(CONFIG_MSTAR_M7221)||defined(CONFIG_MSTAR_M3822)||defined(CONFIG_MSTAR_M7332)\
    ||defined(CONFIG_MSTAR_M7322)||defined(CONFIG_MSTAR_MT5872)||defined(CONFIG_MSTAR_MT5889))
            else if (_KDrv_LDAlgo_LD_Get_LDF_LDFtenBitEn())
            {
                sLdfWH.u8DCMaxType = 10;
            }
#endif            
            LD_INFO(" DCMaxType:%x, LDF_W:%x, LDF_H:%x \n", sLdfWH.u8DCMaxType,sLdfWH.u8LDF_W, sLdfWH.u8LDF_H);
            
            ret = copy_to_user( (void *)arg, &sLdfWH, sizeof(sLdfWH));
            break ;
        }

        //for SZ request Allenwill Yao sync from ldm_86_c_cn_m7221_changhong_dtmb_an_my-cus //MI direct call kernel io ctl device_dispout_ldm
       case MDRV_LDM_IOC_GET_LDF_DATA:  
       {
            MS_U16 ldf_width = _KDrv_LDAlgo_LD_GetLDFBacklightWidth();
            MS_U16 ldf_height = _KDrv_LDAlgo_LD_GetLDFBacklightHeight();
            ST_DRV_LD_GET_LDF_DATA sLdfData;
            memset(&sLdfData,0,sizeof(ST_DRV_LD_GET_LDF_DATA));

            if (_KDrv_LDAlgo_LD_GetLDFWriteDCMaxOFEn()) // 4 bytes : OF[15:8] OF[7:0] Max DC
            {
               ldf_width *= 4;
            }
            else if (_KDrv_LDAlgo_LD_GetLDFWriteDCMaxEn()) // 2 bytes : Max DC
            {
               ldf_width *= 2;
            }
            if((ldf_width* ldf_height) <= (4*LD_MAX_BLOCK_SIZE))
            {
                sLdfData.pLdfBlocks = (MS_U8 *)kmalloc(ldf_width*ldf_height, GFP_KERNEL);
            }
            if (NULL == sLdfData.pLdfBlocks)
            {
               LD_ERROR(" Get pLdfBlocks memory Ptr fail, exit now! \n");
               return -1;
            }
            if((ldf_width* ldf_height) <= (4*LD_MAX_BLOCK_SIZE))
            {
                ret = copy_from_user(sLdfData.pLdfBlocks, (MS_U8 *)arg, ldf_width*ldf_height);
            }
            _KDrv_LDAlgo_LD_OutputLDFFrameStatistics(sLdfData.pLdfBlocks); // get LocalDimming LDF data
            if((ldf_width* ldf_height) <= (4*LD_MAX_BLOCK_SIZE))
            {
                ret = copy_to_user((void *)arg, sLdfData.pLdfBlocks, ldf_width*ldf_height);
            }
            kfree(sLdfData.pLdfBlocks); // free the kernel memory
            break ;
        }
    
        case MDRV_LDM_IOC_SET_LOCALSTRENGTH:
        {
            MS_U8 strength = 0;

            ret = copy_from_user(&strength, (MS_U8 *)arg, sizeof(strength));
            _KDrv_LDAlgo_LD_SetLocalStrength(strength);
            break ;
        }

        case MDRV_LDM_IOC_SET_LD_LEVEL:
        {
            MS_U8 Level= 0;

            ret = copy_from_user(&Level, (MS_U8 *)arg, sizeof(Level));
            _KDrv_LDAlgo_LD_SetLdLevel(Level);
            break ;
        }

        case MDRV_LDM_IOC_SET_RTPM_LD_DEVICE_INIT:
        {
            _KDrv_LDAlgo_LD_SetRtpmLdDeviceInit();
            break ;
        }
        
//#if OLED_EN
#if (defined(CONFIG_MSTAR_M7642)|| defined(CONFIG_MSTAR_MT5889))

        case MDRV_LDM_IOC_OLED_SET_GSR_ENABLE:
        {
            MS_U8 u8En;
            memset(&u8En, 0, sizeof(MS_U8));
            ret = copy_from_user(&u8En, (MS_U8 *)arg, sizeof(u8En));
            _KDrv_LDAlgo_OLED_Set_LGE_GSR_En(u8En);
            printk("Set GSR en : %d\n",u8En);

            break;
        }
        case MDRV_LDM_IOC_OLED_SET_GSR_GAIN:
        {
            ST_DRV_LDM_OLED_SET_GSR_GAIN *sGSRGAIN;

            MS_U8 u8LDFHeight, u8LDFWidth;
            u8LDFHeight = Posdiff(_KDrv_LDAlgo_MHal_OLED_Get_MCG_Height(), 1);
            u8LDFWidth = Posdiff(_KDrv_LDAlgo_MHal_OLED_Get_MCG_Width(), 1);

            sGSRGAIN = (ST_DRV_LDM_OLED_SET_GSR_GAIN *)kmalloc(sizeof(ST_DRV_LDM_OLED_SET_GSR_GAIN), GFP_KERNEL);

            if (NULL == sGSRGAIN)
            {
               LD_ERROR(" Get u16OLED_GSR_GAIN memory Ptr fail, exit now! \n");
               return -1;
            }
            sGSRGAIN->u16OLED_GSR_GAIN = (MS_U16 *)kmalloc(u8LDFWidth * u8LDFHeight * sizeof(MS_U16), GFP_KERNEL);

            if (sGSRGAIN->u16OLED_GSR_GAIN == NULL)
            {
                kfree(sGSRGAIN);
                return -1;
            }


            ret = copy_from_user(sGSRGAIN, (ST_DRV_LDM_OLED_SET_GSR_GAIN*) arg, sizeof(ST_DRV_LDM_OLED_SET_GSR_GAIN));

            printk("size: %d\n",sGSRGAIN->u16size);
            MS_U16 i;

            _KDrv_LDAlgo_OLED_Set_LGE_GSR_GAIN(sGSRGAIN);

            //ret = copy_to_user((ST_DRV_LDM_OLED_SET_GSR_GAIN *)arg, sGSRGAIN, sizeof(ST_DRV_LDM_OLED_SET_GSR_GAIN));

            if (sGSRGAIN != NULL)
            {
                //kfree(sGSRGAIN->u16OLED_GSR_GAIN);
                kfree(sGSRGAIN);
            }

            break ;


        }
        case MDRV_LDM_IOC_OLED_GET_GSR_APL:
        {
            ST_DRV_LDM_OLED_GET_GSR_APL *sGSRAPL;

            MS_U8 u8LDFHeight, u8LDFWidth;
            u8LDFHeight = Posdiff(_KDrv_LDAlgo_MHal_OLED_Get_MCG_Height(), 1);
            u8LDFWidth = Posdiff(_KDrv_LDAlgo_MHal_OLED_Get_MCG_Width(), 1);

            sGSRAPL = (ST_DRV_LDM_OLED_GET_GSR_APL *)kmalloc(sizeof(ST_DRV_LDM_OLED_GET_GSR_APL), GFP_KERNEL);

            if (NULL == sGSRAPL)
            {
               LD_ERROR(" Get u16OLED_GSR_APL memory Ptr fail, exit now! \n");
               return -1;
            }
            sGSRAPL->u8OLED_GSR_APL= (MS_U8 *)kmalloc(u8LDFWidth * u8LDFHeight * sizeof(MS_U8), GFP_KERNEL);

            if (sGSRAPL->u8OLED_GSR_APL == NULL)
            {
                kfree(sGSRAPL);
                return -1;
            }


            ret = copy_from_user(sGSRAPL, (ST_DRV_LDM_OLED_GET_GSR_APL*) arg, sizeof(ST_DRV_LDM_OLED_GET_GSR_APL));

            _KDrv_LDAlgo_OLED_Get_LGE_GSR_APL(sGSRAPL);

            ret = copy_to_user((ST_DRV_LDM_OLED_GET_GSR_APL *)arg, sGSRAPL, sizeof(ST_DRV_LDM_OLED_GET_GSR_APL));
            if(sGSRAPL != NULL)
                kfree(sGSRAPL); // free the kernel memory

            break;
        }
        case MDRV_LDM_IOC_OLED_GET_GSR_ENABLE:
        {
            MS_U8 u8En;
            memset(&u8En, 0, sizeof(MS_U8));
            ret = copy_from_user(&u8En, (MS_U8 *)arg, sizeof(u8En));
            u8En = _KDrv_LDAlgo_OLED_Get_LGE_GSR_En();
            ret = copy_to_user( (void *)arg, &u8En, sizeof(u8En));
            break;
        }
        case MDRV_LDM_IOC_OLED_SET_LSP_ENABLE:
        {
            MS_U8 u8En;
            memset(&u8En, 0, sizeof(MS_U8));
            ret = copy_from_user(&u8En, (MS_U8 *)arg, sizeof(u8En));
            _KDrv_LDAlgo_OLED_Set_LSP_En(u8En);
            printk("Set LSP en : %d\n",u8En);

            break;
        }
        case MDRV_LDM_IOC_OLED_GET_LSP_ENABLE:
        {
            MS_U8 u8En;
            memset(&u8En, 0, sizeof(MS_U8));
            ret = copy_from_user(&u8En, (MS_U8 *)arg, sizeof(u8En));
            u8En = _KDrv_LDAlgo_OLED_Get_LSP_En();
            ret = copy_to_user( (void *)arg, &u8En, sizeof(u8En));
            break;
        }
        case MDRV_LDM_IOC_OLED_SET_GSP_ENABLE:
        {
            MS_U8 u8En;
            memset(&u8En, 0, sizeof(MS_U8));
            ret = copy_from_user(&u8En, (MS_U8 *)arg, sizeof(u8En));
            _KDrv_LDAlgo_OLED_Set_GSP_En(u8En);
            printk("Set GSP en : %d\n",u8En);

            break;
        }
        case MDRV_LDM_IOC_OLED_GET_GSP_ENABLE:
        {
            MS_U8 u8En;
            memset(&u8En, 0, sizeof(MS_U8));
            ret = copy_from_user(&u8En, (MS_U8 *)arg, sizeof(u8En));
            u8En = _KDrv_LDAlgo_OLED_Get_GSP_En();
            ret = copy_to_user( (void *)arg, &u8En, sizeof(u8En));
            break;
        }
        case MDRV_LDM_IOC_OLED_SET_HBP_ENABLE:
        {
            MS_U8 u8En;
            memset(&u8En, 0, sizeof(MS_U8));
            ret = copy_from_user(&u8En, (MS_U8 *)arg, sizeof(u8En));
            _KDrv_LDAlgo_OLED_Set_HBP_En(u8En);
            printk("Set HBP en : %d\n",u8En);

            break;
        }
        case MDRV_LDM_IOC_OLED_GET_HBP_ENABLE:
        {
            MS_U8 u8En;
            memset(&u8En, 0, sizeof(MS_U8));
            ret = copy_from_user(&u8En, (MS_U8 *)arg, sizeof(u8En));
            u8En = _KDrv_LDAlgo_OLED_Get_HBP_En();
            ret = copy_to_user( (void *)arg, &u8En, sizeof(u8En));
            break;
        }
        case MDRV_LDM_IOC_OLED_SET_CRP_ENABLE:
        {
            MS_U8 u8En;
            memset(&u8En, 0, sizeof(MS_U8));
            ret = copy_from_user(&u8En, (MS_U8 *)arg, sizeof(u8En));
            _KDrv_LDAlgo_OLED_Set_CRP_En(u8En);
            printk("Set CRP en : %d\n",u8En);

            break;
        }
        case MDRV_LDM_IOC_OLED_GET_CRP_ENABLE:
        {
            MS_U8 u8En;
            memset(&u8En, 0, sizeof(MS_U8));
            ret = copy_from_user(&u8En, (MS_U8 *)arg, sizeof(u8En));
            u8En = _KDrv_LDAlgo_OLED_Get_CRP_En();
            ret = copy_to_user( (void *)arg, &u8En, sizeof(u8En));
            break;
        }
#endif
#if AS3824_NT50585   // need to turn on mdrv_ldm AS3824_NT50585 define together
        case MDRV_LDM_IOC_PRINT_3824_REG:
        {
           MS_U8 AS3824_ID = 0;

           ret = copy_from_user(&AS3824_ID, (MS_U8 *)arg, sizeof(AS3824_ID));
           LD_INFO(" AS3824_ID:%d \n", (int)AS3824_ID);
           _KDrv_LDAlgo_LD_Print_AS3824_REG(AS3824_ID);
           break ; 
        }
        case MDRV_LDM_IOC_LED_PWM_TEST:
        {
            ST_DRV_LD_LED_PWM_TEST stLedPwmTest = {};
            ret = copy_from_user(&stLedPwmTest, (ST_DRV_LD_LED_PWM_TEST*)arg, sizeof(stLedPwmTest));
            _KDrv_LDAlgo_LD_LED_PWM_TEST(&stLedPwmTest);
            break;
        }
#endif
        case MDRV_LDM_IOC_VR_INIT:
        {
            _KDrv_LDAlgo_LD_SetVRInit();
            break;
        }
        case MDRV_LDM_IOC_SET_COMPENSATION_EN:
        {
            MS_U8 u8CompensationEn = 0;
            ret = copy_from_user(&u8CompensationEn, (MS_U8 *)arg, sizeof(u8CompensationEn));
            _KDrv_LDAlgo_LD_Set_Compensation_En(u8CompensationEn);
            printk("Set u8CompensationEn : %d\n", u8CompensationEn);
            break;
        }
        case MDRV_LDM_IOC_SET_ENERGY_SAVING_EN:
        {
            MS_BOOL bEnergySaving_En = FALSE;
            ret = copy_from_user(&bEnergySaving_En, (MS_BOOL *)arg, sizeof(bEnergySaving_En));
            _KDrv_LDAlgo_LD_Set_EnergySaving_En(bEnergySaving_En);
            printk("Set bEnergySaving_En : %d\n", bEnergySaving_En);
            break;
        }
        case MDRV_LDM_IOC_SET_VCOM_EN:
        {
            MS_U8 u8VcomEn = 0;
            ret = copy_from_user(&u8VcomEn, (MS_U8 *)arg, sizeof(u8VcomEn));
            _KDrv_LDAlgo_LD_Set_VCOM_En(u8VcomEn);
            printk("Set u8VcomEn : %d\n", u8VcomEn);
            break;
        }
        default:
            LD_ERROR("Unknown ioctl command %d\n", cmd);
            return -ENOTTY;
    }

    if (ret)
    {
        LD_ERROR(" ret FAIL : %d \n", ret);
        return EFAULT;
    }

    return 0;
}

static int Mstar_ld_drv_suspend(struct platform_device *dev, pm_message_t state)
{
    _KDrv_LDAlgo_LD_Suspend();

    return 0;
}
static int Mstar_ld_drv_resume(struct platform_device *dev)
{
    _KDrv_LDAlgo_LD_Resume();

    return 0;
}

static int Mstar_ld_drv_probe(struct platform_device *pdev)
{
    dev_t  dev;
    int s32Ret=0;

    LD_INFO(" trace! entrance \n");
    if( !(pdev->name) || strcmp(pdev->name,"Mstar-localdimming-system")|| pdev->id!=0)
    {
        s32Ret = -ENXIO;
        return s32Ret;
    }

    mld_class = class_create(THIS_MODULE, MDRV_NAME_LDM);
    if (IS_ERR(mld_class))
    {
        return PTR_ERR(mld_class);
    }

    if(devLDM.s32Major)
    {
        dev = MKDEV(devLDM.s32Major, devLDM.s32Minor);
        s32Ret = register_chrdev_region(dev, MDRV_LDM_DEVICE_COUNT, MDRV_NAME_LDM);
    }
    else
    {
        s32Ret = alloc_chrdev_region(&dev, devLDM.s32Minor, MDRV_LDM_DEVICE_COUNT, MDRV_NAME_LDM);
        devLDM.s32Major = MAJOR(dev);
    }

    if (0 > s32Ret)
    {
        LD_ERROR(" Unable to get major %d\n", devLDM.s32Major);
        class_destroy(mld_class);
        return s32Ret;
    }

    cdev_init(&devLDM.cdev, &devLDM.fops);
    if (0 != (s32Ret= cdev_add(&devLDM.cdev, dev, MDRV_LDM_DEVICE_COUNT)))
    {
        LD_ERROR(" Unable add a character device\n");
        unregister_chrdev_region(dev, MDRV_LDM_DEVICE_COUNT);
        class_destroy(mld_class);
        return s32Ret;
    }
    device_create(mld_class, NULL, dev, NULL, MDRV_NAME_LDM);

/*  move to LD_init
    LD_INFO(" trace! MDrv_LD_RegisterInterrupt \n");
    if(EFAULT == MDrv_LD_RegisterInterrupt())
    {
        LD_ERROR(" Startup LDM Driver Failed! %d\n", devLDM.s32Major);
        cdev_del(&devLDM.cdev);
        unregister_chrdev_region(dev, MDRV_LDM_DEVICE_COUNT);
        return -ENOMEM;
    }
*/
    if(!s32Ret)
    {
        pdev->dev.platform_data=&devLDM;
    }

    return s32Ret;
}

static int Mstar_ld_drv_remove(struct platform_device *pdev)
{
    if( !(pdev->name) || strcmp(pdev->name,"Mstar-localdimming-system") || pdev->id!=0)
    {
        return -ENXIO;
    }

    if( !(pdev->name) || strcmp(pdev->name,"Mstar-localdimming-system")
        || pdev->id!=0)
    {
        return -ENXIO;
    }

    MDrv_LD_DeRegisterInterrupt();
    _KDrv_LDAlgo_CleanupModule();

    cdev_del(&devLDM.cdev);
    unregister_chrdev_region(MKDEV(devLDM.s32Major, devLDM.s32Minor), MDRV_LDM_DEVICE_COUNT);
    device_destroy(mld_class, MKDEV(devLDM.s32Major, devLDM.s32Minor));
    class_destroy(mld_class);
    pdev->dev.platform_data=NULL;

    return 0;
}

#if defined (CONFIG_OF)
static struct of_device_id mstar_ldm_of_device_ids[] = {
         {.compatible = "mstar-localdimming-system"},
         {},
};
#endif

static struct platform_driver Mstar_ldm_driver = {
    .probe      = Mstar_ld_drv_probe,
    .remove     = Mstar_ld_drv_remove,
    .suspend    = Mstar_ld_drv_suspend,
    .resume     = Mstar_ld_drv_resume,

    .driver = {
#if defined(CONFIG_OF)
        .of_match_table = mstar_ldm_of_device_ids,
#endif
        .name   = "Mstar-localdimming-system",
        .owner  = THIS_MODULE,
    }
};

struct dentry *dLdm;
/*
#if UCD_EN
static const struct file_operations fopsUcd = {
    .read = MDrv_Ucd_ReadDebugFs,
    .write = MDrv_Ucd_WriteDebugFs
};
#endif

static const struct file_operations fopsLd = {
    .read = MDrv_Ld_ReadDebugFs,
    .write = MDrv_Ld_WriteDebugFs
};
*/

//-------------------------------------------------------------------------------------------------
// Module functions
//-------------------------------------------------------------------------------------------------
MSYSTEM_STATIC int __init mod_ld_init(void)
{
    int retval=0;

    printk("version = %s\n",LD_RELEASE_NAME);
    platform_device_register(&ldm_dev);
    //platform_add_devices(ldm_devices, ARRAY_SIZE(ldm_devices));
    retval = platform_driver_register(&Mstar_ldm_driver);


/*
    dLdm = debugfs_create_dir("ldm", NULL);
    if (!IS_ERR_OR_NULL(dLdm)) {
#if UCD_EN
        debugfs_create_file("ucd", 0644, dLdm, NULL, &fopsUcd);
#endif
        debugfs_create_file("ld", 0644, dLdm, NULL, &fopsLd);
    }
*/
    return retval;
}

MSYSTEM_STATIC void __exit mod_ld_exit(void)
{
    debugfs_remove_recursive(dLdm);
    platform_device_unregister(&ldm_dev);
    platform_driver_unregister(&Mstar_ldm_driver);
}


#if defined(CONFIG_MSTAR_MSYSTEM) || defined(CONFIG_MSTAR_MSYSTEM_MODULE)

#else//#if defined(CONFIG_MSTAR_MSYSTEM) || defined(CONFIG_MSTAR_MSYSTEM_MODULE)
module_init(mod_ld_init);
module_exit(mod_ld_exit);

MODULE_AUTHOR("MSTAR");
MODULE_DESCRIPTION("local dimming system driver");
MODULE_LICENSE("GPL");
MODULE_VERSION(LD_RELEASE_NAME);

#endif//#if defined(CONFIG_MSTAR_MSYSTEM) || defined(CONFIG_MSTAR_MSYSTEM_MODULE)

EXPORT_SYMBOL(KDrv_LD_RegisterLDAlgoInterface);

