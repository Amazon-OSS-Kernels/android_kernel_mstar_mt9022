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
    .globl      _vector

_vector:

#if !defined(CONFIG_MSTAR_TITANIA_BD_FPGA) || defined(CONFIG_MSTAR_HAPS)
#if defined(CONFIG_MBOOT_IN_SPI_FLASH)

    .word 0xd503201f  // nop
    .word 0xd503201f  // nop
    .word 0x5800089a  // ldr  x26, 0x110
    .word 0xd51ec01a  // msr  vbar_el3, x26

    //init cpu register
    .word 0xd53e1007  // mrs  x7, sctlr_el3
    .word 0xd2820008  // mov  x8, #0x1000
    .word 0xb27e0108  // orr  x8, x8, #0x4
    .word 0xb2400108  // orr  x8, x8, #0x1
    .word 0xb2750108  // orr  x8, x8, #0x800
    .word 0x8a2800e7  // bic  x7, x7, x8
    .word 0xb27b00e7  // orr  x7, x7, #0x20
    .word 0xb27d00e7  // orr  x7, x7, #0x8
    .word 0xd51e1007  // msr  sctlr_el3, x7
    .word 0xd539f227  // mrs  x7, s3_1_c15_c2_1
    .word 0xb27a00e7  // orr  x7, x7, #0x40
    .word 0xd519f227  // msr  s3_1_c15_c2_1, x7

    //set 0x123964=0x1051 to switch FIQ/IRQ merge bit
    .word 0x5800065a  // ldr  x26, 0xc8
    .word 0x18000679  // ldr  w25, 0xcc
    .word 0x39000359  // strb w25, [x26]
    .word 0xd503201f  // nop

    //set 0x101e27=0x02 to enable ejtag
    .word 0x5800051a  // ldr  x26, 0xa0
    .word 0x18000539  // ldr  w25, 0xa4
    .word 0x39000359  // strb w25, [x26]

    //switch from aarch64 to aarch32
    .word 0x5800053e  // ldr  x30, 0xa4
    .word 0xd503201f  // nop
    .word 0xd51cc01f  // msr  vbar_el2, xzr
    .word 0xd51c101f  // msr  sctlr_el2, xzr
    .word 0xd518101f  // msr  sctlr_el1, xzr
    .word 0xd51e115f  // msr  cptr_el3, xzr
    .word 0xd51c115f  // msr  cptr_el2, xzr
    .word 0xd518105f  // msr  cpacr_el1, xzr
    .word 0xd51c11ff  // msr  hacr_el2, xzr
    .word 0xd51c117f  // msr  hstr_el2, xzr
    .word 0xd51ce07f  // msr  cntvoff_el2, xzr
    .word 0xd53800a0  // mrs  x0, mpidr_el1
    .word 0xd51c00a0  // msr  vmpidr_el2, x0
    .word 0xd5380000  // mrs  x0, midr_el1
    .word 0xd51c0000  // msr  vpidr_el2, x0
    .word 0xd53e1021  // mrs  x1, actlr_el3
    .word 0xb2400021  // orr  x1, x1, #0x1
    .word 0xb27f0021  // orr  x1, x1, #0x2
    .word 0xb27c0021  // orr  x1, x1, #0x10
    .word 0xb27b0021  // orr  x1, x1, #0x20
    .word 0xb27a0021  // orr  x1, x1, #0x40
    .word 0xd51e1021  // msr  actlr_el3, x1
    .word 0xd51c111f  // msr  hcr_el2, xzr
    .word 0xd51e403e  // msr  elr_el3, x30
    .word 0xd51c101f  // msr  sctlr_el2, xzr
    .word 0xd2807920  // msr  elr_el3, x30
    .word 0xd51e4000  // msr  sctlr_el2, xzr
    .word 0xd51e403e  // msr  elr_el3, x30
    .word 0xd53e4001  // mrs  x1, spsr_el3
    .word 0x928043e2  // mov  x2, #0xfffffffffffffde0
    .word 0x8a020021  // and  x1, x1, x2
    .word 0xb2400421  // orr  x1, x1, #0x3
    .word 0xb27c0021  // orr  x1, x1, #0x10
    .word 0x9276f821  // and  x1, x1, #0xfffffffffffffdff
    .word 0xd51e4001  // msr  spsr_el3, x1
    .word 0xd69f03e0  // eret

    //data section
    .word 0x00000000  // dada=0x00000000
    .word 0x1f203c4d  // dada=0x1f203c4d
    .word 0x00000000  // data=0x00000000
    .word 0x00000002  // dada=0x00000002
    .word 0x00000000  // dada=0x00000000
    .word Boot_Entry
    .word 0x00000000  // data=0x00000000
    .word 0x1f2472c8  // data=0x00000000
    .word 0x00000000  // data=0x00000000
    .word 0x00001051  // data=0x00000000
    .word 0x00000000  // data=0x00000000
    .word CONFIG_BOOTRAM_LOADADDR // data=CONFIG_BOOTRAM_LOADADDR
    .word 0x00000000  // data=0x00000000
