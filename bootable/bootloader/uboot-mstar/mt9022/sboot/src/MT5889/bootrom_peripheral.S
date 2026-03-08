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

#ifndef _BOARD_H_
#include "Board.h"
#endif

#define BIT0 0x01
#define BIT1 0x02
#define BIT2 0x04
#define BIT3 0x08
#define BIT4 0x10
#define BIT5 0x20
#define BIT6 0x40
#define BIT7 0x80

    .text

    .global     BootRom_InitPeripheral
BootRom_InitPeripheral:

#if defined(CONFIG_MSTAR_TITANIA_BD_FPGA) && defined(CONFIG_MBOOT_IN_SPI_FLASH)
    mov         r8, lr
#else
    push        {lr}
#endif


//================================================================================================
    //Initial related settings of UART
    bl          BootRom_InitUart

//================================================================================================
    //Initial related settings of RIU
    bl          BootRom_InitRiu

#ifdef CONFIG_MSTAR_EFUSE_ENABLE
    //Initial Trimming Setting in eFuse
    bl          BootRom_InitEfuse
#endif

#if !defined(CONFIG_MSTAR_ROM_BOOT_WITH_NAND_FLASH) && \
    !defined(CONFIG_MSTAR_ROM_BOOT_WITH_EMMC_FLASH)

    //checkpoint for autotest boottime, plz dont remove it
    DPUTK       '['
    DPUTK       'A'
    DPUTK       'T'
    DPUTK       ']'
    DPUTK       '['
    DPUTK       'M'
    DPUTK       'B'
    DPUTK       ']'
    DPUTK       '['
    DPUTK       's'
    DPUTK       't'
    DPUTK       'a'
    DPUTK       'r'
    DPUTK       't'
    DPUTK       ' '
    DPUTK       's'
    DPUTK       'b'
    DPUTK       ']'
    DPUTK       '['
    DPUTK       '0'
    DPUTK       ']'

#endif

#ifdef REG_USB30_GPIO_CONTROL
    bl          BootRom_InitUsb30Gpio
#endif

#if (defined ENABLE_FCIE_GPIO_CONTROL) && ENABLE_FCIE_GPIO_CONTROL
    bl          BootRom_InitFCIEGpio
#endif
#if (defined ENABLE_SDIO_GPIO_CONTROL) && ENABLE_SDIO_GPIO_CONTROL
    bl          BootRom_InitSDIOGpio
#endif

#if defined(CONFIG_MSTAR_TITANIA_BD_FPGA) && defined(CONFIG_MBOOT_IN_SPI_FLASH)
    mov         lr, r8
#else
    pop         {lr}
#endif
    bx          lr

//-------------------------------------------------------------------------------------------------
// BootRom_InitRiu
// @param
// @return None
// @note
//-------------------------------------------------------------------------------------------------
    .global     BootRom_InitRiu
BootRom_InitRiu:

    //Enable 32-bit RIU Write Data
    RREG        r3, (MS_BUS_RIU_ADDR + (0x101882 << 1))
    ldr         r4, =0x00008000
    bic         r3, r3, r4
    REG_C2M     r3, (MS_BUS_RIU_ADDR + (0x101882 << 1))

#ifdef CONFIG_MSTAR_32BIT_RIU_MASK_ENABLE
    RREG        r3, (MS_BUS_RIU_ADDR + (0x10012E << 1))
    ldr         r4, =0x00000001
    orr         r3, r3, r4
    REG_C2M     r3, (MS_BUS_RIU_ADDR + (0x10012E << 1))

    RREG        r3, (MS_BUS_RIU_ADDR + (0x101882 << 1))
    ldr         r4, =0x00008000
    orr         r3, r3, r4
    REG_C2M     r3, (MS_BUS_RIU_ADDR + (0x101882 << 1))

    RREG        r3, (MS_BUS_RIU_ADDR + (0x00012E << 1))
    ldr         r4, =0x00000001
    orr         r3, r3, r4
    REG_C2M     r3, (MS_BUS_RIU_ADDR + (0x00012E << 1))
#endif

    bx          lr

//-------------------------------------------------------------------------------------------------
// BootRom_InitUart
// @param
// @return None
// @note
//-------------------------------------------------------------------------------------------------
    .global     BootRom_InitUart
BootRom_InitUart:

#ifdef CONFIG_MSTAR_TITANIA_BD_FPGA
    WREG        (MS_BUS_RIU_ADDR + (0x000E12 << 1)), 0x0800
    WREG        (MS_BUS_RIU_ADDR + (0x101EA6 << 1)), 0x2104
    WREG        (MS_BUS_RIU_ADDR + (0x10098C << 1)), 0x0083
    WREG        (MS_BUS_RIU_ADDR + (0x100980 << 1)), 0x0013
    WREG        (MS_BUS_RIU_ADDR + (0x100984 << 1)), 0x0000
    WREG        (MS_BUS_RIU_ADDR + (0x100988 << 1)), 0x0000
    WREG        (MS_BUS_RIU_ADDR + (0x10098C << 1)), 0x0003
    WREG        (MS_BUS_RIU_ADDR + (0x100988 << 1)), 0x0000
    WREG        (MS_BUS_RIU_ADDR + (0x100988 << 1)), 0x0007
    WREG        (MS_BUS_RIU_ADDR + (0x003008 << 1)), 0x0000
    WREG        (MS_BUS_RIU_ADDR + (0x00300A << 1)), 0x0000

    DPUTK       'U'
    DPUTK       'A'
    DPUTK       'R'
    DPUTK       'T'
    DPUTK       '_'
    DPUTK       '3'
    DPUTK       '8'
    DPUTK       '4'
    DPUTK       '0'
    DPUTK       '0'

    DPUTK       '\n'
    DPUTK       '\r'

