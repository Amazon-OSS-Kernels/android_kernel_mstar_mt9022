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

#ifndef _BOOT_INC_
#include "boot.inc"
#endif

    .text
    .global     BootRom_InitPll_USB

BootRom_InitPll_USB:
#ifndef CONFIG_BOOT_SEQUENCE_FORCE_USB_UPGRADE_LOADER
    //----------------------------------------------------------
    // UPLL0
    //----------------------------------------------------------
    //----------------------------------------------------------
    // UPLL0 clock flow
    //----------------------------------------------------------
    RREG        r0, (MS_BUS_RIU_ADDR + (0x100800 << 1))
    ldr         r1, =(0x1 << 1)                                //UPLL0_0x00[1] <- 0 (enable
    bic         r0, r0, r1
    REG_C2M     r0, (MS_BUS_RIU_ADDR + (0x100800 << 1))

    //----------------------------------------------------------
    // UPLL0 sub-CLKs for other IPs
    //----------------------------------------------------------
    RREG        r0, (MS_BUS_RIU_ADDR + (0x100800 << 1))
    ldr         r1, =0x0000
    orr         r1, r1, #(0x1 << 4)                            //UPLL0_0x00[4] <- 0 (enable 20MHz clock)
    orr         r1, r1, #(0x1 << 5)                            //UPLL0_0x00[5] <- 0 (enable 320MHz clock)
    bic         r0, r0, r1
    REG_C2M     r0, (MS_BUS_RIU_ADDR + (0x100800 << 1))

    RREG        r0, (MS_BUS_RIU_ADDR + (0x10080E << 1))
    ldr         r1, =0x0000
    orr         r1, r1, #(0x1 << 0)                             //UPLL0_0x0e[0] <- 1 (enable 384MHz clock)
    orr         r0, r0, r1
    REG_C2M     r0, (MS_BUS_RIU_ADDR + (0x10080E << 1))

    //----------------------------------------------------------
    // UPLL1
    //----------------------------------------------------------
    //----------------------------------------------------------
    // UPLL1 clock flow
    //----------------------------------------------------------
    RREG        r0, (MS_BUS_RIU_ADDR + (0x011100 << 1))
    ldr         r1, =(0x1 << 1)                                //UPLL1_0x00[1] <- 0 (enable
    bic         r0, r0, r1
    REG_C2M     r0, (MS_BUS_RIU_ADDR + (0x011100 << 1))

    //----------------------------------------------------------
    // UPLL1 sub-CLKs for other IPs
    //----------------------------------------------------------
    RREG        r0, (MS_BUS_RIU_ADDR + (0x011100 << 1))
    ldr         r1, =0x0000
    orr         r1, r1, #(0x1 << 4)                            //UPLL1_0x00[4] <- 0 (enable 20MHz clock)
    orr         r1, r1, #(0x1 << 5)                            //UPLL1_0x00[5] <- 0 (enable 320MHz clock)
    bic         r0, r0, r1
    REG_C2M     r0, (MS_BUS_RIU_ADDR + (0x011100 << 1))

    RREG        r0, (MS_BUS_RIU_ADDR + (0x01110E << 1))
    ldr         r1, =0x0000
    orr         r1, r1, #(0x1 << 0)                             //UPLL1_0x0e[0] <- 1 (enable 384MHz clock)
    orr         r0, r0, r1
    REG_C2M     r0, (MS_BUS_RIU_ADDR + (0x01110E << 1))
//================================================================================================
    WREG        (MS_BUS_RIU_ADDR + (0x103A88 << 1)), 0x040F     // UTMI0
    WREG        (MS_BUS_RIU_ADDR + (0x103A80 << 1)), 0x7F05
    WREG_B      (MS_BUS_RIU_ADDR + (0x103AD2 << 1)), 0x00       //overwrite off

    WREG        (MS_BUS_RIU_ADDR + (0x103A08 << 1)), 0x040F     // UTMI1
    WREG        (MS_BUS_RIU_ADDR + (0x103A00 << 1)), 0x7F05
    WREG_B      (MS_BUS_RIU_ADDR + (0x103A52 << 1)), 0x00       //overwrite off

    WREG        (MS_BUS_RIU_ADDR + (0x011488 << 1)), 0x040F	// UTMI2
    WREG        (MS_BUS_RIU_ADDR + (0x011480 << 1)), 0x7F05
    WREG_B      (MS_BUS_RIU_ADDR + (0x0114D2 << 1)), 0x00       //overwrite off

    WREG        (MS_BUS_RIU_ADDR + (0x011A88 << 1)), 0x040F     // UTMI3
    WREG        (MS_BUS_RIU_ADDR + (0x011A80 << 1)), 0x7F05
    WREG_B      (MS_BUS_RIU_ADDR + (0x011AD2 << 1)), 0x00       //overwrite off

