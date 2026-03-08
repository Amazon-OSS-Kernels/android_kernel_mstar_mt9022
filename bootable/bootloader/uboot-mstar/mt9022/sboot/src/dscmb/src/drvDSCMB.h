/*
 * Copyright (c) [2020], MediaTek Inc. All rights reserved.
 *
 * This software/firmware and related documentation ("MediaTek Software") are
 * protected under relevant copyright laws.
 * The information contained herein is confidential and proprietary to
 * MediaTek Inc. and/or its licensors.
 * Except as otherwise provided in the applicable licensing terms with
 * MediaTek Inc. and/or its licensors, any reproduction, modification, use or
 * disclosure of MediaTek Software, and information contained herein, in whole
 * or in part, shall be strictly prohibited.
*/


#ifndef _DRV_DSCMB_H_
#define _DRV_DSCMB_H_

#ifdef CONFIG_MSTAR_EDISON
#define DSCMB_HAL_EDISON       1
#endif

#ifdef CONFIG_MSTAR_EIFFEL
#define DSCMB_HAL_EIFFEL       1
#endif

#ifdef CONFIG_MSTAR_NIKE
#define DSCMB_HAL_NIKE         1
#endif

#ifdef CONFIG_MSTAR_MADISON
#define DSCMB_HAL_MADISON      1
#endif

#ifdef CONFIG_MSTAR_CLIPPERS
#define DSCMB_HAL_CLIPPERS     1
#endif

#ifdef CONFIG_MSTAR_MIAMI
#define DSCMB_HAL_MIAMI        1
#endif

#ifdef CONFIG_MSTAR_MONACO
#define DSCMB_HAL_MONACO       1
#endif

#ifdef CONFIG_MSTAR_MUJI
#define DSCMB_HAL_MUJI       1
#endif

#ifdef CONFIG_MSTAR_MANHATTAN
#define DSCMB_HAL_MANHATTAN     1
#endif

#ifdef CONFIG_MSTAR_MASERATI
#define DSCMB_HAL_MASERATI      1
#endif

#ifdef CONFIG_MSTAR_CELTICS
#define DSCMB_HAL_CELTICS       1
#endif

#ifdef CONFIG_MSTAR_MACAN
#define DSCMB_HAL_MACAN        1
#endif

#ifdef CONFIG_MSTAR_MAZDA
#define DSCMB_HAL_MAZDA        1
#endif

#ifdef CONFIG_MSTAR_MUSTANG
#define DSCMB_HAL_MUSTANG        1
#endif

#ifdef CONFIG_MSTAR_MAXIM
#define DSCMB_HAL_MAXIM        1
#endif

#ifdef CONFIG_MSTAR_NADAL
#define DSCMB_HAL_NADAL        1
#endif

#ifdef CONFIG_MSTAR_NUGGET
#define DSCMB_HAL_NUGGET       1
#endif

#ifdef CONFIG_MSTAR_EINSTEIN
#define DSCMB_HAL_EINSTEIN     1
#endif

#ifdef CONFIG_MSTAR_EINSTEIN3
#define DSCMB_HAL_EINSTEIN3    1
#endif

#ifdef CONFIG_MSTAR_NAPOLI
#define DSCMB_HAL_NAPOLI       1
#endif

#ifdef CONFIG_MSTAR_MONET
#define DSCMB_HAL_MONET        1
#endif

#ifdef CONFIG_MSTAR_MOONEY
#define DSCMB_HAL_MOONEY        1
#endif

#ifdef CONFIG_MSTAR_MESSI
#define DSCMB_HAL_MESSI        1
#endif

#ifdef CONFIG_MSTAR_MUNICH
#define DSCMB_HAL_MUNICH       1
#endif

#ifdef CONFIG_MSTAR_MAXIM
#define DSCMB_HAL_MAXIM       1
#endif

#ifdef CONFIG_MSTAR_MAINZ
#define DSCMB_HAL_MAINZ        1
#endif

#ifdef CONFIG_MSTAR_MATISSE
#define DSCMB_HAL_MATISSE      1
#endif

#ifdef CONFIG_MSTAR_MARLON
#define DSCMB_HAL_MARLON       1
#endif