#else
    ldr         r1, =(MS_BUS_RIU_ADDR + (0x100b00 << 1))
    ldr         r0, =0x0c01
    str         r0, [r1, #(0x26 << 1)]                      //Set CLK_UART0 to 123Mhz

    ldr         r1, =(MS_BUS_RIU_ADDR + (0x101e00 << 1))
    ldr         r0, =0x0000
    str         r0, [r1, #(0xa6 << 1)]
    ldr         r0, =0x0100
    str         r0, [r1, #(0xa8 << 1)]

.if (BOOTINFO_UART0_ENABLE == 1)
    ldr         r1, =(MS_BUS_RIU_ADDR + (0x000e00 << 1))
    ldr         r0, [r1, #(0x12 << 1)]

    bic         r0, r0, #0x1000                             //switch UART to ARM
    mov         r2, r0                                      //Backup rx en/dis setting in r2
    bic         r0, r0, #0x0800                             //Keep Rx disable during UART0 init
    str         r0, [r1, #(0x12 << 1)]

    ldr         r1, =(MS_BUS_RIU_ADDR + (0x101e00 << 1))
    ldr         r0, [r1, #(0xa6 << 1)]
    orr         r0, r0, #0x0004
    str         r0, [r1, #(0xa6 << 1)]                      //Select UART0 source to PIU UART0

    ldr         r1, =(MS_BUS_RIU_ADDR + (0x100900 << 1))
    ldr         r0, [r1, #(0x8c << 1)]
    orr         r0, r0, #0x0080
    str         r0, [r1, #(0x8c << 1)]                      //Enable Divisor Latch Access

    ldr         r0, =UART_DIVISOR_L
    str         r0, [r1, #(0x80 << 1)]                      //Set Divisor Latch LSB

    ldr         r0, =UART_DIVISOR_H
    str         r0, [r1, #(0x84 << 1)]                      //Set Divisor Latch MSB

    ldr         r0, [r1, #(0x8c << 1)]
    bic         r0, r0, #0x0080
    str         r0, [r1, #(0x8c << 1)]                      //Disable Divisor Latch Access

    ldr         r0, =0x0000
    str         r0, [r1, #(0x88 << 1)]
    ldr         r0, =0x0007
    str         r0, [r1, #(0x88 << 1)]                      //Enable FIFO and Clear TX/RX FIFO

    ldr         r0, =0x0000
    str         r0, [r1, #(0x8c << 1)]
    ldr         r0, =0x0003
    str         r0, [r1, #(0x8c << 1)]                      //8-bit Data / 1-bit Stop / No Parity Bit

    ldr         r0, =0x0000
    str         r0, [r1, #(0x90 << 1)]                      //Set DTS/RTS to 1

    ldr         r0, =0x0000
    str         r0, [r1, #(0x84 << 1)]                      //Disable Interrupt

    ldr         r1, =(MS_BUS_RIU_ADDR + (0x000e00 << 1))
    str         r2, [r1, #(0x12 << 1)]                      //Write back rx en/dis setting from r2
.endif

.if (BOOTINFO_UART1_ENABLE == 1)
    ldr         r1, =(MS_BUS_RIU_ADDR + (0x100b00 << 1))
    ldr         r0, =0x000c
    str         r0, [r1, #(0x28 << 1)]                      //Set CLK_UART1 to 123Mhz

    ldr         r1, =(MS_BUS_RIU_ADDR + (0x101e00 << 1))
    ldr         r0, [r1, #(0xa6 << 1)]
    orr         r0, r0, #0x0050
    str         r0, [r1, #(0xa6 << 1)]                      //Select UART1 source to PIU UART1

    ldr         r0, [r1, #(0x04 << 1)]
    orr         r0, r0, #0x0300
    str         r0, [r1, #(0x04 << 1)]

    ldr         r1, =(MS_BUS_RIU_ADDR + (0x110600 << 1))
    ldr         r0, [r1, #(0x0c << 1)]
    orr         r0, r0, #0x0080
    str         r0, [r1, #(0x0c << 1)]                      //Enable Divisor Latch Access

    ldr         r0, =UART_DIVISOR_L
    str         r0, [r1, #(0x00 << 1)]                      //Set Divisor Latch LSB

    ldr         r0, =UART_DIVISOR_H
    str         r0, [r1, #(0x04 << 1)]                      //Set Divisor Latch MSB

    ldr         r0, [r1, #(0x0c << 1)]
    bic         r0, r0, #0x0080
    str         r0, [r1, #(0x0c << 1)]                      //Disable Divisor Latch Access

    ldr         r0, =0x0000
    str         r0, [r1, #(0x08 << 1)]
    ldr         r0, =0x0007
    str         r0, [r1, #(0x08 << 1)]                      //Enable FIFO and Clear TX/RX FIFO

    ldr         r0, =0x0000
    str         r0, [r1, #(0x0c << 1)]
    ldr         r0, =0x0003
    str         r0, [r1, #(0x0c << 1)]                      //8-bit Data / 1-bit Stop / No Parity Bit

    ldr         r0, =0x0000
    str         r0, [r1, #(0x10 << 1)]                      //Set DTS/RTS to 1

    ldr         r0, =0x0000
    str         r0, [r1, #(0x04 << 1)]                      //Disable Interrupt
.endif

.if (BOOTINFO_UART2_ENABLE == 1)
    ldr         r1, =(MS_BUS_RIU_ADDR + (0x101e00 << 1))
    ldr         r0, [r1, #(0xa6 << 1)]
    orr         r0, r0, #0x0500
    str         r0, [r1, #(0xa6 << 1)]                      //Select UART2 source to PIU UART1
.endif

    DPUTK       'U'
    DPUTK       'A'
    DPUTK       'R'
    DPUTK       'T'
    DPUTK       '_'
    DPUTK       '1'
    DPUTK       '1'
    DPUTK       '5'
    DPUTK       '2'
    DPUTK       '0'
    DPUTK       '0'

    DPUTK       '\n'
    DPUTK       '\r'

#ifdef CONFIG_FAST_UART_RTSCTS
    ldr         r1, =(MS_BUS_RIU_ADDR + (0x100b00 << 1))    //Set CLK_FUART to 123Mhz
    ldr         r0, =0x000c
    str         r0, [r1, #(0x2a << 1)]

    RREG        r0, (MS_BUS_RIU_ADDR + (0x11068C << 1))     //Enable Divisor Latch Access
    orr         r0, r0, #0x0080
    REG_C2M     r0, (MS_BUS_RIU_ADDR + (0x11068C << 1))

    WREG        (MS_BUS_RIU_ADDR + (0x110680 << 1)), UART_DIVISOR_L   //Set Divisor Latch LSB
    WREG        (MS_BUS_RIU_ADDR + (0x110684 << 1)), UART_DIVISOR_H   //Set Divisor Latch MSB

    RREG        r0, (MS_BUS_RIU_ADDR + (0x11068C << 1))     //Disable Divisor Latch Access
    ldr         r1, =0xFF7F
    and         r0, r0, r1
    REG_C2M     r0, (MS_BUS_RIU_ADDR + (0x11068C << 1))

    WREG        (MS_BUS_RIU_ADDR + (0x110688 << 1)), 0x0000
    WREG        (MS_BUS_RIU_ADDR + (0x110688 << 1)), 0x0007 //Enable FIFO and Clear TX/RX FIFO

    WREG        (MS_BUS_RIU_ADDR + (0x11068C << 1)), 0x0000
    WREG        (MS_BUS_RIU_ADDR + (0x11068C << 1)), 0x0003 //8-bit Data / 1-bit Stop / No Parity Bit
    WREG        (MS_BUS_RIU_ADDR + (0x110690 << 1)), 0x0000 //Set DTS/RTS to 1
    WREG        (MS_BUS_RIU_ADDR + (0x110684 << 1)), 0x0000 //Disable Interrupt
#endif

#endif

    bx          lr

//-------------------------------------------------------------------------------------------------
// BootRom_EnableMcuAccess
// @param
// @return None
// @note
//-------------------------------------------------------------------------------------------------
    .global     BootRom_EnableMcuAccess
BootRom_EnableMcuAccess:

    ldr         r1, =(MS_BUS_RIU_ADDR + (0x002b00 << 1))
    ldr         r0, =0x0004
    str         r0, [r1, #(0xc4 << 1)]
    ldr         r0, =0x3c11
    str         r0, [r1, #(0xc6 << 1)]
    ldr         r0, =0x0010
    str         r0, [r1, #(0xc8 << 1)]
    ldr         r0, =0x403c
    str         r0, [r1, #(0xca << 1)]
    ldr         r0, =0x0101
    str         r0, [r1, #(0xcc << 1)]

    bx          lr

#ifdef REG_USB30_GPIO_CONTROL
//-------------------------------------------------------------------------------------------------
// BootRom_InitUsb30Gpio
// @param
// @return None
// @note
//-------------------------------------------------------------------------------------------------
BootRom_InitUsb30Gpio:

    bx          lr
#endif

//#define SD_SIGNATURE		0x3800 // SBOOT_SIGNATURE_V1
#define SD_SIGNATURE_V2		0x2400 // SBOOT_SIGNATURE_V2
#define SD_SIGNATURE_V3		0x6100 // SBOOT_SIGNATURE_V3
#define FCIE_OPT		( (FCIE_CD_OPT<<8) | (FCIE_PC_OPT<<10) | (FCIE_WP_OPT<<12) )
#define SDIO_OPT		( (SDIO_CD_OPT<<8) | (SDIO_PC_OPT<<10) | (SDIO_WP_OPT<<12) )
// different project might has different fcie/sdio bank address
#define RIU_BANK_FCIE0		0x1113
#define RIU_BANK_SDIO0		0x120F

#if (defined ENABLE_FCIE_GPIO_CONTROL) && ENABLE_FCIE_GPIO_CONTROL
    BootRom_InitFCIEGpio:
        WREG    ( MS_BUS_RIU_ADDR + (RIU_BANK_FCIE0<<9) + (0x14<<2) ), SD_SIGNATURE_V2
        WREG    ( MS_BUS_RIU_ADDR + (RIU_BANK_FCIE0<<9) + (0x15<<2) ), FCIE_OPT
        WREG    ( MS_BUS_RIU_ADDR + (RIU_BANK_FCIE0<<9) + (0x0C<<2) ), 0x0080 // enable reg_chk_cmd
        WREG    ( MS_BUS_RIU_ADDR + (RIU_BANK_FCIE0<<9) + (0x23<<2) ), FCIE_CD_BANK
        WREG    ( MS_BUS_RIU_ADDR + (RIU_BANK_FCIE0<<9) + (0x24<<2) ), ((FCIE_CD_OFFSET<<8)|(FCIE_CD_BIT&0x07)|((FCIE_PAD_CONFIG<<3)&0x78))
        WREG    ( MS_BUS_RIU_ADDR + (RIU_BANK_FCIE0<<9) + (0x25<<2) ), FCIE_PC_BANK
        WREG    ( MS_BUS_RIU_ADDR + (RIU_BANK_FCIE0<<9) + (0x26<<2) ), ((FCIE_PC_OFFSET<<8)|(FCIE_PC_BIT&0x07))
        WREG    ( MS_BUS_RIU_ADDR + (RIU_BANK_FCIE0<<9) + (0x27<<2) ), FCIE_WP_BANK
        WREG_B  ( MS_BUS_RIU_ADDR + (RIU_BANK_FCIE0<<9) + (0x28<<2) ), (FCIE_WP_BIT&0x07)
        WREG_B  ( MS_BUS_RIU_ADDR + (RIU_BANK_FCIE0<<9) + (0x0E<<2) + 1), FCIE_WP_OFFSET
        WREG    ( MS_BUS_RIU_ADDR + (RIU_BANK_FCIE0<<9) + (0x0C<<2) ), 0x0000 // disable reg_chk_cmd

        bx      lr
#endif

#if (defined ENABLE_SDIO_GPIO_CONTROL) && ENABLE_SDIO_GPIO_CONTROL
    BootRom_InitSDIOGpio:

	WREG	( MS_BUS_RIU_ADDR + (RIU_BANK_SDIO0<<9) + (0x14<<2) ), SD_SIGNATURE_V3
	WREG	( MS_BUS_RIU_ADDR + (RIU_BANK_SDIO0<<9) + (0x15<<2) ), SDIO_OPT
	WREG	( MS_BUS_RIU_ADDR + (RIU_BANK_SDIO0<<9) + (0x0C<<2) ), 0x0080 // enable reg_chk_cmd
	WREG	( MS_BUS_RIU_ADDR + (RIU_BANK_SDIO0<<9) + (0x23<<2) ), SDIO_CD_BANK
	WREG	( MS_BUS_RIU_ADDR + (RIU_BANK_SDIO0<<9) + (0x24<<2) ), ((SDIO_CD_OFFSET<<8)|((SDIO_FAST_CONNECT<<7)&0x80)|((SDIO_PAD_CONFIG<<3)&0x78)|(SDIO_CD_BIT&0x07))
	WREG	( MS_BUS_RIU_ADDR + (RIU_BANK_SDIO0<<9) + (0x25<<2) ), SDIO_PC_BANK
	WREG	( MS_BUS_RIU_ADDR + (RIU_BANK_SDIO0<<9) + (0x26<<2) ), ((SDIO_PC_OFFSET<<8)|(SDIO_PC_BIT&0x07)|((SDIO_IO_VOLT_TYPE<<3)&0x18))
	WREG	( MS_BUS_RIU_ADDR + (RIU_BANK_SDIO0<<9) + (0x27<<2) ), SDIO_WP_BANK
	WREG_B	( MS_BUS_RIU_ADDR + (RIU_BANK_SDIO0<<9) + (0x28<<2) ), (SDIO_WP_BIT&0x07)
	WREG_B	( MS_BUS_RIU_ADDR + (RIU_BANK_SDIO0<<9) + (0x0E<<2) + 1), SDIO_WP_OFFSET
	WREG	( MS_BUS_RIU_ADDR + (RIU_BANK_SDIO0<<9) + (0x0C<<2) ), 0x0000 // disable reg_chk_cmd

        bx      lr
#endif

//-------------------------------------------------------------------------------------------------
// BootRom_InitVid
// @param  None
// @return None
// @note None
//-------------------------------------------------------------------------------------------------
    .global     BootRom_InitVid
BootRom_InitVid:

    push        {lr}
    //Disable All-Pad-In
    ldr         r1, =(MS_BUS_RIU_ADDR + (0x101e00 << 1))
    ldr         r0, [r1, #(0xa0 << 1)]
    bic         r0, r0, #0x8000
    str         r0, [r1, #(0xa0 << 1)]

    // DVFS dummy (8bit mode)
    // 0x1005_0E[15:0] => tsensor shift
    // 0x1005_0C[9:0]  => sar vbe value
    // 0x1005_0A[1:0]  => cpu power type (0:SS/2:FF)
    // 0x1005_0A[3:2]  => core power type (0:SS/2:FF)

    // ====== tsenser vbe reference detect ======
    // bank5E[20:29]
    // ==========================================

    // ====== core power type detect ======

    // total sidd           -> r2: bank6d[21:12]
    // gpu osc              -> r5: bank53[29:20]

    // if r2 <= total sidd threshold OR
    //    r5 <= gpu osc threshold OR
    // then SS Core Power
    // else FF Core Power

    // ====================================

    // ======  cpu power type detect ======

    // cpu osc              -> r3: bank6d[11:2]
    // cpu sidd             -> r4: bank53[9:0]

    // if r3 <= cpu osc threshold OR
    //    r4 <= cpu sidd threshold
    // then SS Cpu Power
    // else FF Cpu Power

    // ====================================

    // pm sar vbe
    ldr         r1, =(MS_BUS_RIU_ADDR + (0x002000 << 1))
    ldr         r0, =0x0178
    str         r0, [r1, #(0x50 << 1)]
    ldr         r0, =0x2178
    str         r0, [r1, #(0x50 << 1)]

PM_VBE_Detect:
    ldr         r0, [r1, #(0x50 << 1)]
    and         r0, r0, #(0x0001 << 13)
    cmp         r0, #0
    beq         PM_VBE_Detect

    ldr         r0, [r1, #(0x5A << 1)]
    lsr         r0, r0, #4
    bic         r0, r0, #(0xFC00)

    // store vbe trim value to dummy
    ldr         r1, =(MS_BUS_RIU_ADDR + (DVFS_INFO_BANK << 1))
    str         r0, [r1, #(DVFS_INFO_SAR_VBE_VAL_REG << 1)]

    // store tsenser shift to dummy
    ldr         r0, =CONFIG_TSENSOR_SHIFT
    str         r0, [r1, #(DVFS_INFO_TSENSOR_SHIFT_REG << 1)]

    // Set default power type (all ss)
    ldr         r1, =(MS_BUS_RIU_ADDR + (DVFS_INFO_BANK << 1))
    ldr         r0, [r1, #(DVFS_INFO_CHIP_TYPE_REG << 1)]
    bic         r0, r0, #(0xF)
    str         r0, [r1, #(DVFS_INFO_CHIP_TYPE_REG << 1)]

    ldr         r9, =0x3ff

    ldr         r1, =(MS_BUS_RIU_ADDR + (0x002000 << 1))
    ldr         r0, =0x01B4
    str         r0, [r1, #(0x50 << 1)]
    ldr         r0, =0x21B4
    str         r0, [r1, #(0x50 << 1)]

BootRom_InitVid_ReadEfuse_0:

    ldr         r0, [r1, #(0x50 << 1)]
    and         r0, r0, #(0x0001 << 13)
    cmp         r0, #0
    bne         BootRom_InitVid_ReadEfuse_0

    ldr         r6, [r1, #(0x58 << 1)]
    ldr         r7, [r1, #(0x5a << 1)]
    mov         r7, r7, lsl #16
    orr         r0, r6, r7

#if defined(CONFIG_ONEBIN_GET_MODEL_ENABLE)
    mov         r7, r0

    push        {r2}
    push        {r3}
    push        {r4}
    push        {r5}
    push        {r7}
    bl          BootRom_Get_model_ID
    pop        {r7}
    pop         {r5}
    pop         {r4}
    pop         {r3}
    pop         {r2}

    cmp         r0, #0
    beq         BootRom_InitVid_ReadEfuse_0_2727 //(r0=0, ie, Model0, 27*27), (r0=1, ie, Model1, 25*22)

BootRom_InitVid_ReadEfuse_0_2522:
    mov         r0, r7
//support one bin using 4 setting
#if defined(CONFIG_SIDD_THRESHOLD_2522)
    // r2: CPU+CORE SIDD Value
    lsr         r2, r0, #12
    and         r2, r2, r9
    cmp         r2, #0
    beq         BootRom_InitVid_Exit
#endif

#if defined(CONFIG_OSC_THRESHOLD_CPU_2522)
    lsr         r3, r0, #2
    and         r3, r3, r9
    cmp         r3, #0
    beq         BootRom_InitVid_Exit
#endif

    b           BootRom_InitVid_ReadEfuse_0_Done

BootRom_InitVid_ReadEfuse_0_2727:
    mov         r0, r7
#if defined(CONFIG_SIDD_THRESHOLD)
    // r2: CPU+CORE SIDD Value
    lsr         r2, r0, #12
    and         r2, r2, r9
    cmp         r2, #0
    beq         BootRom_InitVid_Exit
#endif

#if defined(CONFIG_OSC_THRESHOLD_CPU)
    lsr         r3, r0, #2
    and         r3, r3, r9
    cmp         r3, #0
    beq         BootRom_InitVid_Exit
#endif

    b           BootRom_InitVid_ReadEfuse_0_Done

#else
//not support one bin
#if defined(CONFIG_SIDD_THRESHOLD_CPU_2522)
//4 setting
#if defined(CONFIG_SIDD_THRESHOLD_2522)
    // r2: CPU+CORE SIDD Value
    lsr         r2, r0, #12
    and         r2, r2, r9
    cmp         r2, #0
    beq         BootRom_InitVid_Exit
#endif

#if defined(CONFIG_OSC_THRESHOLD_CPU_2522)
    lsr         r3, r0, #2
    and         r3, r3, r9
    cmp         r3, #0
    beq         BootRom_InitVid_Exit
#endif
#else
//3 setting
#if defined(CONFIG_SIDD_THRESHOLD)
    // r2: CPU+CORE SIDD Value
    lsr         r2, r0, #12
    and         r2, r2, r9
    cmp         r2, #0
    beq         BootRom_InitVid_Exit
#endif

#if defined(CONFIG_OSC_THRESHOLD_CPU)
    lsr         r3, r0, #2
    and         r3, r3, r9
    cmp         r3, #0
    beq         BootRom_InitVid_Exit
#endif
#endif
#endif

BootRom_InitVid_ReadEfuse_0_Done:

    ldr         r1, =(MS_BUS_RIU_ADDR + (0x002000 << 1))
    ldr         r0, =0x014c
    str         r0, [r1, #(0x50 << 1)]
    ldr         r0, =0x214c
    str         r0, [r1, #(0x50 << 1)]

BootRom_InitVid_ReadEfuse_1:

    ldr         r0, [r1, #(0x50 << 1)]
    and         r0, r0, #(0x0001 << 13)
    cmp         r0, #0
    bne         BootRom_InitVid_ReadEfuse_1

    ldr         r6, [r1, #(0x58 << 1)]
    ldr         r7, [r1, #(0x5a << 1)]
    mov         r7, r7, lsl #16
    orr         r0, r6, r7

#if defined(CONFIG_ONEBIN_GET_MODEL_ENABLE)
    mov         r7, r0

    push        {r2}
    push        {r3}
    push        {r4}
    push        {r5}
    push        {r7}
    bl          BootRom_Get_model_ID
    pop        {r7}
    pop         {r5}
    pop         {r4}
    pop         {r3}
    pop         {r2}

    cmp         r0, #0
    beq          BootRom_InitVid_ReadEfuse_1_2727 //(r0=0, ie, Model0, 27*27), (r0=1, ie, Model1, 25*22)

BootRom_InitVid_ReadEfuse_1_2522:
    mov         r0, r7
//support one bin using 4 setting
#if defined(CONFIG_SIDD_THRESHOLD_CPU_2522)
    // r4: CPU SIDD Value
    and         r4, r0, r9
    cmp         r4, #0
    beq         BootRom_InitVid_Exit
#endif

#if defined(CONFIG_OSC_THRESHOLD_GPU_2522)
    // r5: GPU OSC value
    lsr         r5, r0, #20
    and         r5, r5, r9
    cmp         r5, #0
    beq         BootRom_InitVid_Exit
#endif

    b           BootRom_InitVid_ReadEfuse_1_Done

BootRom_InitVid_ReadEfuse_1_2727:
    mov         r0, r7
#if defined(CONFIG_SIDD_THRESHOLD_CPU)
    // r4: CPU SIDD Value
    and         r4, r0, r9
    cmp         r4, #0
    beq         BootRom_InitVid_Exit
#endif

#if defined(CONFIG_OSC_THRESHOLD_GPU)
    // r5: GPU OSC value
    lsr         r5, r0, #20
    and         r5, r5, r9
    cmp         r5, #0
    beq         BootRom_InitVid_Exit
#endif


    b           BootRom_InitVid_ReadEfuse_1_Done

#else
//not support one bin
#if defined(CONFIG_SIDD_THRESHOLD_CPU_2522)
#if defined(CONFIG_SIDD_THRESHOLD_CPU_2522)
    // r4: CPU SIDD Value
    and         r4, r0, r9
    cmp         r4, #0
    beq         BootRom_InitVid_Exit
#endif

#if defined(CONFIG_OSC_THRESHOLD_GPU_2522)
    // r5: GPU OSC value
    lsr         r5, r0, #20
    and         r5, r5, r9
    cmp         r5, #0
    beq         BootRom_InitVid_Exit
#endif
#else
#if defined(CONFIG_SIDD_THRESHOLD_CPU)
    // r4: CPU SIDD Value
    and         r4, r0, r9
    cmp         r4, #0
    beq         BootRom_InitVid_Exit
#endif

#if defined(CONFIG_OSC_THRESHOLD_GPU)
    // r5: GPU OSC value
    lsr         r5, r0, #20
    and         r5, r5, r9
    cmp         r5, #0
    beq         BootRom_InitVid_Exit
#endif
#endif
#endif

BootRom_InitVid_ReadEfuse_1_Done:

//============================================================================
#if defined(CONFIG_ONEBIN_GET_MODEL_ENABLE)
    push        {r2}
    push        {r3}
    push        {r4}
    push        {r5}
    bl          BootRom_Get_model_ID
    pop         {r5}
    pop         {r4}
    pop         {r3}
    pop         {r2}
    cmp         r0, #0
    beq         BootRom_InitVid_2727 //(r0=0, ie, Model0, 27*27), (r0=1, ie, Model1, 25*22)

BootRom_InitVid_2522:
    #if defined(CONFIG_SIDD_THRESHOLD_2522)
    ldr         r6, =CONFIG_SIDD_THRESHOLD_2522
    cmp         r2, r6
    bls         BootRom_InitVid_SetVDDC_SS
    #endif

    #if defined(CONFIG_OSC_THRESHOLD_GPU_2522)
    ldr         r6, =CONFIG_OSC_THRESHOLD_GPU_2522
    cmp         r5, r6
    bls         BootRom_InitVid_SetVDDC_SS
    #endif

    #if defined(CONFIG_OSC_THRESHOLD_CPU_2522)
    ldr         r6, =CONFIG_OSC_THRESHOLD_CPU_2522
    cmp         r3, r6
    bls         BootRom_InitVid_SetVDDC_SS
    #endif

    #if defined(CONFIG_SIDD_THRESHOLD_CPU_2522)
    ldr         r6, =CONFIG_SIDD_THRESHOLD_CPU_2522
    cmp         r4, r6
    bls         BootRom_InitVid_SetVDDC_SS
    #endif

    b           BootRom_InitVid_SetVDDC_FF

BootRom_InitVid_2727:
    #if defined(CONFIG_SIDD_THRESHOLD)
    ldr         r6, =CONFIG_SIDD_THRESHOLD
    cmp         r2, r6
    bls         BootRom_InitVid_SetVDDC_SS
    #endif

    #if defined(CONFIG_OSC_THRESHOLD_GPU)
    ldr         r6, =CONFIG_OSC_THRESHOLD_GPU
    cmp         r5, r6
    bls         BootRom_InitVid_SetVDDC_SS
    #endif

    #if defined(CONFIG_OSC_THRESHOLD_CPU)
    ldr         r6, =CONFIG_OSC_THRESHOLD_CPU
    cmp         r3, r6
    bls         BootRom_InitVid_SetVDDC_SS
    #endif

    b           BootRom_InitVid_SetVDDC_FF

#else

#if defined(CONFIG_SIDD_THRESHOLD_CPU_2522)
#if defined(CONFIG_SIDD_THRESHOLD_2522)
    ldr         r6, =CONFIG_SIDD_THRESHOLD_2522
    cmp         r2, r6
    bls         BootRom_InitVid_SetVDDC_SS
    #endif

    #if defined(CONFIG_OSC_THRESHOLD_GPU_2522)
    ldr         r6, =CONFIG_OSC_THRESHOLD_GPU_2522
    cmp         r5, r6
    bls         BootRom_InitVid_SetVDDC_SS
    #endif

    #if defined(CONFIG_OSC_THRESHOLD_CPU_2522)
    ldr         r6, =CONFIG_OSC_THRESHOLD_CPU_2522
    cmp         r3, r6
    bls         BootRom_InitVid_SetVDDC_SS
    #endif

    #if defined(CONFIG_SIDD_THRESHOLD_CPU_2522)
    ldr         r6, =CONFIG_SIDD_THRESHOLD_CPU_2522
    cmp         r4, r6
    bls         BootRom_InitVid_SetVDDC_SS
    #endif

    b           BootRom_InitVid_SetVDDC_FF
#else
    #if defined(CONFIG_SIDD_THRESHOLD)
    ldr         r6, =CONFIG_SIDD_THRESHOLD
    cmp         r2, r6
    bls         BootRom_InitVid_SetVDDC_SS
    #endif

    #if defined(CONFIG_OSC_THRESHOLD_GPU)
    ldr         r6, =CONFIG_OSC_THRESHOLD_GPU
    cmp         r5, r6
    bls         BootRom_InitVid_SetVDDC_SS
    #endif

    #if defined(CONFIG_OSC_THRESHOLD_CPU)
    ldr         r6, =CONFIG_OSC_THRESHOLD_CPU
    cmp         r3, r6
    bls         BootRom_InitVid_SetVDDC_SS
    #endif

    b           BootRom_InitVid_SetVDDC_FF
#endif

#endif

BootRom_InitVid_SetVDDC_FF:
    //Set VDDC for FF Corner Chip
    ldr         r1, =(MS_BUS_RIU_ADDR + (0x002e00 << 1)) //set VID0 input
    ldr         r0, [r1, #(0x84 << 1)]
    bic         r0, r0, #0x3
    orr         r0, r0, #0x2
    str         r0, [r1, #(0x84 << 1)]

    // Set core powre type dummy
    ldr         r1, =(MS_BUS_RIU_ADDR + (DVFS_INFO_BANK << 1))
    ldr         r0, [r1, #(DVFS_INFO_CHIP_TYPE_REG << 1)]
#if defined(CONFIG_MTK_PACKAGE)
	bic         r0, r0, #(0x03 << 2)
	orr         r0, r0, #(0x02 << 2)
#else
    bic         r0, r0, #(0x0F)
    orr         r0, r0, #(0x0A)
#endif
    str         r0, [r1, #(DVFS_INFO_CHIP_TYPE_REG << 1)]

    b           BootRom_InitVid_SetVDDC_Exit

BootRom_InitVid_SetVDDC_SS:
    // Set VDDC for SS Corner Chip
    ldr         r1, =(MS_BUS_RIU_ADDR + (0x002e00 << 1)) //set VID0 output low
    ldr         r0, [r1, #(0x84 <<1)]
    bic         r0, r0, #0x3
    str         r0, [r1, #(0x84 << 1)]

    // Set core powre type dummy
    ldr         r1, =(MS_BUS_RIU_ADDR + (DVFS_INFO_BANK << 1))
    ldr         r0, [r1, #(DVFS_INFO_CHIP_TYPE_REG << 1)]
#if defined(CONFIG_MTK_PACKAGE)
	bic         r0, r0, #(0x03 << 2)
#else
    bic         r0, r0, #(0x0F)
#endif
    str         r0, [r1, #(DVFS_INFO_CHIP_TYPE_REG << 1)]

BootRom_InitVid_SetVDDC_Exit:
#if defined(CONFIG_MTK_PACKAGE)

#if defined(CONFIG_ONEBIN_GET_MODEL_ENABLE)
    push        {r2}
    push        {r3}
    push        {r4}
    push        {r5}
    bl          BootRom_Get_model_ID
    pop         {r5}
    pop         {r4}
    pop         {r3}
    pop         {r2}
    cmp         r0, #0
    beq         BootRom_InitVid_SetVDDC_Exit_2727_CPU //(r0=0, ie, Model0, 27*27), (r0=1, ie, Model1, 25*22)

BootRom_InitVid_SetVDDC_Exit_2522_CPU:
    #if defined(CONFIG_SIDD_THRESHOLD_2522)
    ldr         r6, =CONFIG_SIDD_THRESHOLD_2522
    cmp         r2, r6
    bls         BootRom_InitVid_SetVDDC_CPU_SS
    #endif

    #if defined(CONFIG_OSC_THRESHOLD_GPU_2522)
    ldr         r6, =CONFIG_OSC_THRESHOLD_GPU_2522
    cmp         r5, r6
    bls         BootRom_InitVid_SetVDDC_CPU_SS
    #endif

    #if defined(CONFIG_OSC_THRESHOLD_CPU_2522)
    ldr         r6, =CONFIG_OSC_THRESHOLD_CPU_2522
    cmp         r3, r6
    bls         BootRom_InitVid_SetVDDC_CPU_SS
    #endif

    #if defined(CONFIG_SIDD_THRESHOLD_CPU_2522)
    ldr         r6, =CONFIG_SIDD_THRESHOLD_CPU_2522
    cmp         r4, r6
    bls         BootRom_InitVid_SetVDDC_CPU_SS
    #endif

    b           BootRom_InitVid_SetCPU_TYPE

BootRom_InitVid_SetVDDC_Exit_2727_CPU:
#if defined(CONFIG_OSC_THRESHOLD_CPU)
    ldr         r6, =CONFIG_OSC_THRESHOLD_CPU
    cmp         r3, r6
    bls         BootRom_InitVid_SetVDDC_CPU_SS
#endif
#if defined(CONFIG_SIDD_THRESHOLD_CPU)
    ldr         r6, =CONFIG_SIDD_THRESHOLD_CPU
    cmp         r4, r6
    bls         BootRom_InitVid_SetVDDC_CPU_SS
#endif

    b           BootRom_InitVid_SetCPU_TYPE

#else

#if defined(CONFIG_SIDD_THRESHOLD_CPU_2522)
    #if defined(CONFIG_SIDD_THRESHOLD_2522)
    ldr         r6, =CONFIG_SIDD_THRESHOLD_2522
    cmp         r2, r6
    bls         BootRom_InitVid_SetVDDC_CPU_SS
    #endif

    #if defined(CONFIG_OSC_THRESHOLD_GPU_2522)
    ldr         r6, =CONFIG_OSC_THRESHOLD_GPU_2522
    cmp         r5, r6
    bls         BootRom_InitVid_SetVDDC_CPU_SS
    #endif

    #if defined(CONFIG_OSC_THRESHOLD_CPU_2522)
    ldr         r6, =CONFIG_OSC_THRESHOLD_CPU_2522
    cmp         r3, r6
    bls         BootRom_InitVid_SetVDDC_CPU_SS
    #endif

    #if defined(CONFIG_SIDD_THRESHOLD_CPU_2522)
    ldr         r6, =CONFIG_SIDD_THRESHOLD_CPU_2522
    cmp         r4, r6
    bls         BootRom_InitVid_SetVDDC_CPU_SS
    #endif

    b           BootRom_InitVid_SetCPU_TYPE

#else

#if defined(CONFIG_OSC_THRESHOLD_CPU)
    ldr         r6, =CONFIG_OSC_THRESHOLD_CPU
    cmp         r3, r6
    bls         BootRom_InitVid_SetVDDC_CPU_SS
#endif
#if defined(CONFIG_SIDD_THRESHOLD_CPU)
    ldr         r6, =CONFIG_SIDD_THRESHOLD_CPU
    cmp         r4, r6
    bls         BootRom_InitVid_SetVDDC_CPU_SS
#endif

    b           BootRom_InitVid_SetCPU_TYPE

#endif

#endif

BootRom_InitVid_SetCPU_TYPE:
    // Set cpu powre type dummy
    ldr         r1, =(MS_BUS_RIU_ADDR + (DVFS_INFO_BANK << 1))
    ldr         r0, [r1, #(DVFS_INFO_CHIP_TYPE_REG << 1)]
	bic         r0, r0, #(0x03)
	orr         r0, r0, #(0x02)
    str         r0, [r1, #(DVFS_INFO_CHIP_TYPE_REG << 1)]
	b           BootRom_InitVid_Exit
BootRom_InitVid_SetVDDC_CPU_SS:
    ldr         r1, =(MS_BUS_RIU_ADDR + (DVFS_INFO_BANK << 1))
    ldr         r0, [r1, #(DVFS_INFO_CHIP_TYPE_REG << 1)]
	bic         r0, r0, #(0x03)
    str         r0, [r1, #(DVFS_INFO_CHIP_TYPE_REG << 1)]
#endif
BootRom_InitVid_Exit:
    pop         {lr}
    bx          lr

//-------------------------------------------------------------------------------------------------
// BootRom_InitTimer
// @param
// @return None
// @note
//-------------------------------------------------------------------------------------------------
    .global     BootRom_InitTimer
BootRom_InitTimer:

    ldr         r1, =(MS_BUS_RIU_ADDR + (0x003000 << 1))
    ldr         r0, =0xffff
    str         r0, [r1, #(0x24 << 1)]
    ldr         r0, =0xffff
    str         r0, [r1, #(0x26 << 1)]
    ldr         r0, =0xffff
    str         r0, [r1, #(0x44 << 1)]
    ldr         r0, =0xffff
    str         r0, [r1, #(0x46 << 1)]
    ldr         r0, =0x0000
    str         r0, [r1, #(0x20 << 1)]
    ldr         r0, =0x0001
    str         r0, [r1, #(0x20 << 1)]
    ldr         r0, =0x0000
    str         r0, [r1, #(0x40 << 1)]
    ldr         r0, =0x0001
    str         r0, [r1, #(0x40 << 1)]

    bx          lr

#ifdef CONFIG_MSTAR_EFUSE_ENABLE
//-------------------------------------------------------------------------------------------------
// BootRom_InitEfuse
// @param
// @return None
// @note
//-------------------------------------------------------------------------------------------------
    .global     BootRom_InitEfuse
BootRom_InitEfuse:

    mov         r12, lr

    //Set eFuse Redundancy bit
    ldr         r1, =(MS_BUS_RIU_ADDR + (0x002000 << 1))
    ldr         r0, =0x0004
    str         r0, [r1, #(0x00 << 1)]
    str         r0, [r1, #(0x26 << 1)]

#ifdef CONFIG_MSTAR_EFUSE_VIDEO_ATOP
    //Initial Video ATOP Trimming Control Setting
    bl          BootRom_InitVideoAtopTrimmingControl
#endif

#ifdef CONFIG_MSTAR_EFUSE_MHL_ECBUS_ATOP
    //Initial MHL E-/C-Bus ATOP Trimming Control Setting
    bl          BootRom_InitMhlEcbusAtopTrimmingControl
#endif

#ifdef CONFIG_MSTAR_EFUSE_MOD_ATOP
    //Initial MOD Trimming Control Setting
    bl          BootRom_InitModAtopTrimmingControl
#endif

#ifdef CONFIG_MSTAR_EFUSE_ETH_ATOP
    //Initial ETHERNET ATOP Trimming Control Setting
    bl          BootRom_InitEthAtopTrimmingControl
#endif

#ifdef CONFIG_MSTAR_EFUSE_USB_XCVR
    //Initial USB XCVR Trimming Control Setting
    bl          BootRom_InitUsbXcvrTrimmingControl
#endif

#ifdef CONFIG_MSTAR_EFUSE_USB3_XCVR
    //Initial USB XCVR Trimming Control Setting
    bl          BootRom_InitUsb3XcvrTrimmingControl
#endif

#ifdef CONFIG_MSTAR_EFUSE_PM_SAR_ATOP
    //Initial PM SAR ATOP Trimming Control Setting
    bl          BootRom_InitPmSarAtopTrimmingControl
#endif

#ifdef CONFIG_MSTAR_EFUSE_CBUS
    //Initial CBUS Trimming Control Setting
    bl          BootRom_InitCbusTrimmingControl
#endif

#ifdef CONFIG_MSTAR_EFUSE_MHL_COMBO_ATOP
    //Initial MHL Combo ATOP Trimming Control Setting
    bl          BootRom_InitMhlComboAtopTrimmingControl
#endif

#ifdef CONFIG_MSTAR_EFUSE_HDMI2RX_ATOP
    //Initial HDMI2RXDFE Trimming Control Setting
    bl          BootRom_InitHDMI2RXDFETrimmingControl
    //Initial HDMI2RX Trimming Control Setting
    bl          BootRom_InitHDMI2RXTrimmingControl
#endif

#ifdef CONFIG_MSTAR_EFUSE_EARC_TX_ATOP
    //Initial EARC Tx ATOP Trimming Control Setting
    bl          BootRom_InitEarcTxAtopTrimmingControl
#endif

#ifdef CONFIG_MSTAR_EFUSE_HPD
    //Initial HPD Trimming Control Setting
    bl          BootRom_InitHpdTrimmingControl
#endif

#ifdef CONFIG_MSTAR_EFUSE_CEC
    //Initial CEC Trimming Control Setting
    bl          BootRom_InitCecTrimmingControl
#endif

#ifdef CONFIG_MSTAR_EFUSE_DEMOD_ATOP
    //Initial Demod ATOP Trimming Control Setting
    bl          BootRom_InitDemodAtopTrimmingControl
#endif

#ifdef CONFIG_MSTAR_EFUSE_AUSDM_ATOP
    //Initial Demod ATOP Trimming Control Setting
    bl          BootRom_InitAusdmAtopTrimmingControl
#endif

#ifdef CONFIG_MSTAR_EFUSE_ARC
    //Initial ARC Trimming Control Setting
    bl          BootRom_InitArcTrimmingControl
#endif

#ifdef CONFIG_MSTAR_EFUSE_ADCPLL
    //Initial Demod ADCPLL Trimming Control Setting
    bl          BootRom_InitAdcPllTrimmingControl
#endif

    mov         lr, r12
    bx          lr
#endif

#ifdef CONFIG_MSTAR_EFUSE_VIDEO_ATOP
//-------------------------------------------------------------------------------------------------
// BootRom_InitVideoAtopTrimmingControl
// @param
// @return None
// @note
//-------------------------------------------------------------------------------------------------
    .global     BootRom_InitVideoAtopTrimmingControl
BootRom_InitVideoAtopTrimmingControl:

    //Get Trim Value of Video ATOP in eFuse
    ldr         r1, =(MS_BUS_RIU_ADDR + (0x002000 << 1))
    ldr         r0, =0x0130
    str         r0, [r1, #(0x50 << 1)]
    ldr         r0, =0x2130
    str         r0, [r1, #(0x50 << 1)]

BootRom_ReadEfuse_VideoAtopLoop:

    ldr         r0, [r1, #(0x50 << 1)]
    and         r0, r0, #(0x0001 << 13)
    cmp         r0, #0
    bne         BootRom_ReadEfuse_VideoAtopLoop

    ldr         r2, [r1, #(0x58 << 1)]
    ldr         r3, [r1, #(0x5a << 1)]
    mov         r3, r3, lsl #16
    orr         r0, r2, r3

    //Bandgap voltage trimming
    //Activateefuse
    and         r2, r0, #(0x1 << 7)
    cmp         r2, #0
    beq         BootRom_InitVideoAtopTrimmingControl_BandgapVoltageTrimming_Exit

    and         r4, r0, #(0x1F << 0)
    lsl         r4, r4, #8

    ldr         r1, =(MS_BUS_RIU_ADDR + (0x102500 << 1))
    ldr         r2, [r1, #(0xB6 << 1)]
    ldr         r3, =(0x1F << 8)
    bic         r2, r2, r3
    orr         r2, r2, r4
    str         r2, [r1, #(0xB6 << 1)]  //0x1025_B6[12:8]

    orr         r2, r2, #(0x01 << 13)
    str         r2, [r1, #(0xB6 << 1)]  //0x1025_B6[13] =1'b1

    ldr         r1, =(MS_BUS_RIU_ADDR + (0x103D00 << 1))
    ldr         r2, [r1, #(0x20 << 1)]
    orr         r2, r2, #(0x01 << 10)
    str         r2, [r1, #(0x20 << 1)]  //0x103D_20[10]=1'b1

BootRom_InitVideoAtopTrimmingControl_BandgapVoltageTrimming_Exit:

#if defined(CONFIG_MSTAR_EFUSE_VIDEO_ATOP_FULL_CURRENT)

    //IDAC_cur_full
    //Activateefuse
    and         r2, r0, #(0x1 << 15)
    cmp         r2, #0
    beq         BootRom_InitVideoAtopTrimmingControlExit_Full_current

    and         r4, r0, #(0x7F << 8)
    lsr         r4, r4, #8

    ldr         r1, =(MS_BUS_RIU_ADDR + (0x103D00 << 1))
    ldr         r2, [r1, #(0x10 << 1)]
    ldr         r3, =(0x0F << 12)
    bic         r2, r2, r3              //0x103D_10[15:12] = 4'b0000

    ldr         r3, =(0x7F << 0)
    bic         r2, r2, r3
    orr         r2, r2, r4
    str         r2, [r1, #(0x10 << 1)]  //0x103D_10[6:0]

    ldr         r1, =(MS_BUS_RIU_ADDR + (0x103D00 << 1))
    ldr         r2, [r1, #(0x20 << 1)]
    ldr         r3, =(0x01 << 10)
    bic         r2, r2, r3
    str         r2, [r1, #(0x20 << 1)]  //0x103D_20[10]=1'b0

BootRom_InitVideoAtopTrimmingControlExit_Full_current:

#elif defined(CONFIG_MSTAR_EFUSE_VIDEO_ATOP_ONE_HALF_CURRENT)

    //IDAC_cur_half
    //Activateefuse
    and         r2, r0, #(0x1 << 23)
    cmp         r2, #0
    beq         BootRom_InitVideoAtopTrimmingControlExit_Half_Current

    and         r4, r0, #(0x7F << 16)
    lsr         r4, r4, #16

    ldr         r1, =(MS_BUS_RIU_ADDR + (0x103D00 << 1))
    ldr         r2, [r1, #(0x10 << 1)]
    ldr         r3, =(0x0F << 12)
    bic         r2, r2, r3
    ldr         r3, =(0x02 << 12)
    orr         r2, r2, r3              //0x103D_10[15:12] = 4'b0010

    ldr         r3, =(0x7F << 0)
    bic         r2, r2, r3
    orr         r2, r2, r4
    str         r2, [r1, #(0x10 << 1)]  //0x103D_10[6:0]

    ldr         r1, =(MS_BUS_RIU_ADDR + (0x103D00 << 1))
    ldr         r2, [r1, #(0x20 << 1)]
    ldr         r3, =(0x01 << 10)
    bic         r2, r2, r3
    str         r2, [r1, #(0x20 << 1)]  //0x103D_20[10]=1'b0

BootRom_InitVideoAtopTrimmingControlExit_Half_Current:

#else //CONFIG_MSTAR_EFUSE_VIDEO_ATOP_ONE_QUARTER_CURRENT

    //IDAC_cur_quar
    //Activateefuse
    and         r2, r0, #(0x1 << 31)
    cmp         r2, #0
    beq         BootRom_InitVideoAtopTrimmingControlExit_Quarter_Current

    and         r4, r0, #(0x7F << 24)
    lsr         r4, r4, #24

    ldr         r1, =(MS_BUS_RIU_ADDR + (0x103D00 << 1))
    ldr         r2, [r1, #(0x10 << 1)]
    ldr         r3, =(0x0F << 12)
    bic         r2, r2, r3
    ldr         r3, =(0x0a << 12)
    orr         r2, r2, r3              //0x103D_10[15:12] = 4'b1010

    ldr         r3, =(0x7F << 0)
    bic         r2, r2, r3
    orr         r2, r2, r4
    str         r2, [r1, #(0x10 << 1)]  //0x103D_10[6:0]

    ldr         r1, =(MS_BUS_RIU_ADDR + (0x103D00 << 1))
    ldr         r2, [r1, #(0x20 << 1)]
    ldr         r3, =(0x01 << 10)
    bic         r2, r2, r3
    str         r2, [r1, #(0x20 << 1)]  0x103D_20[10]=1'b0

BootRom_InitVideoAtopTrimmingControlExit_Quarter_Current:

#endif

    bx          lr
#endif

#ifdef CONFIG_MSTAR_EFUSE_DEMOD_ATOP
//-------------------------------------------------------------------------------------------------
// BootRom_InitDemodAtopTrimmingControl
// @param
// @return None
// @note
//-------------------------------------------------------------------------------------------------
    .global     BootRom_InitDemodAtopTrimmingControl
BootRom_InitDemodAtopTrimmingControl:

    //Get Trim Value of Demod ATOP in eFuse
    ldr         r1, =(MS_BUS_RIU_ADDR + (0x002000 << 1))
    ldr         r0, =0x017c
    str         r0, [r1, #(0x50 << 1)]
    ldr         r0, =0x217c
    str         r0, [r1, #(0x50 << 1)]

BootRom_ReadEfuse_DemodAtopLoop:

    ldr         r0, [r1, #(0x50 << 1)]
    and         r0, r0, #(0x0001 << 13)
    cmp         r0, #0
    bne         BootRom_ReadEfuse_DemodAtopLoop

    ldr         r2, [r1, #(0x58 << 1)]
    ldr         r3, [r1, #(0x5a << 1)]
    mov         r3, r3, lsl #16
    orr         r0, r2, r3

    //DEMOD_vol_bgap voltage trimming
    //Activateefuse
    and         r2, r0, #(0x1 << 7)
    cmp         r2, #0
    beq         BootRom_InitDemodAtopTrimmingControl_BgapVoltageTrimming_Exit

    and         r4, r0, #(0x1F << 0)

    ldr         r1, =(MS_BUS_RIU_ADDR + (0x112800 << 1))
    ldr         r2, [r1, #(0x8C << 1)]
    ldr         r3, =(0x1F << 0)
    bic         r2, r2, r3
    orr         r2, r2, r4
    str         r2, [r1, #(0x8C << 1)]  //0x1128_8C[4:0]

BootRom_InitDemodAtopTrimmingControl_BgapVoltageTrimming_Exit:

    bx          lr
#endif

#ifdef CONFIG_MSTAR_EFUSE_AUSDM_ATOP
//-------------------------------------------------------------------------------------------------
// BootRom_InitDemodAtopTrimmingControl
// @param
// @return None
// @note
//-------------------------------------------------------------------------------------------------
    .global     BootRom_InitAusdmAtopTrimmingControl
BootRom_InitAusdmAtopTrimmingControl:

    //Get Trim Value of AUSDM ATOP in eFuse
    ldr         r1, =(MS_BUS_RIU_ADDR + (0x002000 << 1))
    ldr         r0, =0x0134
    str         r0, [r1, #(0x50 << 1)]
    ldr         r0, =0x2134
    str         r0, [r1, #(0x50 << 1)]

BootRom_ReadEfuse_AusdmAtopLoop:

    ldr         r0, [r1, #(0x50 << 1)]
    and         r0, r0, #(0x0001 << 13)
    cmp         r0, #0
    bne         BootRom_ReadEfuse_AusdmAtopLoop

    ldr         r2, [r1, #(0x58 << 1)]
    ldr         r3, [r1, #(0x5a << 1)]
    mov         r3, r3, lsl #16
    orr         r0, r2, r3

    //AUSDM_vol_ref voltage trimming
    //Activateefuse
    and         r2, r0, #(0x1 << 6)
    cmp         r2, #0
    beq         BootRom_InitAusdmAtopTrimmingControl_RefVoltageTrimming_Exit

    and         r4, r0, #(0x3F << 0)
    lsl         r4, r4, #8

    ldr         r1, =(MS_BUS_RIU_ADDR + (0x112C00 << 1))
    ldr         r2, [r1, #(0xF6 << 1)]
    ldr         r3, =(0x3F << 8)
    bic         r2, r2, r3
    orr         r2, r2, r4
    str         r2, [r1, #(0xF6 << 1)]  //0x112C_F6[13:8]

BootRom_InitAusdmAtopTrimmingControl_RefVoltageTrimming_Exit:

    bx          lr
#endif

#ifdef CONFIG_MSTAR_EFUSE_MHL_COMBO_ATOP
//-------------------------------------------------------------------------------------------------
// BootRom_InitMhlComboAtopTrimmingControl
// @param
// @return None
// @note
//-------------------------------------------------------------------------------------------------
    .global     BootRom_InitMhlComboAtopTrimmingControl
BootRom_InitMhlComboAtopTrimmingControl:

    bx          lr
#endif

#ifdef CONFIG_MSTAR_EFUSE_MHL_ECBUS_ATOP
//-------------------------------------------------------------------------------------------------
// BootRom_InitMhlEcbusAtopTrimmingControl
// @param
// @return None
// @note
//-------------------------------------------------------------------------------------------------
    .global     BootRom_InitMhlEcbusAtopTrimmingControl
BootRom_InitMhlEcbusAtopTrimmingControl:

    bx          lr
#endif

#ifdef CONFIG_MSTAR_EFUSE_MOD_ATOP
//-------------------------------------------------------------------------------------------------
// BootRom_InitModAtopTrimmingControl
// @param
// @return None
// @note
//-------------------------------------------------------------------------------------------------
    .global     BootRom_InitModAtopTrimmingControl
BootRom_InitModAtopTrimmingControl:

    //Get Trim Value of MOD ATOP in eFuse
    ldr         r1, =(MS_BUS_RIU_ADDR + (0x002000 << 1))
    ldr         r0, =0x0134
    str         r0, [r1, #(0x50 << 1)]
    ldr         r0, =0x2134
    str         r0, [r1, #(0x50 << 1)]

BootRom_ReadEfuse_ModAtopLoop:

    ldr         r0, [r1, #(0x50 << 1)]
    and         r0, r0, #(0x0001 << 13)
    cmp         r0, #0
    bne         BootRom_ReadEfuse_ModAtopLoop

    ldr         r2, [r1, #(0x58 << 1)]
    ldr         r3, [r1, #(0x5a << 1)]
    mov         r3, r3, lsl #16
    orr         r0, r2, r3

    //MOD_vx1
    //Activateefuse
    and         r2, r0, #(0x1 << 14)
    cmp         r2, #0
    beq         BootRom_InitModAtopTrimmingControlExit_Vx1

    and         r2, r0, #(0x3F << 8)
    lsr         r1, r2, #8
    orr         r4, r2, r1

    ldr         r1, =(MS_BUS_RIU_ADDR + (0x111E00 << 1))
    ldr         r2, [r1, #(0x20 << 1)]
    ldr         r3, =(0x3F3F << 0)
    bic         r2, r2, r3
    orr         r2, r2, r4
    str         r2, [r1, #(0x20 << 1)]  //CH0/CH1 RCON

    ldr         r2, [r1, #(0x22 << 1)]
    ldr         r3, =(0x3F3F << 0)
    bic         r2, r2, r3
    orr         r2, r2, r4
    str         r2, [r1, #(0x22 << 1)]  //CH2/CH3 RCON

    ldr         r2, [r1, #(0x24 << 1)]
    ldr         r3, =(0x3F3F << 0)
    bic         r2, r2, r3
    orr         r2, r2, r4
    str         r2, [r1, #(0x24 << 1)]  //CH4/CH5 RCON

    ldr         r2, [r1, #(0x26 << 1)]
    ldr         r3, =(0x3F3F << 0)
    bic         r2, r2, r3
    orr         r2, r2, r4
    str         r2, [r1, #(0x26 << 1)]  //CH6/CH7 RCON

    ldr         r2, [r1, #(0x28 << 1)]
    ldr         r3, =(0x3F3F << 0)
    bic         r2, r2, r3
    orr         r2, r2, r4
    str         r2, [r1, #(0x28 << 1)]  //CH8/CH9 RCON

    ldr         r2, [r1, #(0x2A << 1)]
    ldr         r3, =(0x3F3F << 0)
    bic         r2, r2, r3
    orr         r2, r2, r4
    str         r2, [r1, #(0x2A << 1)]  //CH10/CH11 RCON

    ldr         r2, [r1, #(0x2C << 1)]
    ldr         r3, =(0x3F3F << 0)
    bic         r2, r2, r3
    orr         r2, r2, r4
    str         r2, [r1, #(0x2C << 1)]  //CH12/CH13 RCON

    ldr         r2, [r1, #(0x2E << 1)]
    ldr         r3, =(0x3F3F << 0)
    bic         r2, r2, r3
    orr         r2, r2, r4
    str         r2, [r1, #(0x2E << 1)]  //CH14/CH15 RCON

BootRom_InitModAtopTrimmingControlExit_Vx1:

    bx          lr
#endif

#ifdef CONFIG_MSTAR_EFUSE_USB_XCVR
//-------------------------------------------------------------------------------------------------
// BootRom_InitUsbXcvrTrimmingControl
// @param
// @return None
// @note
//-------------------------------------------------------------------------------------------------
    .global     BootRom_InitUsbXcvrTrimmingControl
BootRom_InitUsbXcvrTrimmingControl:

    //Get Trim Value of USB XCVR in eFuse
    ldr         r1, =(MS_BUS_RIU_ADDR + (0x002000 << 1))
    ldr         r0, =0x0178
    str         r0, [r1, #(0x50 << 1)]
    ldr         r0, =0x2178
    str         r0, [r1, #(0x50 << 1)]

BootRom_ReadEfuse_UsbXcvrLoop:

    ldr         r0, [r1, #(0x50 << 1)]
    and         r0, r0, #(0x0001 << 13)
    cmp         r0, #0
    bne         BootRom_ReadEfuse_UsbXcvrLoop

    ldr         r2, [r1, #(0x58 << 1)]
    ldr         r3, [r1, #(0x5a << 1)]
    mov         r3, r3, lsl #16
    orr         r0, r2, r3

    //Activateefuse
    and         r2, r0, #(0x1 << 4)
    cmp         r2, #0
    beq         BootRom_InitUsbXcvrTrimmingControlExit0

    //Port0
    and         r4, r0, #(0x0F << 0)
    lsl         r4, r4, #5

    ldr         r1, =(MS_BUS_RIU_ADDR + (0x103A00 << 1))
    ldr         r2, [r1, #(0xA8 << 1)]
    bic         r2, r2, #(0x0F << 5)
    orr         r2, r2, r4
    str         r2, [r1, #(0xA8 << 1)]  //0x103A_A8[8:5]

    //Port1
    ldr         r1, =(MS_BUS_RIU_ADDR + (0x103A00 << 1))
    ldr         r2, [r1, #(0x28 << 1)]
    bic         r2, r2, #(0x0F << 5)
    orr         r2, r2, r4
    str         r2, [r1, #(0x28 << 1)]  //0x103A_28[8:5]

    //Port2
    ldr         r1, =(MS_BUS_RIU_ADDR + (0x011400 << 1))
    ldr         r2, [r1, #(0xA8 << 1)]
    bic         r2, r2, #(0x0F << 5)
    orr         r2, r2, r4
    str         r2, [r1, #(0xA8 << 1)]  //0x0114_A8[8:5]

    //Port3
    ldr         r1, =(MS_BUS_RIU_ADDR + (0x011A00 << 1))
    ldr         r2, [r1, #(0xA8 << 1)]
    bic         r2, r2, #(0x0F << 5)
    orr         r2, r2, r4
    str         r2, [r1, #(0xA8 << 1)]  //0x3712_A8[8:5]

BootRom_InitUsbXcvrTrimmingControlExit0:

    //Activateefuse
    and         r2, r0, #(0x1 << 13)
    cmp         r2, #0
    beq         BootRom_InitUsbXcvrTrimmingControlExit1

    //Port0
    and         r4, r0, #(0x03 << 5)
    lsl         r4, r4, #3

    ldr         r1, =(MS_BUS_RIU_ADDR + (0x103A00 << 1))
    ldr         r2, [r1, #(0xAA << 1)]
    bic         r2, r2, #(0x03 << 8)
    orr         r2, r2, r4
    str         r2, [r1, #(0xAA << 1)]  //0x103A_AA[9:8]

    //Port1
    and         r4, r0, #(0x03 << 7)
    lsl         r4, r4, #1

    ldr         r1, =(MS_BUS_RIU_ADDR + (0x103A00 << 1))
    ldr         r2, [r1, #(0x2A << 1)]
    bic         r2, r2, #(0x0F << 8)
    orr         r2, r2, r4
    str         r2, [r1, #(0x2A << 1)]  //0x103A_2A[9:8]

    //Port2
    and         r4, r0, #(0x03 << 9)
    lsr         r4, r4, #1

    ldr         r1, =(MS_BUS_RIU_ADDR + (0x011400 << 1))
    ldr         r2, [r1, #(0xAA << 1)]
    bic         r2, r2, #(0x0F << 8)
    orr         r2, r2, r4
    str         r2, [r1, #(0xAA << 1)]  //0x0114_AA[9:8]

    //Port3
    and         r4, r0, #(0x03 << 11)
    lsr         r4, r4, #3

    ldr         r1, =(MS_BUS_RIU_ADDR + (0x011A00 << 1))
    ldr         r2, [r1, #(0xAA << 1)]
    bic         r2, r2, #(0x0F << 8)
    orr         r2, r2, r4
    str         r2, [r1, #(0xAA << 1)]  //0x3712_AA[9:8]

BootRom_InitUsbXcvrTrimmingControlExit1:

    bx          lr
#endif

#ifdef CONFIG_MSTAR_EFUSE_USB3_XCVR
//-------------------------------------------------------------------------------------------------
// BootRom_InitUsb3XcvrTrimmingControl
// @param
// @return None
// @note
//-------------------------------------------------------------------------------------------------
    .global     BootRom_InitUsb3XcvrTrimmingControl
BootRom_InitUsb3XcvrTrimmingControl:

    bx          lr
#endif

#ifdef CONFIG_MSTAR_EFUSE_PM_SAR_ATOP
//-------------------------------------------------------------------------------------------------
// BootRom_InitPmSarAtopTrimmingControl
// @param
// @return None
// @note
//-------------------------------------------------------------------------------------------------
    .global     BootRom_InitPmSarAtopTrimmingControl
BootRom_InitPmSarAtopTrimmingControl:

    //Get PM SAR Trim Value of T_Sensor in eFuse
    ldr         r1, =(MS_BUS_RIU_ADDR + (0x002000 << 1))
    ldr         r0, =0x0178
    str         r0, [r1, #(0x50 << 1)]
    ldr         r0, =0x2178
    str         r0, [r1, #(0x50 << 1)]

BootRom_ReadEfuse_PmSarAtopLoop:
    ldr         r0, [r1, #(0x50 << 1)]
    and         r0, r0, #(0x0001 << 13)
    cmp         r0, #0
    bne         BootRom_ReadEfuse_PmSarAtopLoop

    ldr         r2, [r1, #(0x58 << 1)]
    ldr         r3, [r1, #(0x5a << 1)]
    mov         r3, r3, lsl #16
    orr         r0, r2, r3

    //Activateefuse
    and         r4, r0, #(0x1 << 30)
    cmp         r4, #0
    beq         BootRom_InitPmSarAtopTrimmingControlExit

    //BGAP_vol
    and         r4, r0, #(0x3F << 14)
    lsr         r4, r4, #13

    ldr         r1, =(MS_BUS_RIU_ADDR + (0x000E00 << 1))
    ldr         r2, [r1, #(0xc8 << 1)]
    bic         r2, r2, #(0x003F << 1)
    orr         r2, r2, r4
    str         r2, [r1, #(0xc8 << 1)]  //0x000e_c8[6:1]

BootRom_InitPmSarAtopTrimmingControlExit:

    bx          lr
#endif

#ifdef CONFIG_MSTAR_EFUSE_ETH_ATOP
//-------------------------------------------------------------------------------------------------
// BootRom_InitEthAtopTrimmingControl
// @param
// @return None
// @note
//-------------------------------------------------------------------------------------------------
    .global     BootRom_InitEthAtopTrimmingControl
BootRom_InitEthAtopTrimmingControl:

    //Get Trim Value of ETH_ATOP in eFuse
    ldr         r1, =(MS_BUS_RIU_ADDR + (0x002000 << 1))
    ldr         r0, =0x016c
    str         r0, [r1, #(0x50 << 1)]
    ldr         r0, =0x216c
    str         r0, [r1, #(0x50 << 1)]

BootRom_ReadEfuse_EthAtopLoop:

    ldr         r0, [r1, #(0x50 << 1)]
    and         r0, r0, #(0x0001 << 13)
    cmp         r0, #0
    bne         BootRom_ReadEfuse_EthAtopLoop

    ldr         r2, [r1, #(0x58 << 1)]
    ldr         r3, [r1, #(0x5a << 1)]
    mov         r3, r3, lsl #16
    orr         r0, r2, r3

    //Activateefuse
    and         r2, r0, #(0x1 << 28)
    cmp         r2, #0
    beq         BootRom_InitEthAtopTrimmingControlExit

    ldr         r1, =(MS_BUS_RIU_ADDR + (0x003400 << 1))
    ldr         r2, [r1, #(0x60 << 1)]
    orr         r2, r2, #(0x01 << 2)
    str         r2, [r1, #(0x60 << 1)]      //0x0034_60[2]=1'b1

    ldr         r2, [r1, #(0x68<< 1)]
    orr         r2, r2, #(0x01 << 15)
    str         r2, [r1, #(0x68 << 1)]      //0x0034_68[15]=1'b1

    //ETH_cur_100t
    ldr         r1, =(MS_BUS_RIU_ADDR + (0x003400 << 1))
    ldr         r2, [r1, #(0x68 << 1)]
    bic         r2, r2, #(0x1F << 0)
    and         r4, r0, #(0x1F << 10)
    lsr         r4, r4, #10
    orr         r2, r2, r4
    // offset start {
    and         r4, r2, #0x10
    cmp         r4, #0x10
    beq         _local_minus
    add         r2, r2, #0x01
    and         r4, r2, #0x10
    cmp         r4, #0x10
    bne         _local_store
    ldr         r2, =0x0F
    bl          _local_store
_local_minus:
    sub         r2, r2, #0x01
    and         r4, r2, #0x10
    cmp         r4, #0x10
    beq         _local_store
    and         r2, r2, #(0x01 << 0)
    eor         r2, r2, #(0x01 << 0)
    // offset end }
_local_store:
    str         r2, [r1, #(0x68 << 1)]      //0x0034_68[4:0]

// for montana eth 100t GCR_PH_SELR and GCR_PH_SELF to F4 start {
    ldr         r1, =(MS_BUS_RIU_ADDR + (0x003400 << 1))
    ldr         r2, =0xF4F4
    str         r2, [r1, #(0xEE << 1)]      //0x0034_EE
// for montana eth 100t end }

    //ETH_cur_10t
    ldr         r1, =(MS_BUS_RIU_ADDR + (0x003400 << 1))
    ldr         r2, [r1, #(0x68 << 1)]
    bic         r2, r2, #(0x1F << 5)
    and         r4, r0, #(0x1F << 15)
    lsr         r4, r4, #10
    orr         r2, r2, r4
    str         r2, [r1, #(0x68 << 1)]      //0x0034_68[9:5]

    //ETH_imp
    ldr         r1, =(MS_BUS_RIU_ADDR + (0x003400 << 1))
    ldr         r2, [r1, #(0x68 << 1)]
    bic         r2, r2, #(0x0F << 10)
    and         r4, r0, #(0x0F << 20)
    lsr         r4, r4, #10
    orr         r2, r2, r4
    str         r2, [r1, #(0x68 << 1)]      //0x0034_68[13:10]

    //ETH_lpf
    ldr         r1, =(MS_BUS_RIU_ADDR + (0x003400 << 1))
    ldr         r2, [r1, #(0x60 << 1)]
    bic         r2, r2, #(0x0F << 7)
    and         r4, r0, #(0x0F << 24)
    lsr         r4, r4, #17
    orr         r2, r2, r4
    str         r2, [r1, #(0x60 << 1)]      //0x0034_60[10:7]

BootRom_InitEthAtopTrimmingControlExit:

    bx          lr
#endif

#ifdef CONFIG_MSTAR_EFUSE_CBUS
//-------------------------------------------------------------------------------------------------
// BootRom_InitCbusTrimmingControl
// @param
// @return None
// @note
//-------------------------------------------------------------------------------------------------
    .global     BootRom_InitCbusTrimmingControl
BootRom_InitCbusTrimmingControl:

    bx          lr
#endif

#ifdef CONFIG_MSTAR_EFUSE_HDMI2RX_ATOP
//-------------------------------------------------------------------------------------------------
// BootRom_InitHDMI2TXTrimmingControl
// @param
// @return None
// @note
//-------------------------------------------------------------------------------------------------
    .global     BootRom_InitHDMI2RXDFETrimmingControl
BootRom_InitHDMI2RXDFETrimmingControl:

   //Get Trim Value of MHL Combo ATOP in eFuse
    ldr         r1, =(MS_BUS_RIU_ADDR + (0x002000 << 1))
    ldr         r0, =0x0168
    str         r0, [r1, #(0x50 << 1)]
    ldr         r0, =0x2168
    str         r0, [r1, #(0x50 << 1)]

BootRom_ReadEfuse_HDMI2RXDFELoop:

    ldr         r0, [r1, #(0x50 << 1)]
    and         r0, r0, #(0x0001 << 13)
    cmp         r0, #0
    bne         BootRom_ReadEfuse_HDMI2RXDFELoop

    ldr         r2, [r1, #(0x58 << 1)]
    ldr         r3, [r1, #(0x5a << 1)]
    mov         r3, r3, lsl #16
    orr         r0, r2, r3

#if !defined(CONFIG_HDMI2RX_EFUSE_45OHM)
    //HDMI20RXDFE_rterm_50Ohm
    //Activateefuse
    and         r2, r0, #(0x01 << 4)
    cmp         r2, #0
    beq         BootRom_InitHDMI2RXDFETrimmingControl_Exit

    and         r4, r0, #(0x0F << 0)
    lsl         r3, r4, #4
    lsl         r4, r4, #8
    orr         r4, r4, r3

    //Port 0
    ldr         r1, =(MS_BUS_RIU_ADDR + (0x010700 << 1))
    ldr         r2, [r1, #(0x80 << 1)]
    orr         r2, r2, #(0x03 << 14)
    str         r2, [r1, #(0x80 << 1)]  //0x0107_80[15:14]=11'b1

    ldr         r2, [r1, #(0x80 << 1)]
    ldr         r3, =(0xFF << 4)
    bic         r2, r2, r3
    orr         r2, r2, r4
    str         r2, [r1, #(0x80 << 1)]  //0x0107_80[11:8]

    //Port 1
    ldr         r1, =(MS_BUS_RIU_ADDR + (0x010800 << 1))
    ldr         r2, [r1, #(0x80 << 1)]
    orr         r2, r2, #(0x03 << 14)
    str         r2, [r1, #(0x80 << 1)]  //0x0108_80[15:14]=11'b1

    ldr         r2, [r1, #(0x80 << 1)]
    ldr         r3, =(0xFF << 4)
    bic         r2, r2, r3
    orr         r2, r2, r4
    str         r2, [r1, #(0x80 << 1)]  //0x0108_80[11:8]
#else
    //HDMI20RXDFE_rterm_45Ohm
    //Activateefuse
    and         r2, r0, #(0x01 << 9)
    cmp         r2, #0
    beq         BootRom_InitHDMI2RXTrimmingControl_Exit

    and         r4, r0, #(0x0F << 5)
    lsr         r3, r4, #1
    lsl         r4, r4, #3
    orr         r4, r4, r3

    //Port 0
    ldr         r1, =(MS_BUS_RIU_ADDR + (0x010700 << 1))
    ldr         r2, [r1, #(0x80 << 1)]
    orr         r2, r2, #(0x03 << 14)
    str         r2, [r1, #(0x80 << 1)]  //0x0107_80[15:14]=11'b1

    ldr         r2, [r1, #(0x80 << 1)]
    ldr         r3, =(0xFF << 4)
    bic         r2, r2, r3
    orr         r2, r2, r4
    str         r2, [r1, #(0x80 << 1)]  //0x0107_80[11:8]

    //Port 1
    ldr         r1, =(MS_BUS_RIU_ADDR + (0x010800 << 1))
    ldr         r2, [r1, #(0x80 << 1)]
    orr         r2, r2, #(0x03 << 14)
    str         r2, [r1, #(0x80 << 1)]  //0x0108_80[15:14]=11'b1

    ldr         r2, [r1, #(0x80 << 1)]
    ldr         r3, =(0xFF << 4)
    bic         r2, r2, r3
    orr         r2, r2, r4
    str         r2, [r1, #(0x80 << 1)]  //0x0108_80[11:8]
#endif

BootRom_InitHDMI2RXDFETrimmingControl_Exit:

    bx          lr
//-------------------------------------------------------------------------------------------------
// BootRom_InitHDMI2TXTrimmingControl
// @param
// @return None
// @note
//-------------------------------------------------------------------------------------------------
    .global     BootRom_InitHDMI2RXTrimmingControl
BootRom_InitHDMI2RXTrimmingControl:

   //Get Trim Value of MHL Combo ATOP in eFuse
    ldr         r1, =(MS_BUS_RIU_ADDR + (0x002000 << 1))
    ldr         r0, =0x016c
    str         r0, [r1, #(0x50 << 1)]
    ldr         r0, =0x216c
    str         r0, [r1, #(0x50 << 1)]

BootRom_ReadEfuse_HDMI2RXLoop:

    ldr         r0, [r1, #(0x50 << 1)]
    and         r0, r0, #(0x0001 << 13)
    cmp         r0, #0
    bne         BootRom_ReadEfuse_HDMI2RXLoop

    ldr         r2, [r1, #(0x58 << 1)]
    ldr         r3, [r1, #(0x5a << 1)]
    mov         r3, r3, lsl #16
    orr         r0, r2, r3

#if !defined(CONFIG_HDMI2RX_EFUSE_45OHM)
    //HDMI20RXDFE_rterm_50Ohm
    //Activateefuse
    and         r2, r0, #(0x01 << 4)
    cmp         r2, #0
    beq         BootRom_InitHDMI2RXTrimmingControl_Exit

    and         r4, r0, #(0x0F << 0)
    lsl         r3, r4, #8
    lsl         r4, r4, #4
    orr         r4, r4, r3

    //Port 2
    ldr         r1, =(MS_BUS_RIU_ADDR + (0x010900 << 1))
    ldr         r2, [r1, #(0x80 << 1)]
    orr         r2, r2, #(0x03 << 14)
    str         r2, [r1, #(0x80 << 1)]  //0x0109_80[15:14]=11'b1

    ldr         r2, [r1, #(0x80 << 1)]
    ldr         r3, =(0xFF << 4)
    bic         r2, r2, r3
    orr         r2, r2, r4
    str         r2, [r1, #(0x80 << 1)]  //0x0109_80[11:8]

    //Port 3
    ldr         r1, =(MS_BUS_RIU_ADDR + (0x010a00 << 1))
    ldr         r2, [r1, #(0x80 << 1)]
    orr         r2, r2, #(0x03 << 14)
    str         r2, [r1, #(0x80 << 1)]  //0x010a_80[15:14]=11'b1

    ldr         r2, [r1, #(0x80 << 1)]
    ldr         r3, =(0xFF << 4)
    bic         r2, r2, r3
    orr         r2, r2, r4
    str         r2, [r1, #(0x80 << 1)]  //0x010a_80[11:8]

#else
    //HDMI20RXDFE_rterm_45Ohm
    //Activateefuse
    and         r2, r0, #(0x01 << 9)
    cmp         r2, #0
    beq         BootRom_InitHDMI2RXTrimmingControl_Exit

    and         r4, r0, #(0x0F << 5)
    lsr         r3, r4, #1
    lsl         r4, r4, #3
    orr         r4, r4, r3

    //Port 2
    ldr         r1, =(MS_BUS_RIU_ADDR + (0x010900 << 1))
    ldr         r2, [r1, #(0x80 << 1)]
    orr         r2, r2, #(0x03 << 14)
    str         r2, [r1, #(0x80 << 1)]  //0x0109_80[15:14]=11'b1

    ldr         r2, [r1, #(0x80 << 1)]
    ldr         r3, =(0xFF << 4)
    bic         r2, r2, r3
    orr         r2, r2, r4
    str         r2, [r1, #(0x80 << 1)]  //0x0109_80[11:8]

    //Port 3
    ldr         r1, =(MS_BUS_RIU_ADDR + (0x010a00 << 1))
    ldr         r2, [r1, #(0x80 << 1)]
    orr         r2, r2, #(0x03 << 14)
    str         r2, [r1, #(0x80 << 1)]  //0x010a_80[15:14]=11'b1

    ldr         r2, [r1, #(0x80 << 1)]
    ldr         r3, =(0xFF << 4)
    bic         r2, r2, r3
    orr         r2, r2, r4
    str         r2, [r1, #(0x80 << 1)]  //0x010a_80[11:8]

#endif

BootRom_InitHDMI2RXTrimmingControl_Exit:

    bx          lr
#endif

#ifdef CONFIG_MSTAR_EFUSE_EARC_TX_ATOP
//-------------------------------------------------------------------------------------------------
// BootRom_InitEarcTxAtopTrimmingControl
// @param
// @return None
// @note
//-------------------------------------------------------------------------------------------------
    .global     BootRom_InitEarcTxAtopTrimmingControl
BootRom_InitEarcTxAtopTrimmingControl:

    //Get Trim Value of EARC_TX ATOP in eFuse
    ldr         r1, =(MS_BUS_RIU_ADDR + (0x002000 << 1))
    ldr         r0, =0x0168
    str         r0, [r1, #(0x50 << 1)]
    ldr         r0, =0x2168
    str         r0, [r1, #(0x50 << 1)]

BootRom_ReadEfuse_EarcTxAtopLoop:

    ldr         r0, [r1, #(0x50 << 1)]
    and         r0, r0, #(0x0001 << 13)
    cmp         r0, #0
    bne         BootRom_ReadEfuse_EarcTxAtopLoop

    ldr         r2, [r1, #(0x58 << 1)]
    ldr         r3, [r1, #(0x5a << 1)]
    mov         r3, r3, lsl #16
    orr         r0, r2, r3

    //EARC_TX_rterm trimming
    //Activateefuse
    and         r2, r0, #(0x1 << 15)
    cmp         r2, #0
    beq         BootRom_InitEarcTxAtopTrimmingControl_EARC_TX_rterm_Exit


    and         r4, r0, #(0x1F << 10)
    lsr         r4, r4, #10

    ldr         r1, =(MS_BUS_RIU_ADDR + (0x173B00 << 1))
    ldr         r2, [r1, #(0x06 << 1)]
    ldr         r3, =(0x1F)
    bic         r2, r2, r3
    orr         r2, r2, r4
    str         r2, [r1, #(0x06 << 1)]  //0x173B_06[4:0]

BootRom_InitEarcTxAtopTrimmingControl_EARC_TX_rterm_Exit:
    //EARC_TX_cm_current trimming
    //Activateefuse
    and         r2, r0, #(0x1 << 21)
    cmp         r2, #0
    beq         BootRom_InitEarcTxAtopTrimmingControl_EARC_TX_cm_Exit

    and         r4, r0, #(0x1F << 16)
    lsr         r4, r4, #8

    ldr         r1, =(MS_BUS_RIU_ADDR + (0x173B00 << 1))
    ldr         r2, [r1, #(0x04 << 1)]
    ldr         r3, =(0x1F << 8)
    bic         r2, r2, r3
    orr         r2, r2, r4
    str         r2, [r1, #(0x04 << 1)]  //0x173B_04[12:8]

BootRom_InitEarcTxAtopTrimmingControl_EARC_TX_cm_Exit:
    //EARC_TX_dm_current trimming
    //Activateefuse
    and         r2, r0, #(0x1 << 27)
    cmp         r2, #0
    beq         BootRom_InitEarcTxAtopTrimmingControl_EARC_TX_dm_Exit

    and         r4, r0, #(0x1F << 22)
    lsr         r4, r4, #22

    ldr         r1, =(MS_BUS_RIU_ADDR + (0x173B00 << 1))
    ldr         r2, [r1, #(0x04 << 1)]
    ldr         r3, =(0x1F)
    bic         r2, r2, r3
    orr         r2, r2, r4
    str         r2, [r1, #(0x04 << 1)]  //0x173B_04[4:0]

BootRom_InitEarcTxAtopTrimmingControl_EARC_TX_dm_Exit:

    bx          lr
#endif

#ifdef CONFIG_MSTAR_EFUSE_HPD
//-------------------------------------------------------------------------------------------------
// BootRom_InitHpdTrimmingControl
// @param
// @return None
// @note
//-------------------------------------------------------------------------------------------------
    .global     BootRom_InitHpdTrimmingControl
BootRom_InitHpdTrimmingControl:
    ldr         r1, =(MS_BUS_RIU_ADDR + (0x002000 << 1))
    ldr         r0, =0x0140
    str         r0, [r1, #(0x50 << 1)]
    ldr         r0, =0x2140
    str         r0, [r1, #(0x50 << 1)]

BootRom_ReadEfuse_Hpd_AB_Loop:
    ldr         r0, [r1, #(0x50 << 1)]
    and         r0, r0, #(0x0001 << 13)
    cmp         r0, #0
    bne         BootRom_ReadEfuse_Hpd_AB_Loop

    ldr         r2, [r1, #(0x58 << 1)]
    ldr         r3, [r1, #(0x5a << 1)]
    mov         r3, r3, lsl #16
    orr         r0, r2, r3

#if defined(CONFIG_HPD_TRIM_1000)
    //Activateefuse
    and         r4, r0, #(0x01 << 4)
    cmp         r4, #0
    beq         BootRom_InitHpdTrimmingControlAExit

    //HPD_A TRIM SEL
    and         r4, r0, #(0x01 << 3)
    lsr         r4, r4, #3
    and         r2, r0, #(0x01 << 2)
    lsl         r2, r2, #10
    orr         r4, r4, r2
    and         r2, r0, #(0x01 << 1)
    lsl         r2, r2, #7
    orr         r4, r4, r2
    and         r2, r0, #(0x01 << 0)
    lsl         r2, r2, #4
    orr         r4, r4, r2

    ldr         r1, =(MS_BUS_RIU_ADDR + (0x002e00 << 1))
    ldr         r2, [r1, #(0xf8 << 1)]
    bic         r2, r2, #(0x11 << 8)
    bic         r2, r2, #(0x11 << 0)
    orr         r2, r2, r4
    str         r2, [r1, #(0xf8 << 1)]

BootRom_InitHpdTrimmingControlAExit:

    //Activateefuse
    and         r4, r0, #(0x01 << 19)
    cmp         r4, #0
    beq         BootRom_InitHpdTrimmingControlBExit

    //HPD_B TRIM SEL
    and         r4, r0, #(0x01 << 18)
    lsr         r4, r4, #17
    and         r2, r0, #(0x01 << 17)
    lsr         r2, r2, #4
    orr         r4, r4, r2
    and         r2, r0, #(0x01 << 16)
    lsr         r2, r2, #7
    orr         r4, r4, r2
    and         r2, r0, #(0x01 << 15)
    lsr         r2, r2, #10
    orr         r4, r4, r2

    ldr         r1, =(MS_BUS_RIU_ADDR + (0x002e00 << 1))
    ldr         r2, [r1, #(0xf8 << 1)]
    bic         r2, r2, #(0x22 << 8)
    bic         r2, r2, #(0x22 << 0)
    orr         r2, r2, r4
    str         r2, [r1, #(0xf8 << 1)]

BootRom_InitHpdTrimmingControlBExit:
#elif defined(CONFIG_HPD_TRIM_950)
    //Activateefuse
    and         r4, r0, #(0x01 << 9)
    cmp         r4, #0
    beq         BootRom_InitHpdTrimmingControlAExit

    //HPD_A TRIM SEL
    and         r4, r0, #(0x01 << 8)
    lsr         r4, r4, #8
    and         r2, r0, #(0x01 << 7)
    lsl         r2, r2, #5
    orr         r4, r4, r2
    and         r2, r0, #(0x01 << 6)
    lsl         r2, r2, #2
    orr         r4, r4, r2
    and         r2, r0, #(0x01 << 5)
    lsr         r2, r2, #1
    orr         r4, r4, r2

    ldr         r1, =(MS_BUS_RIU_ADDR + (0x002e00 << 1))
    ldr         r2, [r1, #(0xf8 << 1)]
    bic         r2, r2, #(0x11 << 8)
    bic         r2, r2, #(0x11 << 0)
    orr         r2, r2, r4
    str         r2, [r1, #(0xf8 << 1)]

BootRom_InitHpdTrimmingControlAExit:

    //Activateefuse
    and         r4, r0, #(0x01 << 24)
    cmp         r4, #0
    beq         BootRom_InitHpdTrimmingControlBExit

    //HPD_B TRIM SEL
    and         r4, r0, #(0x01 << 23)
    lsr         r4, r4, #22
    and         r2, r0, #(0x01 << 22)
    lsr         r2, r2, #9
    orr         r4, r4, r2
    and         r2, r0, #(0x01 << 21)
    lsr         r2, r2, #12
    orr         r4, r4, r2
    and         r2, r0, #(0x01 << 20)
    lsr         r2, r2, #15
    orr         r4, r4, r2

    ldr         r1, =(MS_BUS_RIU_ADDR + (0x002e00 << 1))
    ldr         r2, [r1, #(0xf8 << 1)]
    bic         r2, r2, #(0x22 << 8)
    bic         r2, r2, #(0x22 << 0)
    orr         r2, r2, r4
    str         r2, [r1, #(0xf8 << 1)]

BootRom_InitHpdTrimmingControlBExit:
#else //CONFIG_HPD_TRIM_900
    //Activateefuse
    and         r4, r0, #(0x01 << 14)
    cmp         r4, #0
    beq         BootRom_InitHpdTrimmingControlAExit

    //HPD_A TRIM SEL
    and         r4, r0, #(0x01 << 13)
    lsr         r4, r4, #13
    and         r2, r0, #(0x01 << 12)
    orr         r4, r4, r2
    and         r2, r0, #(0x01 << 11)
    lsr         r2, r2, #3
    orr         r4, r4, r2
    and         r2, r0, #(0x01 << 10)
    lsr         r2, r2, #6
    orr         r4, r4, r2

    ldr         r1, =(MS_BUS_RIU_ADDR + (0x002e00 << 1))
    ldr         r2, [r1, #(0xf8 << 1)]
    bic         r2, r2, #(0x11 << 8)
    bic         r2, r2, #(0x11 << 0)
    orr         r2, r2, r4
    str         r2, [r1, #(0xf8 << 1)]

BootRom_InitHpdTrimmingControlAExit:

    //Activateefuse
    and         r4, r0, #(0x01 << 29)
    cmp         r4, #0
    beq         BootRom_InitHpdTrimmingControlBExit

    //HPD_B TRIM SEL
    and         r4, r0, #(0x01 << 28)
    lsr         r4, r4, #27
    and         r2, r0, #(0x01 << 27)
    lsr         r2, r2, #14
    orr         r4, r4, r2
    and         r2, r0, #(0x01 << 26)
    lsr         r2, r2, #17
    orr         r4, r4, r2
    and         r2, r0, #(0x01 << 25)
    lsr         r2, r2, #20
    orr         r4, r4, r2

    ldr         r1, =(MS_BUS_RIU_ADDR + (0x002e00 << 1))
    ldr         r2, [r1, #(0xf8 << 1)]
    bic         r2, r2, #(0x22 << 8)
    bic         r2, r2, #(0x22 << 0)
    orr         r2, r2, r4
    str         r2, [r1, #(0xf8 << 1)]

BootRom_InitHpdTrimmingControlBExit:
#endif

    ldr         r1, =(MS_BUS_RIU_ADDR + (0x002000 << 1))
    ldr         r0, =0x0144
    str         r0, [r1, #(0x50 << 1)]
    ldr         r0, =0x2144
    str         r0, [r1, #(0x50 << 1)]

BootRom_ReadEfuse_Hpd_CD_Loop:
    ldr         r0, [r1, #(0x50 << 1)]
    and         r0, r0, #(0x0001 << 13)
    cmp         r0, #0
    bne         BootRom_ReadEfuse_Hpd_CD_Loop

    ldr         r2, [r1, #(0x58 << 1)]
    ldr         r3, [r1, #(0x5a << 1)]
    mov         r3, r3, lsl #16
    orr         r0, r2, r3

#if defined(CONFIG_HPD_TRIM_1000)
    //Activateefuse
    and         r4, r0, #(0x01 << 4)
    cmp         r4, #0
    beq         BootRom_InitHpdTrimmingControlCExit

    //HPD_C TRIM SEL
    and         r4, r0, #(0x01 << 3)
    lsr         r4, r4, #1
    and         r2, r0, #(0x01 << 2)
    lsl         r2, r2, #12
    orr         r4, r4, r2
    and         r2, r0, #(0x01 << 1)
    lsl         r2, r2, #9
    orr         r4, r4, r2
    and         r2, r0, #(0x01 << 0)
    lsl         r2, r2, #6
    orr         r4, r4, r2

    ldr         r1, =(MS_BUS_RIU_ADDR + (0x002e00 << 1))
    ldr         r2, [r1, #(0xf8 << 1)]
    bic         r2, r2, #(0x44 << 8)
    bic         r2, r2, #(0x44 << 0)
    orr         r2, r2, r4
    str         r2, [r1, #(0xf8 << 1)]

BootRom_InitHpdTrimmingControlCExit:

    //Activateefuse
    and         r4, r0, #(0x01 << 19)
    cmp         r4, #0
    beq         BootRom_InitHpdTrimmingControlDExit

    //HPD_D TRIM SEL
    and         r4, r0, #(0x01 << 18)
    lsr         r4, r4, #15
    and         r2, r0, #(0x01 << 17)
    lsr         r2, r2, #2
    orr         r4, r4, r2
    and         r2, r0, #(0x01 << 16)
    lsr         r2, r2, #5
    orr         r4, r4, r2
    and         r2, r0, #(0x01 << 15)
    lsr         r2, r2, #8
    orr         r4, r4, r2

    ldr         r1, =(MS_BUS_RIU_ADDR + (0x002e00 << 1))
    ldr         r2, [r1, #(0xf8 << 1)]
    bic         r2, r2, #(0x88 << 8)
    bic         r2, r2, #(0x88 << 0)
    orr         r2, r2, r4
    str         r2, [r1, #(0xf8 << 1)]

BootRom_InitHpdTrimmingControlDExit:
#elif defined(CONFIG_HPD_TRIM_950)
    //Activateefuse
    and         r4, r0, #(0x01 << 9)
    cmp         r4, #0
    beq         BootRom_InitHpdTrimmingControlCExit

    //HPD_C TRIM SEL
    and         r4, r0, #(0x01 << 8)
    lsr         r4, r4, #6
    and         r2, r0, #(0x01 << 7)
    lsl         r2, r2, #7
    orr         r4, r4, r2
    and         r2, r0, #(0x01 << 6)
    lsl         r2, r2, #4
    orr         r4, r4, r2
    and         r2, r0, #(0x01 << 5)
    lsl         r2, r2, #1
    orr         r4, r4, r2

    ldr         r1, =(MS_BUS_RIU_ADDR + (0x002e00 << 1))
    ldr         r2, [r1, #(0xf8 << 1)]
    bic         r2, r2, #(0x44 << 8)
    bic         r2, r2, #(0x44 << 0)
    orr         r2, r2, r4
    str         r2, [r1, #(0xf8 << 1)]

BootRom_InitHpdTrimmingControlCExit:

    //Activateefuse
    and         r4, r0, #(0x01 << 24)
    cmp         r4, #0
    beq         BootRom_InitHpdTrimmingControlDExit

    //HPD_D TRIM SEL
    and         r4, r0, #(0x01 << 23)
    lsr         r4, r4, #20
    and         r2, r0, #(0x01 << 22)
    lsr         r2, r2, #7
    orr         r4, r4, r2
    and         r2, r0, #(0x01 << 21)
    lsr         r2, r2, #10
    orr         r4, r4, r2
    and         r2, r0, #(0x01 << 20)
    lsr         r2, r2, #13
    orr         r4, r4, r2

    ldr         r1, =(MS_BUS_RIU_ADDR + (0x002e00 << 1))
    ldr         r2, [r1, #(0xf8 << 1)]
    bic         r2, r2, #(0x88 << 8)
    bic         r2, r2, #(0x88 << 0)
    orr         r2, r2, r4
    str         r2, [r1, #(0xf8 << 1)]

BootRom_InitHpdTrimmingControlDExit:
#else //CONFIG_HPD_TRIM_900
    //Activateefuse
    and         r4, r0, #(0x01 << 14)
    cmp         r4, #0
    beq         BootRom_InitHpdTrimmingControlCExit

    //HPD_C TRIM SEL
    and         r4, r0, #(0x01 << 13)
    lsr         r4, r4, #11
    and         r2, r0, #(0x01 << 12)
    lsl         r2, r2, #2
    orr         r4, r4, r2
    and         r2, r0, #(0x01 << 11)
    lsr         r2, r2, #1
    orr         r4, r4, r2
    and         r2, r0, #(0x01 << 10)
    lsr         r2, r2, #4
    orr         r4, r4, r2

    ldr         r1, =(MS_BUS_RIU_ADDR + (0x002e00 << 1))
    ldr         r2, [r1, #(0xf8 << 1)]
    bic         r2, r2, #(0x44 << 8)
    bic         r2, r2, #(0x44 << 0)
    orr         r2, r2, r4
    str         r2, [r1, #(0xf8 << 1)]

BootRom_InitHpdTrimmingControlCExit:

    //Activateefuse
    and         r4, r0, #(0x01 << 29)
    cmp         r4, #0
    beq         BootRom_InitHpdTrimmingControlDExit

    //HPD_D TRIM SEL
    and         r4, r0, #(0x01 << 28)
    lsr         r4, r4, #25
    and         r2, r0, #(0x01 << 27)
    lsr         r2, r2, #12
    orr         r4, r4, r2
    and         r2, r0, #(0x01 << 26)
    lsr         r2, r2, #15
    orr         r4, r4, r2
    and         r2, r0, #(0x01 << 25)
    lsr         r2, r2, #18
    orr         r4, r4, r2

    ldr         r1, =(MS_BUS_RIU_ADDR + (0x002e00 << 1))
    ldr         r2, [r1, #(0xf8 << 1)]
    bic         r2, r2, #(0x88 << 8)
    bic         r2, r2, #(0x88 << 0)
    orr         r2, r2, r4
    str         r2, [r1, #(0xf8 << 1)]

BootRom_InitHpdTrimmingControlDExit:
#endif

    bx          lr
#endif

#ifdef CONFIG_MSTAR_EFUSE_CEC
//-------------------------------------------------------------------------------------------------
// BootRom_InitCecTrimmingControl
// @param
// @return None
// @note
//-------------------------------------------------------------------------------------------------
    .global     BootRom_InitCecTrimmingControl
BootRom_InitCecTrimmingControl:
    ldr         r1, =(MS_BUS_RIU_ADDR + (0x002000 << 1))
    ldr         r0, =0x013c
    str         r0, [r1, #(0x50 << 1)]
    ldr         r0, =0x213c
    str         r0, [r1, #(0x50 << 1)]

BootRom_ReadEfuse_CecLoop:
    ldr         r0, [r1, #(0x50 << 1)]
    and         r0, r0, #(0x0001 << 13)
    cmp         r0, #0
    bne         BootRom_ReadEfuse_CecLoop

    ldr         r2, [r1, #(0x58 << 1)]
    ldr         r3, [r1, #(0x5a << 1)]
    mov         r3, r3, lsl #16
    orr         r0, r2, r3

    //Activateefuse
    and         r4, r0, #(0x01 << 30)
    cmp         r4, #0
    beq         BootRom_InitCecTrimmingControlExit

    //CEC en
    and         r4, r0, #(0x01 << 28)
    lsr         r4, r4, #28

    ldr         r1, =(MS_BUS_RIU_ADDR + (0x002e00 << 1))
    ldr         r2, [r1, #(0xf6 << 1)]
    bic         r2, r2, #(0x01 << 0)
    orr         r2, r2, r4
    str         r2, [r1, #(0xf6 << 1)]


    //CEC sel
    and         r4, r0, #(0x01 << 29)
    lsr         r4, r4, #25

    ldr         r1, =(MS_BUS_RIU_ADDR + (0x002e00 << 1))
    ldr         r2, [r1, #(0xf6 << 1)]
    bic         r2, r2, #(0x01 << 4)
    orr         r2, r2, r4
    str         r2, [r1, #(0xf6 << 1)]

BootRom_InitCecTrimmingControlExit:

    bx          lr

#endif

#ifdef CONFIG_MSTAR_EFUSE_ARC
//-------------------------------------------------------------------------------------------------
// BootRom_InitArcTrimmingControl
// @param
// @return None
// @note
//-------------------------------------------------------------------------------------------------
    .global     BootRom_InitArcTrimmingControl
BootRom_InitArcTrimmingControl:
    ldr         r1, =(MS_BUS_RIU_ADDR + (0x002000 << 1))
    ldr         r0, =0x0178
    str         r0, [r1, #(0x50 << 1)]
    ldr         r0, =0x2178
    str         r0, [r1, #(0x50 << 1)]

BootRom_ReadEfuse_ArcLoop:
    ldr         r0, [r1, #(0x50 << 1)]
    and         r0, r0, #(0x0001 << 13)
    cmp         r0, #0
    bne         BootRom_ReadEfuse_ArcLoop

    ldr         r2, [r1, #(0x58 << 1)]
    ldr         r3, [r1, #(0x5a << 1)]
    mov         r3, r3, lsl #16
    orr         r0, r2, r3

    //Activateefuse
    and         r4, r0, #(0x01 << 0)
    cmp         r4, #0
    beq         BootRom_InitArcTrimmingControlExit

    and         r4, r0, #(0x0F << 6)
    lsr         r4, r4, #2

    ldr         r1, =(MS_BUS_RIU_ADDR + (0x322e00 << 1))
    ldr         r2, [r1, #(0xf0 << 1)]
    bic         r2, r2, #(0x0F << 4)
    orr         r2, r2, r4
    str         r2, [r1, #(0xf0 << 1)]

BootRom_InitArcTrimmingControlExit:

    bx          lr
#endif

#ifdef CONFIG_MSTAR_EFUSE_ADCPLL
//-------------------------------------------------------------------------------------------------
// BootRom_InitAdcPllTrimmingControl
// @param
// @return None
// @note
//-------------------------------------------------------------------------------------------------
BootRom_InitAdcPllTrimmingControl:
    ldr         r1, =(MS_BUS_RIU_ADDR + (0x002000 << 1))
    ldr         r0, =0x0148
    str         r0, [r1, #(0x50 << 1)]
    ldr         r0, =0x2148
    str         r0, [r1, #(0x50 << 1)]

BootRom_ReadEfuse_AdcPllLoop:
    ldr         r0, [r1, #(0x50 << 1)]
    and         r0, r0, #(0x0001 << 13)
    cmp         r0, #0
    bne         BootRom_ReadEfuse_AdcPllLoop

    ldr         r2, [r1, #(0x58 << 1)]
    ldr         r3, [r1, #(0x5a << 1)]
    mov         r3, r3, lsl #16
    orr         r0, r2, r3

    and         r4, r0, #(0x03 << 1)
    lsr         r4, r4, #1

    cmp         r4, #0x01
    beq         BootRom_ReadEfuse_AdcPll_LongPath
    cmp         r4, #0x02
    beq         BootRom_ReadEfuse_AdcPll_NoDieGasPath

    b           BootRom_InitAdcPllTrimmingControlExit

BootRom_ReadEfuse_AdcPll_LongPath:
    ldr         r1, =(MS_BUS_RIU_ADDR + (0x102600 << 1))
    ldrb        r2, [r1, #(0xe0 << 1)]
    bic         r2, r2, #0x06
    orr         r2, r2, #0x02
    strb        r2, [r1, #(0xe0 << 1)]
    b           BootRom_InitAdcPllTrimmingControlExit

BootRom_ReadEfuse_AdcPll_NoDieGasPath:
    ldr         r1, =(MS_BUS_RIU_ADDR + (0x102600 << 1))
    ldrb        r2, [r1, #(0xe0 << 1)]
    bic         r2, r2, #0x06
    orr         r2, r2, #0x06
    strb        r2, [r1, #(0xe0 << 1)]
    ldr         r1, =(MS_BUS_RIU_ADDR + (0x112800 << 1))
    ldrb        r2, [r1, #(0x9e << 1)]
    orr         r2, r2, #0x80
    strb        r2, [r1, #(0x9e << 1)]

BootRom_InitAdcPllTrimmingControlExit:

    bx          lr
#endif

    .global     BootRom_SaveHash1Version
BootRom_SaveHash1Version:
    ldr         r12, =(MS_BUS_RIU_ADDR + (0x0600 << 1))
    ldr         r11, =HASH1_VERSION
    str         r11, [r12, #(0x00 << 1)]
    bx          lr