// =================================================================================================
                                                                //Module: usb0 (0x100700)
    WREG_B      (MS_BUS_RIU_ADDR + (0x100700 << 1)), 0x0a       //Disable MAC initial suspend, Reset UHC
    WREG_B      (MS_BUS_RIU_ADDR + (0x100700 << 1)), 0x28       //Release UHC reset, enable UHC and OTG XIU function
                                                                //Module: utmi0 (0x103A80)
    WREG        (MS_BUS_RIU_ADDR + (0x103AA2 << 1)), 0x2088     //PLL_TEST[30:28]: 3'b101 for IBIAS current select
    WREG        (MS_BUS_RIU_ADDR + (0x103AA0 << 1)), 0x8051     //PLL_TEST[15]: Bypass 480MHz clock divider
    WREG        (MS_BUS_RIU_ADDR + (0x103A82 << 1)), 0x2084     //Enable CLK12_SEL bit <2> for select low voltage crystal clock
    WREG        (MS_BUS_RIU_ADDR + (0x103A88 << 1)), 0x0426     //bit<7>: Power down UTMI port-0 bandgap current

    WREG        (MS_BUS_RIU_ADDR + (0x103A80 << 1)), 0x6bc3     //reg_pdn: bit<15>, bit <2> ref_pdn # Turn on reference voltage and regulator
    WREG_B      (MS_BUS_RIU_ADDR + (0x103AD2 << 1)), 0x3f       //overwrite on

//================================================================================================
                                                                //Module: usb1 (0x100780)
    WREG_B      (MS_BUS_RIU_ADDR + (0x100780 << 1)), 0x0a       //Disable MAC initial suspend, Reset UHC
    WREG_B      (MS_BUS_RIU_ADDR + (0x100780 << 1)), 0x28       //Release UHC reset, enable UHC and OTG XIU function
                                                                //Module: utmi1 (0x103A00)
    WREG        (MS_BUS_RIU_ADDR + (0x103A22 << 1)), 0x2088     //PLL_TEST[30:28]: 3'b101 for IBIAS current select
    WREG        (MS_BUS_RIU_ADDR + (0x103A20 << 1)), 0x8051     //PLL_TEST[15]: Bypass 480MHz clock divider
    WREG        (MS_BUS_RIU_ADDR + (0x103A02 << 1)), 0x2084     //Enable CLK12_SEL bit <2> for select low voltage crystal clock
    WREG        (MS_BUS_RIU_ADDR + (0x103A08 << 1)), 0x0426     //bit<7>: Power down UTMI port-0 bandgap current

    WREG        (MS_BUS_RIU_ADDR + (0x103A00 << 1)), 0x6bc3     //reg_pdn: bit<15>, bit <2> ref_pdn  # Turn on reference voltage and regulator
    WREG_B      (MS_BUS_RIU_ADDR + (0x103A52 << 1)), 0x3f       //overwrite on

//================================================================================================
// non-die domain port, no need to reset UHC
                                                                //Module: usb2 (0x011200)
//    WREG_B      (MS_BUS_RIU_ADDR + (0x011200 << 1)), 0x0a       //Disable MAC initial suspend, Reset UHC
    WREG_B      (MS_BUS_RIU_ADDR + (0x011200 << 1)), 0x28       //Release UHC reset, enable UHC and OTG XIU function
                                                                //Module: utmi2 (0x011480)
    WREG        (MS_BUS_RIU_ADDR + (0x0114A2 << 1)), 0x2088     //PLL_TEST[30:28]: 3'b101 for IBIAS current select
    WREG        (MS_BUS_RIU_ADDR + (0x0114A0 << 1)), 0x8051     //PLL_TEST[15]: Bypass 480MHz clock divider
    WREG        (MS_BUS_RIU_ADDR + (0x011482 << 1)), 0x2084     //Enable CLK12_SEL bit <2> for select low voltage crystal clock
    WREG        (MS_BUS_RIU_ADDR + (0x011488 << 1)), 0x0426     //bit<7>: Power down UTMI port-0 bandgap current

    WREG        (MS_BUS_RIU_ADDR + (0x011480 << 1)), 0x6bc3     //reg_pdn: bit<15>, bit <2> ref_pdn  # Turn on reference voltage and regulator
    WREG_B      (MS_BUS_RIU_ADDR + (0x0114D2 << 1)), 0x3f       //overwrite on

//================================================================================================
// non-die domain port, no need to reset UHC
                                                                //Module: usb3 (0x011800)
