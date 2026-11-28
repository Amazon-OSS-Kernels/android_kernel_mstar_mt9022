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

#ifndef __USB_PLATFORM_H
#define __USB_PLATFORM_H

//---- 1. change override to hs_txser_en condition (DM always keep high issue)
//	#define ENABLE_HS_DM_KEEP_HIGH_ECO

//---- 2. fix pv2mi bridge mis-behavior
#if 1	/* Every Mstar chip should appley it */
	#define ENABLE_PV2MI_BRIDGE_ECO
#endif

//---- 3. 240's phase as 120's clock
#if 1	/* Every Mstar chip should appley it */
	/* bit<3> for 240's phase as 120's clock set 1, bit<4> for 240Mhz in mac 0 for faraday 1 for etron */
	#define ENABLE_UTMI_240_AS_120_PHASE_ECO
	//#define UTMI_240_AS_120_PHASE_ECO_INV
#endif

//---- 4. change to 55 interface
#if 1	/* Every Mstar chip should appley it */
	#define ENABLE_UTMI_55_INTERFACE
#endif

//---- 5. enabe PVCI i_miwcplt wait for mi2uh_last_done_z
#if 1	/* Every Mstar New chip should appley it */
#define _USB_MIU_WRITE_WAIT_LAST_DONE_Z_PATCH 1
#endif

//---- 7. enable XHCI PD override
//#if (ENABLE_MAXIM)
#define XHCI_ENABLE_PD_OVERRIDE
//#endif

//------ UTMI disconnect level parameters ---------------------------------
// 0x00: 550mv, 0x20: 575, 0x40: 600, 0x60: 625
#define UTMI_DISCON_LEVEL_2A	(0x60 | 0x02)

//------ UTMI eye diagram parameters ---------------------------------
#if 0
	// for 40nm
	#define UTMI_EYE_SETTING_2C	(0x98)
	#define UTMI_EYE_SETTING_2D	(0x02)
	#define UTMI_EYE_SETTING_2E	(0x10)
	#define UTMI_EYE_SETTING_2F	(0x01)
	#define UTMI_ALL_EYE_SETTING	(0x01100298)
#elif 0
	// for 40nm after Agate, use 55nm setting7
	#define UTMI_EYE_SETTING_2C	(0x90)
	#define UTMI_EYE_SETTING_2D	(0x03)
	#define UTMI_EYE_SETTING_2E	(0x30)
	#define UTMI_EYE_SETTING_2F	(0x81)
	#define UTMI_ALL_EYE_SETTING	(0x81300390)
#elif 0
	// for 40nm after Agate, use 55nm setting6
	#define UTMI_EYE_SETTING_2C	(0x10)
	#define UTMI_EYE_SETTING_2D	(0x03)
	#define UTMI_EYE_SETTING_2E	(0x30)
	#define UTMI_EYE_SETTING_2F	(0x81)
	#define UTMI_ALL_EYE_SETTING	(0x81300310)
#elif 0
	// for 40nm after Agate, use 55nm setting5
	#define UTMI_EYE_SETTING_2C	(0x90)
	#define UTMI_EYE_SETTING_2D	(0x02)
	#define UTMI_EYE_SETTING_2E	(0x30)
	#define UTMI_EYE_SETTING_2F	(0x81)
	#define UTMI_ALL_EYE_SETTING	(0x81300290)
#elif 0
	// for 40nm after Agate, use 55nm setting4
	#define UTMI_EYE_SETTING_2C	(0x90)
	#define UTMI_EYE_SETTING_2D	(0x03)
	#define UTMI_EYE_SETTING_2E	(0x00)
	#define UTMI_EYE_SETTING_2F	(0x81)
	#define UTMI_ALL_EYE_SETTING	(0x81000390)
#elif 0
	// for 40nm after Agate, use 55nm setting3
	#define UTMI_EYE_SETTING_2C	(0x10)
	#define UTMI_EYE_SETTING_2D	(0x03)
	#define UTMI_EYE_SETTING_2E	(0x00)
	#define UTMI_EYE_SETTING_2F	(0x81)
	#define UTMI_ALL_EYE_SETTING	(0x81000310)
#elif 0
	// for 40nm after Agate, use 55nm setting2
	#define UTMI_EYE_SETTING_2C	(0x90)
	#define UTMI_EYE_SETTING_2D	(0x02)
	#define UTMI_EYE_SETTING_2E	(0x00)
	#define UTMI_EYE_SETTING_2F	(0x81)
	#define UTMI_ALL_EYE_SETTING	(0x81000290)
#else
	// for 40nm after Agate, use 55nm setting1, the default
	#define UTMI_EYE_SETTING_2C	(0x10)
	#define UTMI_EYE_SETTING_2D	(0x02)
	#define UTMI_EYE_SETTING_2E	(0x00)
	#define UTMI_EYE_SETTING_2F	(0x81)
	#define UTMI_ALL_EYE_SETTING	(0x81000210)
#endif