#endif
#endif  /*CONFIG_MSTAR_TITANIA_BD_FPGA*/

//-------------------------------------------------------------------------------------------------
// Boot_Entry:
// @param  None
// @return None
// @note   Entry point of Boot code
//-------------------------------------------------------------------------------------------------
    .globl      Boot_Entry

Boot_Entry:

#ifdef CONFIG_MSTAR_FAST_STR
.globl resume
resume:
    .word 0x0
#endif

#ifdef CONFIG_MSTAR_FAST_STR_BUILD_DC_LOADER
// Copy from Hash0 clock table
//    0x002ee8, 0x0000, 0x0000    @//DMD MPLL enable
//    0x112866, 0x1201, 0x0000    @//DMD MPLL enable
//    0x112860, 0xe4e2, 0x0000    @//DMD MPLL enable
//    0x11286a, 0x0603, 0x0000    @//DMD MPLL enable
//    0x112840, 0x0000, 0x03E8    @//DMD MPLL enable
//    0x101882, 0x0080, 0x0000    @//Set L4 bridge clock to 432MHz,
//    0x101DFA, 0x0001, 0x0000    @//Set CA53 clock to 216MHz,
//    0x100B20, 0x0001, 0x0000    @//Set CLK_MCU to 216Mhz    clkgen
//    0x100A32, 0x0010, 0x0000    @//Set CLK_AESDMA to 288
//    0x100A32, 0x1010, 0x0000    @//Set de-glitch mux of CLK_AESDMA from XTAL to 288
//    0x113DBE, 0x0000, 0x0000    @//Set de-glitch mux of CLK_MIU4AESDMA from XTAL to CLK_MIU
//    0x100B02, 0x0100, 0x0000    @//Set CLK_IMI to 108Mhz    clkgen, Julian.Huang
//0x123968, 0x8010, 0x0000    @//AES256 key select + old key type
//0x000F5A, 0x0012, 0x0000    @//Set power by top 20190416
//0x1239FC, 0x0000, 0x0000    @//Disable ejtag mask
//0x003A80, 0xfc10, 0x0000    @//Disable flash update mode

    WREG        (MS_BUS_RIU_ADDR + (0x2ee8 << 1)), 0x0000
    WREG        (MS_BUS_RIU_ADDR + (0x112866 << 1)), 0x1201
    WREG        (MS_BUS_RIU_ADDR + (0x112860 << 1)), 0xe4e2
    WREG        (MS_BUS_RIU_ADDR + (0x11286a << 1)), 0x0603
    WREG        (MS_BUS_RIU_ADDR + (0x112840 << 1)), 0x0000

    DELAYUS 1000

    WREG        (MS_BUS_RIU_ADDR + (0x101882 << 1)), 0x0080
    WREG        (MS_BUS_RIU_ADDR + (0x101DFA << 1)), 0x0001
    WREG        (MS_BUS_RIU_ADDR + (0x100B20 << 1)), 0x0001

    WREG        (MS_BUS_RIU_ADDR + (0x100A32 << 1)), 0x0010
    WREG        (MS_BUS_RIU_ADDR + (0x100A32 << 1)), 0x1010
    WREG        (MS_BUS_RIU_ADDR + (0x113DBE << 1)), 0x0000
    WREG        (MS_BUS_RIU_ADDR + (0x100B02 << 1)), 0x0100

    WREG        (MS_BUS_RIU_ADDR + (0x123968 << 1)), 0x8010
    WREG        (MS_BUS_RIU_ADDR + (0x0F5A << 1)), 0x0012
    WREG        (MS_BUS_RIU_ADDR + (0x1239FC << 1)), 0x0000
    WREG        (MS_BUS_RIU_ADDR + (0x3A80 << 1)), 0xfc10

    ldr         r1, =(MS_BUS_RIU_ADDR + (0x110c22 << 1))
    ldr         r0, [r1, #(0x00 << 1)]
    and         r0, r0, #0xFF
    orr         r0, r0, #0x0200
    str         r0, [r1, #(0x00 << 1)]

    // set stack pointer
    ldr         sp, =0x1FC02000
#endif

    // Clear fast boot flag
    ldr         r1, =(MS_BUS_RIU_ADDR + (0x3A68 << 1))
    ldr         r0, =0x0
    str         r0, [r1, #(0x00 << 1)]

#if !defined(CONFIG_MSTAR_ROM_BOOT_WITH_NAND_FLASH) && \
    !defined(CONFIG_MSTAR_ROM_BOOT_WITH_EMMC_FLASH)

    //Set bonding overwrite to ARM bootup without EJTAG
// WREG        (MS_BUS_RIU_ADDR + (0x0e3e << 1)), 0x1f
#endif

#ifdef CONFIG_MSTAR_SBOOT_WDT_ENABLE
    RREG        r0, (MS_BUS_RIU_ADDR + (0x0E70 << 1))   //Disable Divisor Latch Access
    lsr         r0, r0, #14
    ldr         r1, =0x0003
    cmp         r0, r1
    beq         Enable_WDT
    bl          Disable_WDT
Enable_WDT:
    WREG        (MS_BUS_RIU_ADDR + (0x300a << 1)), ((CONFIG_SBOOT_WDT_VALUE >> 16) & 0xFFFF)
    WREG        (MS_BUS_RIU_ADDR + (0x3008 << 1)), (CONFIG_SBOOT_WDT_VALUE & 0xFFFF)
    WREG        (MS_BUS_RIU_ADDR + (0x3000 << 1)), 0x0001   //Re-start WDT
    b           Boot_Start
#endif
Disable_WDT:
    WREG        (MS_BUS_RIU_ADDR + (0x3008 << 1)), 0x0000
    WREG        (MS_BUS_RIU_ADDR + (0x300a << 1)), 0x0000

Boot_Start:

#if 0
    //----------------------------------------------------------
    // CPU setting
    //----------------------------------------------------------
    // Reorder fifo
    WREG        (MS_BUS_RIU_ADDR + (0x313900 << 1)), 0x0000
    WREG        (MS_BUS_RIU_ADDR + (0x313A00 << 1)), 0x0000

    ldr         r1, =(MS_BUS_RIU_ADDR + (0x313400 << 1))
    ldr         r0, [r1, #(0x00 << 1)]
    orr         r0, r0, #0x01
    strb        r0, [r1, #(0x00 << 1)]

    //Read prefetch, Write compress
    WREG        (MS_BUS_RIU_ADDR + (0x101D1E << 1)), 0x0101
#endif

    //Initalize the PIU timer to measure boot time
    bl          BootRom_InitTimer

    RREG        r3, (MS_BUS_RIU_ADDR + (0x002e52 << 1))
    orr         r3, r3, #0x0000003f         //Set deglitch period for vdd2low_rst and chip_top_powergood
    REG_C2M     r3, (MS_BUS_RIU_ADDR + (0x002e52 << 1))

    bl          Boot_InitCpuRegister        //Initialize CPU Registers

#ifdef CONFIG_MSTAR_FAST_STR
    //check STR magic number
    RREG        r0, (MS_BUS_RIU_ADDR + (0x0E70 << 1))   //Disable Divisor Latch Access
    bic         r0, r0, #0x0FFF
    ldr         r1, =0xF000
    ldr         r2, =resume                                          //resume flag address
    mov         r3, #0                                               //set default resume = 0
    cmp         r0, r1
    movne       r3, #1                                               //set resume = 1, if resume mode
    str         r3, [r2]                                             //
#endif

    DBGREG      0x3697

    /*
     * Clear TTBCR
     */
    mrc         p15, 0, r0, c2, c0, 2
    mov         r0, #0
    mcr         p15, 0, r0, c2, c0, 2

    /*
     * Clear VBAR
     */
    mrc         p15, 0, r0, c12, c0, 0
    mov         r0, #0
    mcr         p15, 0, r0, c12, c0, 0

    mrc         p15, 0, r0, c0, c0, 5
    ldr         r1, =0x0003
    and         r0, r0, r1
    cmp         r0, #0
    beq         Boot_PrimaryCore
    
    bl          Boot_SecondaryCore

Boot_PrimaryCore:

    //----------------------------------------------------------
    // switch FIQ / IRQ merge bit
    //----------------------------------------------------------
    ldr         r1, =(MS_BUS_RIU_ADDR + (0x123900 << 1))
    ldr         r0, [r1, #(0x64 << 1)]
    orr         r0, r0, #0x50
    strb        r0, [r1, #(0x64 << 1)]

    // Set 0x1239fc bit 3 to 1
    ldr         r0, [r1, #(0xfc << 1)]
    orr         r0, r0, #(0x1 << 3)
    strb        r0, [r1, #(0xfc << 1)]

    // Set 0x1239fc bit 2 to 1
    ldr         r0, [r1, #(0xfc << 1)]
    orr         r0, r0, #(0x1 << 2)
    strb        r0, [r1, #(0xfc << 1)]

    // Set 0x1239fc bit 1 to 1
    ldr         r0, [r1, #(0xfc << 1)]
    orr         r0, r0, #(0x1 << 1)
    strb        r0, [r1, #(0xfc << 1)]

    ldr         pc, =BootRom_Entry          //Jump to Entry Point of BootRom

Boot_SecondaryCore:
                                            //Enable software interrupt
    //Set Priority Mask Register in CPU Interface
    WREG        (REG_GIC_CPU_BASE_ADDRESS + 0x04), 0xf0

    //Set Control Register in CPU Interface to Enable Software Interrupt
    WREG        (REG_GIC_CPU_BASE_ADDRESS + 0x00), 0x01

                                            //SECOND_START_ADDR_HI = 0x1f206740
                                            //SECOND_START_ADDR_LO = 0x1f206744
                                            //set LSB[1:0] of LO = 2'b11, then wait soft interrupt to wake up
    WREG        (MS_BUS_RIU_ADDR + (0x1033A2 << 1)), 0xff

    wfi

    //Core 1 must jump to DRAM space to avoid SPI flash hang issue
    ldr         pc, =Bootram_SecondaryCore

Boot_SecondaryCoreLoop:
    b           Boot_SecondaryCoreLoop

//-------------------------------------------------------------------------------------------------
// Boot_InitCpuRegister
// @param  None
// @return None
// @note   ARM internal register init setting
//-------------------------------------------------------------------------------------------------
Boot_InitCpuRegister:

    mrc         p15, 0, r0, c1, c0, 0
    bic         r0, r0, #0x01               //Disable MMU
    bic         r0, r0, #0x04               //Disable D-Cache
    bic         r0, r0, #0x1000             //Disable I-Cache
    mcr         p15, 0, r0, c1, c0, 0

    bx          lr