#ifdef CONFIG_MSTAR_M5621
#define DSCMB_HAL_M5621        1
#endif

#ifdef CONFIG_MSTAR_M7621
#define DSCMB_HAL_M7621        1
#endif

#ifdef CONFIG_MSTAR_M7221
#define DSCMB_HAL_M7221        1
#endif

#ifdef CONFIG_MSTAR_M7821
#define DSCMB_HAL_M7821        1
#endif

#ifdef CONFIG_MSTAR_M7322
#define DSCMB_HAL_M7322        1
#endif

#ifdef CONFIG_MSTAR_M7622
#define DSCMB_HAL_M7622        1
#endif

#ifdef CONFIG_MSTAR_M3822
#define DSCMB_HAL_M3822        1
#endif

#ifdef CONFIG_MSTAR_M5321
#define DSCMB_HAL_M5321        1
#endif

#ifdef CONFIG_MSTAR_M7632
#define DSCMB_HAL_M7632        1
#endif

#ifdef CONFIG_MSTAR_M7642
#define DSCMB_HAL_M7642        1
#endif

#ifdef CONFIG_MSTAR_M7332
#define DSCMB_HAL_M7332        1
#endif

#ifdef CONFIG_MTK_MT5862
#define DSCMB_HAL_MT5862        1
#endif

#ifdef CONFIG_MTK_MT5867
#define DSCMB_HAL_MT5867        1
#endif

#ifdef CONFIG_MTK_MT5889
#define DSCMB_HAL_MT5889        1
#endif

#ifdef CONFIG_MTK_MT5872
#define DSCMB_HAL_MT5872        1
#endif

#ifdef CONFIG_MTK_MT5896
#define DSCMB_HAL_MT5896        1
#endif


//=====================================================
// do NOT edit the following content.
//=====================================================
#if defined(DSCMB_HAL_EDISON) && DSCMB_HAL_EDISON
  #include "hal/edison/halDSCMB.h"
#elif defined(DSCMB_HAL_EIFFEL) && DSCMB_HAL_EIFFEL
  #include "hal/eiffel/halDSCMB.h"
#elif defined(DSCMB_HAL_NIKE) && DSCMB_HAL_NIKE
  #include "hal/nike/halDSCMB.h"
#elif defined(DSCMB_HAL_MADISON) && DSCMB_HAL_MADISON
  #include "hal/madison/halDSCMB.h"
#elif defined(DSCMB_HAL_CLIPPERS) && DSCMB_HAL_CLIPPERS
  #include "hal/clippers/halDSCMB.h"
#elif defined(DSCMB_HAL_MIAMI) && DSCMB_HAL_MIAMI
  #include "hal/miami/halDSCMB.h"
#elif defined(DSCMB_HAL_MONACO) && DSCMB_HAL_MONACO
  #include "hal/monaco/halDSCMB.h"
#elif defined(DSCMB_HAL_MUJI) && DSCMB_HAL_MUJI
  #include "hal/muji/halDSCMB.h"
#elif defined(DSCMB_HAL_CELTICS) && DSCMB_HAL_CELTICS
  #include "hal/celtics/halDSCMB.h"
#elif defined(DSCMB_HAL_NADAL) && DSCMB_HAL_NADAL
    #include "hal/nadal/halDSCMB.h"
#elif defined(DSCMB_HAL_NUGGET) && DSCMB_HAL_NUGGET
  #include "hal/nugget/halDSCMB.h"
#elif defined(DSCMB_HAL_EINSTEIN) && DSCMB_HAL_EINSTEIN
  #include "hal/einstein/halDSCMB.h"
#elif defined(DSCMB_HAL_EINSTEIN3) && DSCMB_HAL_EINSTEIN3
  #include "hal/einstein3/halDSCMB.h"
#elif defined(DSCMB_HAL_NAPOLI) && DSCMB_HAL_NAPOLI
  #include "hal/napoli/halDSCMB.h"
#elif defined(DSCMB_HAL_MONET) && DSCMB_HAL_MONET
  #include "hal/monet/halDSCMB.h"