#if defined(__arm__)
	#define KSEG02KSEG1(addr)	MsOS_PA2KSEG1(MsOS_VA2PA((u32)addr))
	#define KSEG12KSEG0(addr)	MsOS_PA2KSEG0(MsOS_VA2PA((u32)addr))
#else
	#define KSEG02KSEG1(addr)	((void *)((u32)(addr)|0x20000000))  //cached -> unchched
	#define KSEG12KSEG0(addr)	((void *)((u32)(addr)&~0x20000000)) //unchched -> cached
#endif

#define ENABLE_USB_NEW_MIU_SEL	1
#define USB_MIU_SEL0	0x70	/* MIU0: 2GB */
#define USB_MIU_SEL1	0xF8	/* MIU1: 2GB */
#define USB_MIU_SEL2	0xEF
#define USB_MIU_SEL3	0xEF

//#define MIU0_BUS_BASE_ADDR	CONFIG_MIU0_BUSADDR
//FIXME
#define MIU0_BUS_BASE_ADDR	0x20000000UL
#define MIU0_PHY_BASE_ADDR	0x00000000UL
//#define MIU1_BUS_BASE_ADDR	CONFIG_MIU1_BUSADDR
//FIXME
#define MIU1_BUS_BASE_ADDR	0xA0000000UL
#define MIU1_PHY_BASE_ADDR	0x80000000UL

/* RIU Base */
#if defined(__arm__)
	#define HW_BASE		0x1f200000
#elif defined(__mips__)
	#define HW_BASE		0xbf200000
#else
	#error Unknow CPU core type
#endif

#if defined(__arm__)
#define _MSTAR_PM_BASE         0x1F000000
#else
#define _MSTAR_PM_BASE         0xBF000000
#endif

#define EHCFLAG_NONE		0x0
#define EHCFLAG_DPDM_SWAP	0x1
#define EHCFLAG_XHC_COMP	0x2
#define EHCFLAG_EMI_SET 	0x4

#define XHCI_0_BASE					(HW_BASE+(0x090000 << 1))
#define XHCI_PORT0_ADDR			(XHCI_0_BASE+0x0430)
#define MSTAR_U3TOP_BASE			(HW_BASE+(0x22500 << 1))
#define MSTAR_U3PHY_P0_A_BASE		(HW_BASE+(0x22100 << 1))
#define MSTAR_U3PHY_P0_D_BASE	(HW_BASE+(0x11C00 << 1))

/* struct xhc_comp */
#define XHC_COMP_NONE			{0}
#define XHC_COMP_PORT0		{0, XHCI_PORT0_ADDR, MSTAR_U3TOP_BASE, MSTAR_U3PHY_P0_A_BASE, MSTAR_U3PHY_P0_D_BASE}

/* Register base mapping */
/* Port0 */
#define MSTAR_UTMI_BASE	(HW_BASE+(0x3A80 << 1))
#define MSTAR_USBC_BASE	(HW_BASE+(0x0700 << 1))
#define MSTAR_UHC_BASE		(HW_BASE+(0x2400 << 1))
#define MSTAR_INIT_FLAG	EHCFLAG_NONE
#define MSTAR_COMP0		XHC_COMP_NONE

/* Port1 */
#define MSTAR_UTMI1_BASE	(HW_BASE+(0x3A00 << 1))
#define MSTAR_USBC1_BASE	(HW_BASE+(0x0780 << 1))
#define MSTAR_UHC1_BASE	(HW_BASE+(0x0D00 << 1))
#define MSTAR_INIT1_FLAG	EHCFLAG_NONE
#define MSTAR_COMP1		XHC_COMP_NONE

/* Port2 */
#define MSTAR_UTMI2_BASE	(HW_BASE+(0x3900 << 1))
#define MSTAR_USBC2_BASE	(HW_BASE+(0x13800 << 1))
#define MSTAR_UHC2_BASE	(HW_BASE+(0x13900 << 1))
#define MSTAR_INIT2_FLAG	EHCFLAG_NONE
#define MSTAR_COMP2		XHC_COMP_NONE

/* Port3 */
#define MSTAR_UTMI3_BASE	(HW_BASE+(0x22080 << 1))
#define MSTAR_USBC3_BASE	(HW_BASE+(0x13880 << 1))
#define MSTAR_UHC3_BASE	(HW_BASE+(0x22600 << 1))
#define MSTAR_INIT3_FLAG	EHCFLAG_NONE
#define MSTAR_COMP3		XHC_COMP_NONE

/* Port4 */
#define MSTAR_UTMI4_BASE	(HW_BASE+(0x22300 << 1))
#define MSTAR_USBC4_BASE	(HW_BASE+(0x53200 << 1))
#define MSTAR_UHC4_BASE	(HW_BASE+(0x53000 << 1))
#define MSTAR_INIT4_FLAG	EHCFLAG_XHC_COMP
#define MSTAR_COMP4		XHC_COMP_PORT0

#define ENABLE_EHCI_0
#define ENABLE_EHCI_1
#define ENABLE_EHCI_2
#define ENABLE_EHCI_3
#define ENABLE_EHCI_4

#endif