//    WREG_B      (MS_BUS_RIU_ADDR + (0x011800 << 1)), 0x0a       //Disable MAC initial suspend, Reset UHC
    WREG_B      (MS_BUS_RIU_ADDR + (0x011800 << 1)), 0x28       //Release UHC reset, enable UHC and OTG XIU function
                                                                //Module: utmi3 (0x011A80)
    WREG        (MS_BUS_RIU_ADDR + (0x011AA2 << 1)), 0x2088     //PLL_TEST[30:28]: 3'b101 for IBIAS current select
    WREG        (MS_BUS_RIU_ADDR + (0x011AA0 << 1)), 0x8051     //PLL_TEST[15]: Bypass 480MHz clock divider
    WREG        (MS_BUS_RIU_ADDR + (0x011A82 << 1)), 0x2084     //Enable CLK12_SEL bit <2> for select low voltage crystal clock
    WREG        (MS_BUS_RIU_ADDR + (0x011A88 << 1)), 0x0426     //bit<7>: Power down UTMI port-0 bandgap current

    WREG        (MS_BUS_RIU_ADDR + (0x011A80 << 1)), 0x6bc3     //reg_pdn: bit<15>, bit <2> ref_pdn  # Turn on reference voltage and regulator
    WREG_B      (MS_BUS_RIU_ADDR + (0x011AD2 << 1)), 0x3f       //overwrite on

//================================================================================================
    DELAYUS     1000    //1ms delay for all ports

    //Module: utmi0 (0x103A80)
    WREG        (MS_BUS_RIU_ADDR + (0x103A80 << 1)), 0x69c3     //Turn on UPLL, reg_pdn: bit<9>
    WREG_B      (MS_BUS_RIU_ADDR + (0x103AD2 << 1)), 0x3f       //overwrite on

    //Module: utmi1 (0x103A00)
    WREG        (MS_BUS_RIU_ADDR + (0x103A00 << 1)), 0x69c3     //Turn on UPLL, reg_pdn: bit<9>
    WREG_B      (MS_BUS_RIU_ADDR + (0x103A52 << 1)), 0x3f       //overwrite on

    //Module: utmi2 (0x011480)
    WREG        (MS_BUS_RIU_ADDR + (0x011480 << 1)), 0x69c3     //Turn on UPLL, reg_pdn: bit<9>
    WREG_B      (MS_BUS_RIU_ADDR + (0x0114D2 << 1)), 0x3f       //overwrite on

    //Module: utmi3 (0x011A80)
    WREG        (MS_BUS_RIU_ADDR + (0x011A80 << 1)), 0x69c3     //Turn on UPLL, reg_pdn: bit<9>
    WREG_B      (MS_BUS_RIU_ADDR + (0x011AD2 << 1)), 0x3f       //overwrite on

//================================================================================================
    DELAYUS     2000    //2ms delay for all ports

    //Module: utmi0 (0x103A80)
    WREG        (MS_BUS_RIU_ADDR + (0x103A80 << 1)), 0x0001     //Disable dp/dm pull-down override mode
    WREG_B      (MS_BUS_RIU_ADDR + (0x103AD2 << 1)), 0x00       //overwrite off

    //Module: utmi1 (0x103A00)
    WREG        (MS_BUS_RIU_ADDR + (0x103A00 << 1)), 0x0001     //Disable dp/dm pull-down override mode
    WREG_B      (MS_BUS_RIU_ADDR + (0x103A52 << 1)), 0x00       //overwrite off

    //Module: utmi2 (0x011480)
    WREG        (MS_BUS_RIU_ADDR + (0x011480 << 1)), 0x0001     //Turn dp/dm pull-down use override mode
    WREG_B      (MS_BUS_RIU_ADDR + (0x0114D2 << 1)), 0x00       //overwrite off

    //Module: utmi3 (0x011A80)
    WREG        (MS_BUS_RIU_ADDR + (0x011A80 << 1)), 0x0001     //Disable dp/dm pull-down override mode
    WREG_B      (MS_BUS_RIU_ADDR + (0x011AD2 << 1)), 0x00       //overwrite off

//================================================================================================
    RREG        r0, (MS_BUS_RIU_ADDR + (0x102440 << 1))
    ldr         r1, =0x0000
    orr         r1, r1, #(0x1 << 3)                             //USB0, Set INT_POLARITY to Active HIGH
    orr         r0, r0, r1
    REG_C2M     r0, (MS_BUS_RIU_ADDR + (0x102440 << 1))

    RREG        r0, (MS_BUS_RIU_ADDR + (0x100D40 << 1))
    ldr         r1, =0x0000
    orr         r1, r1, #(0x1 << 3)                             //USB1, Set INT_POLARITY to Active HIGH
    orr         r0, r0, r1
    REG_C2M     r0, (MS_BUS_RIU_ADDR + (0x100D40 << 1))

    RREG        r0, (MS_BUS_RIU_ADDR + (0x011340 << 1))
    ldr         r1, =0x0000
    orr         r1, r1, #(0x1 << 3)                             //USB2, Set INT_POLARITY to Active HIGH
    orr         r0, r0, r1
    REG_C2M     r0, (MS_BUS_RIU_ADDR + (0x011340 << 1))
    
    RREG        r0, (MS_BUS_RIU_ADDR + (0x011940 << 1))
    ldr         r1, =0x0000
    orr         r1, r1, #(0x1 << 3)                             //USB3, Set INT_POLARITY to Active HIGH
    orr         r0, r0, r1
    REG_C2M     r0, (MS_BUS_RIU_ADDR + (0x011940 << 1))
//================================================================================================
#endif
    bx          lr