#elif defined(DSCMB_HAL_MOONEY) && DSCMB_HAL_MOONEY
  #include "hal/mooney/halDSCMB.h"
#elif defined(DSCMB_HAL_MESSI) && DSCMB_HAL_MESSI
  #include "hal/messi/halDSCMB.h"
#elif defined(DSCMB_HAL_MUNICH) && DSCMB_HAL_MUNICH
  #include "hal/munich/halDSCMB.h"
#elif defined(DSCMB_HAL_MANHATTAN) && DSCMB_HAL_MANHATTAN
  #include "hal/manhattan/halDSCMB.h"
#elif defined(DSCMB_HAL_MASERATI) && DSCMB_HAL_MASERATI
  #include "hal/maserati/halDSCMB.h"
#elif defined(DSCMB_HAL_MACAN) && DSCMB_HAL_MACAN
  #include "hal/macan/halDSCMB.h"
#elif defined(DSCMB_HAL_MAZDA) && DSCMB_HAL_MAZDA
  #include "hal/mazda/halDSCMB.h"
#elif defined(DSCMB_HAL_MUSTANG) && DSCMB_HAL_MUSTANG
  #include "hal/mustang/halDSCMB.h"
#elif defined(DSCMB_HAL_MAXIM) && DSCMB_HAL_MAXIM
  #include "hal/maxim/halDSCMB.h"
#elif defined(DSCMB_HAL_MAINZ) && DSCMB_HAL_MAINZ
  #include "hal/mainz/halDSCMB.h"
#elif defined(DSCMB_HAL_MATISSE) && DSCMB_HAL_MATISSE
  #include "hal/matisse/halDSCMB.h"
#elif defined(DSCMB_HAL_MARLON) && DSCMB_HAL_MARLON
  #include "hal/marlon/halDSCMB.h"
#elif defined(DSCMB_HAL_M5621) && DSCMB_HAL_M5621
  #include "hal/M5621/halDSCMB.h"
#elif defined(DSCMB_HAL_M7621) && DSCMB_HAL_M7621
  #include "hal/M7621/halDSCMB.h"
#elif defined(DSCMB_HAL_M7221) && DSCMB_HAL_M7221
  #include "hal/M7221/halDSCMB.h"
#elif defined(DSCMB_HAL_M7821) && DSCMB_HAL_M7821
  #include "hal/M7821/halDSCMB.h"
#elif defined(DSCMB_HAL_M7322) && DSCMB_HAL_M7322
  #include "hal/M7322/halDSCMB.h"
#elif defined(DSCMB_HAL_M7622) && DSCMB_HAL_M7622
  #include "hal/M7622/halDSCMB.h"
#elif defined(DSCMB_HAL_M3822) && DSCMB_HAL_M3822
  #include "hal/M3822/halDSCMB.h"
#elif defined(DSCMB_HAL_M5321) && DSCMB_HAL_M5321
  #include "hal/M5321/halDSCMB.h"
#elif defined(DSCMB_HAL_M7632) && DSCMB_HAL_M7632
  #include "hal/M7632/halDSCMB.h"
#elif defined(DSCMB_HAL_M7332) && DSCMB_HAL_M7332
  #include "hal/M7332/halDSCMB.h"
#elif defined(DSCMB_HAL_M7642) && DSCMB_HAL_M7642
  #include "hal/M7642/halDSCMB.h"
#elif defined(DSCMB_HAL_MT5862) && DSCMB_HAL_MT5862
  #include "hal/MT5862/halDSCMB.h"
#elif defined(DSCMB_HAL_MT5867) && DSCMB_HAL_MT5867
  #include "hal/MT5867/halDSCMB.h"
#elif defined(DSCMB_HAL_MT5889) && DSCMB_HAL_MT5889
  #include "hal/MT5889/halDSCMB.h"
#elif defined(DSCMB_HAL_MT5872) && DSCMB_HAL_MT5872
  #include "hal/MT5872/halDSCMB.h"
#elif defined(DSCMB_HAL_MT5896) && DSCMB_HAL_MT5896
  #include "hal/MT5896/halDSCMB.h"
#else
  #error "Error! no platform selected."
#endif

void DSCMB_ClearSRAM(void);

#endif
