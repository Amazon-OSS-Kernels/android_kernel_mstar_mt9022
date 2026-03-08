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

#ifdef CONFIG_ONEBIN_ENABLE
#include "drvLoadTbl.h"
#endif
#include "Board.h"

    .text

BOOT_MESSAGE_AC_ON: .short  '\r', '\n', 'A', 'C', '_', 'O', 'N', '\r', '\n', 0x00
BOOT_MESSAGE_DC_ON: .short  '\r', '\n', 'D', 'C', '_', 'O', 'N', '\r', '\n', 0x00

    .align      4

//-------------------------------------------------------------------------------------------------
// BootRom_Entry:
// @param  None
// @return None
// @note   Entry point of Boot code
//-------------------------------------------------------------------------------------------------
    .globl      BootRom_Entry
BootRom_Entry:

    DBGREG      0x0001

    bl          BootRom_Enable_BitOperation

#ifndef CONFIG_MSTAR_TOOL_ROM_PROGRAM_NAND_BIN
    bl          BootRom_PLLRecovery
#endif /*CONFIG_MSTAR_TOOL_ROM_PROGRAM_NAND_BIN*/

#ifndef CONFIG_MSTAR_TITANIA_BD_FPGA

    //Configure PAD top for MUX and GPIO (e.g. DDR power)
#if (CONFIG_ONEBIN_ENABLE == 1)
    bl          Get_Packge_CFG @put result to r1
    ldr         r0, =MIUBuffer
    ldr         r2, =PADPRE
    bl          drv_LoadTbl
    ldr         r0, =MIUBuffer
#else
    ldr         r0, =padInitTbl_PreInit
#endif
    add         r0, r0, #10
    bl          MDrv_WriteRegMaskTbl

#ifndef CONFIG_MSTAR_TOOL_ROM_PROGRAM_NAND_BIN

    //Initial Voltage Identification
    bl          BootRom_InitVid

#if defined(CONFIG_VAD_MODE_ENABLE) && defined(CONFIG_USE_VAD_INIT)
    ldr         r0, =vad_mode
    ldr         r1, [r0]
    and         r1, r1, #VAD_MODE_SETTING
    cmp         r1, #0
    beq         BootRom_Normal_Init

    bl          VAD_InitPll
    b           BootRom_PLL_CLK_Init_End

BootRom_Normal_Init:
#endif

    //Initial releated settings of PLL
    bl          BootRom_InitPll

    //Initial related settings of Clock
    bl          BootRom_InitClock

    DBGREG      0x0002

#endif  /*CONFIG_MSTAR_TOOL_ROM_PROGRAM_NAND_BIN*/
#elif defined(CONFIG_MSTAR_HAPS)
    bl          BootRom_InitClock

    DBGREG      0x0002
#endif  /*CONFIG_MSTAR_TITANIA_BD_FPGA*/

#if defined(CONFIG_VAD_MODE_ENABLE)
BootRom_PLL_CLK_Init_End:
#endif

    //Initial related settings of UART
    bl          BootRom_InitPeripheral

#if defined(CONFIG_MSTAR_NS_UBOOT) || defined(CONFIG_TEE_LOADER)
    bl          BootRom_SaveHash1Version
#endif

    // Set CPU L4 clock MUX_1 to 24MHz
    ldr         r1, =(MS_BUS_RIU_ADDR + (0x101800 << 1))
    ldr         r0, =0x00
    strb        r0, [r1, #(0x82 << 1)]

#if !defined(CONFIG_MSTAR_TOOL_ROM_PROGRAM_NAND_BIN) && \
    !defined(CONFIG_BOOTING_FROM_EXT_SPI_WITH_PM51)

    //Initial related settings of MIU
    RREG        r0, (MS_BUS_RIU_ADDR + (0x0E70 << 1))   //Disable Divisor Latch Access
    lsr         r0, r0, #14
    ldr         r1, =0x0003
    cmp         r0, r1
    beq         BootRom_Str_AcFlow

#ifdef CONFIG_MSTAR_STR_ENABLE

    ldr         r0, =0x1
    bl          BootRom_InitMiu

#ifdef CONFIG_MSTAR_SELF_STR_TEST_ENABLE
    bl          Miu0_BistTest_Str
    bl          Miu1_BistTest_Str

Self_Str_Test_Level:
    b           Self_Str_Test_Level
#endif

#else
    DPUTK_STR   BOOT_MESSAGE_DC_ON
    b           BootRom_Str_InitMiu
#endif /* CONFIG_MSTAR_STR_ENABLE */

    b           BootRom_Str_Exit

BootRom_Str_AcFlow:
    DPUTK_STR   BOOT_MESSAGE_AC_ON

BootRom_Str_InitMiu:

#if !defined(CONFIG_MSTAR_FAST_STR_BUILD_DC_LOADER)
    ldr         r0, =0x0
    bl          BootRom_InitMiu
#endif
BootRom_Str_Exit:

#endif
#if !defined(CONFIG_MSTAR_HAPS) && !defined(CONFIG_MSTAR_TITANIA_BD_FPGA)
    bl          DSCMB_ClearSRAM
    bl          BootRom_SetL4Clock
#endif

#ifdef CONFIG_MSTAR_EFUSE_DDR_ATOP
    //Initial DDR ATOP Trimming Control Setting
    bl          BootRom_InitDdrAtopTrimming
#endif

#if defined(CONFIG_VAD_MODE_ENABLE)
    //Initial related settings of MIU
    RREG        r0, (MS_BUS_RIU_ADDR + (0x0E70 << 1))   //Disable Divisor Latch Access
    lsr         r0, r0, #14
    ldr         r1, =0x0003
    cmp         r0, r1
    beq         BootRom_VAD_End

    // Check VAD mode enable or disable
    ldr         r0, =vad_mode
    ldr         r1, [r0]
    and         r1, r1, #VAD_MODE_SETTING
    cmp         r1, #0
    beq         BootRom_VAD_End

    bl          VAD_Entry

#if defined(CONFIG_USE_VAD_INIT)
    //Initial releated settings of PLL
    bl          BootRom_InitPll

    //Initial related settings of Clock
    bl          BootRom_InitClock
#endif

BootRom_VAD_End:
#endif

#ifdef CONFIG_TEE_LOADER
    bl          Bootrom_Secure_Init
#endif

//================================================================================================
#ifdef CONFIG_BOOT_SEQUENCE_FORCE_USB_UPGRADE_LOADER
    // jump back to rom code during USB upgrade procedure
    RREG        r2, BOOT_INFO_REGISTER_BOOT_STAGE
    cmp         r2, #CONFIG_BOOT_STAGE_PC_UPGRADE_1
    bne         BootRom_InitMiu_End


    WREG        BOOT_INFO_REGISTER_PC_UPGRADE_DRAM_ADDR_LOW, ((CONFIG_UBOOT_LOADADDR - 0x400) & 0xFFFF)
    WREG        BOOT_INFO_REGISTER_PC_UPGRADE_DRAM_ADDR_HIGH, (((CONFIG_UBOOT_LOADADDR - 0x400) >> 16) & 0xFFFF)
    ldr         r0, =_CONFIG_HASH1_END
    sub         r0, r0, #8
    ldr         r1, [r0]
    ldr         r0, =BOOT_INFO_REGISTER_PC_UPGRADE_DRAM_SIZE_LOW
    str         r1, [r0]
    lsr         r1, r1, #16
    ldr         r0, =BOOT_INFO_REGISTER_PC_UPGRADE_DRAM_SIZE_HIGH
    str         r1, [r0]

    RREG        r0, BOOT_INFO_REGISTER_PC_UPGRADE_ADDR_HIGH
    RREG        r1, BOOT_INFO_REGISTER_PC_UPGRADE_ADDR_LOW
    lsl         r0, r0, #16
    orr         r0, r0, r1
    mov         pc, r0

BootRom_InitMiu_End:
#endif

//================================================================================================
    //Initial related settings of cache
    bl          BootRom_InitCache

//================================================================================================
#if defined(CONFIG_TEE_LOADER)
    bl          BootRom_Secure_LoadTeeLoader
#else
#if defined(CONFIG_MSTAR_ROM_BOOT_WITH_NAND_FLASH)
    bl          BootRom_SwitchIMI

#ifdef CONFIG_MSTAR_FAST_STR_WITH_51_SRAM
#ifndef CONFIG_MSTAR_FAST_STR_BUILD_DC_LOADER
    // enable 51 SRAM & set size
    ldr         r1, =(MS_BUS_RIU_ADDR + (0x3940 << 1))
    ldr         r0, [r1]
#if (CONFIG_MSTAR_FAST_STR_WITH_51_SRAM_SIZE == 0x6000)
    orr         r0, r0, #(1<<4)
#elif (CONFIG_MSTAR_FAST_STR_WITH_51_SRAM_SIZE == 0x8000)
    orr         r0, r0, #(1<<5)
#elif (CONFIG_MSTAR_FAST_STR_WITH_51_SRAM_SIZE == 0xA000)
    orr         r0, r0, #(3<<4)
#else
    #error "invalid CONFIG_MSTAR_FAST_STR_WITH_51_SRAM_SIZE"
#endif
    str         r0, [r1]

    // oneway lock the SRAM size
    orr         r0, r0, #(1<<12)
    str         r0, [r1]


    // Copy to DRAM
    ldr         r0, =CONFIG_BOOTRAM_LOADADDR
    ldr         r1, =CONFIG_MSTAR_FAST_STR_WITH_51_SRAM_SIZE
    ldr         r2, =0x2E000 // Hash0 (56K) + Hash1 (56K) + TEE loader (36K) + REE loader (36K); this size should be aligned with sboot.lds.S and Makefile
#if defined(CONFIG_ENABLE_MIU_SCRIPT_RELOAD)
    add         r2, r2, #CONFIG_MIU_SCRIPT_SECTION_SIZE
#endif
    mov         r2, r2, lsr #9
    bl          eMMC_LoadImages
#ifdef CONFIG_MSTAR_AUTHEN_ENABLE
    ldr         r0, =CONFIG_BOOTRAM_LOADADDR                   //Set the starting address of HASH for Authentication
    ldr         r1, =(CONFIG_MSTAR_FAST_STR_WITH_51_SRAM_SIZE-0x100) //Set the HASH size for Authentication
    add         r2, r1, r0                                      //Set the starting address of SIG for Authentication
    ldr         r3, =0x0
    bl          MDrv_AESDMA_SecureMain
    //If authentication fail, jump to reset whole system
    cmp         r0, #1
    bne         BootRom_AuthenticationFail
#endif

    // Copy to 51 SRAM
    ldr         r0, =CONFIG_BOOTRAM_LOADADDR  // source
    ldr         r1, =0x13080000     // destination, 51 SRAM address
    ldr         r2, =CONFIG_MSTAR_FAST_STR_WITH_51_SRAM_SIZE
    bl          Copy_Hash1_Dc_Bin
#endif
#endif


    ldr         r0, =CONFIG_BOOTRAM_LOADADDR
    ldr         r1, =_ld_bootram_size
    bl          drvNAND_Load2ndBL
#elif defined(CONFIG_MSTAR_ROM_BOOT_WITH_EMMC_FLASH)
    bl          BootRom_SwitchIMI

#ifndef CONFIG_MSTAR_FAST_STR_BUILD_DC_LOADER
#ifdef CONFIG_DOUBLE_MBOOT
    ldr         r0, =_ld_bootram1_start
    ldr         r1, =_ld_bootram1_size
#else
    ldr         r0, =CONFIG_BOOTRAM_LOADADDR
    ldr         r1, =_ld_bootram_size
#endif

#ifdef CONFIG_BOOTRAM_STORE_IN_MBOOT
    ldr         r2, =0x1002     //bootram store in mboot.bin's 0x400 offset(0x200400)
    bl          eMMC_ReadData_MIU
#else
    ldr         r2, =CONFIG_EMMC_BOOTRAM_ADDRESS
    mov         r2, r2, lsr #9
    bl          eMMC_LoadImages
#endif
#endif

#else
    //Copy image of bootram to DRAM
    bl          BootRom_LoadBootRam

#endif

#ifdef CONFIG_MSTAR_AUTHEN_ENABLE
#ifndef CONFIG_MSTAR_FAST_STR_BUILD_DC_LOADER
    ldr         r0, =CONFIG_BOOTRAM_LOADADDR                   //Set the starting address of HASH for Authentication
    ldr         r1, =(_ld_bootram_size - 0x400)                //Set the HASH size for Authentication
    ldr         r2, =(_ld_bootram_end - 0x100)                 //Set the starting address of SIG for Authentication
    #ifdef CONFIG_AUTH_BY_TLRSAKEY
    ldr         r3, =RSA_TLPUB
    bl          MDrv_AESDMA_SecureMain_v2
    #else
    ldr         r3, =0x0
    bl          MDrv_AESDMA_SecureMain_SHA384
    #endif

    //If authentication fail, jump to reset whole system
    cmp         r0, #1
    bne         BootRom_AuthenticationFail
#endif
#endif
#endif

//Configure PAD top for MUX and GPIO (e.g. DDR power)
#ifdef CONFIG_ONEBIN_ENABLE
    bl          Get_Packge_CFG @put result to r1
    ldr         r0, =RamBuffer
    ldr         r2, =PAD
    bl          drv_LoadTbl
    ldr         r0, =RamBuffer
#else
    ldr         r0, =padInitTbl
#endif
    add         r0, r0, #10
    bl          MDrv_WriteRegMaskTbl

#if (LED_CUSTOMIZED)
    RREG        r0, (MS_BUS_RIU_ADDR + (0x0E72 << 1))
    and         r0, r0, #0xff
    ldr         r1, =0x08
    cmp         r0, r1
    beq         BootRom_LedCusEnd
    ldr         r1, =0x09
    cmp         r0, r1
    beq         BootRom_LedCusEnd
    ldr         r1, =0x1c
    cmp         r0, r1
    beq         BootRom_LedCusEnd

    bl          BootRom_LedCus
BootRom_LedCusEnd:
#endif

//================================================================================================
#ifdef CONFIG_MSTAR_STR_ENABLE
    bl          BootRom_StrEntry
#endif

//================================================================================================
#ifndef CONFIG_MSTAR_FAST_STR_BUILD_DC_LOADER
#if defined(CONFIG_ENCRYPTED_TEE_LOADER)
#if defined(CONFIG_MSTAR_FAST_STR_LITE)
    RREG        r0, (MS_BUS_RIU_ADDR + (0x0E70 << 1))
    lsr         r0, r0, #14
    ldr         r1, =0x0003
    cmp         r0, r1
    bne         BootRom_Secure_Teeloader_Init_End
#endif

    bl          BootRom_Secure_Decrypt_Teeloader

#endif
    DBGREG      0x0003

#if (defined(CONFIG_TEE_LOADER) && defined( CONFIG_PROGRAM_EMMC_RPMB_KEY)) || (ERASE_RPMB_DEBUG == 1)
    bl          BootRom_Secure_RPMB_Init
#endif

    bl         getTeeLoaderDecryptFailFlag                     //BootRom_Secure_Decrypt_Teeloader decrypt fail.
    cmp        r0, #1
    beq        BootRom_Secure_DecryptFail
#endif

#if defined(CONFIG_TEE_LOADER) && defined(CONFIG_MSTAR_FAST_STR_LITE)
BootRom_Secure_Teeloader_Init_End:
#endif

    RREG        r0, (MS_BUS_RIU_ADDR + (0x0E70 << 1))
    ldr         r1, =0x0FFF
    bic         r0, r0, r1
    ldr         r1, =0xF000
    cmp         r0, r1
    beq         BootRam_Str_AcProtectFlow
    bl          MDrv_MIU_RestoreProtect

BootRam_Str_AcProtectFlow:

    @//Jump to the entry of BOOTRAM
#if defined(CONFIG_TEE_LOADER)
    b           BootRom_Secure_Teeloader_Entry
#else
    ldr         pc, =BOOTRAM_Entry
#endif

BootRom_DummyLoop:
    b           BootRom_DummyLoop

//-------------------------------------------------------------------------------------------------
// BootRom_SwitchIMI
// @param
// @return None
// @note
//-------------------------------------------------------------------------------------------------
    .global     BootRom_SwitchIMI
BootRom_SwitchIMI:
    ldr         r0, =(MS_BUS_RIU_ADDR + (0x100B00 << 1))
    ldr         r1, [r0, #(0xc8 << 1)]
    orr         r1, r1, #(0x01 << 7)
    str         r1, [r0, #(0xc8 << 1)]

#ifndef CONFIG_BOOT_SEQUENCE_FORCE_USB_UPGRADE_LOADER
    //----------------------------------------------------------
    // switch memory to EMI from usb rom code
    //----------------------------------------------------------
    ldr         r1, =(MS_BUS_RIU_ADDR + (0x100B00 << 1))
    ldr         r0, =0x01
    strb        r0, [r1, #(0x18 << 1)]      @//IMI/EMI clock_mux sel : 0x100b_18 bit [0], 1: EMI,  0: IMI (default)

    DELAYUS     100                         //wait clk_miu_usb stable

    ldr         r0, =(MS_BUS_RIU_ADDR + (0x101E00 << 1))
    ldr         r1, [r0, #(0x5a << 1)]
    bic         r1, r1, #(0x01 << 8)
    str         r1, [r0, #(0x5a << 1)]      //IMI/EMI MIU_MUX sel : 0x101e_5a bit [8], 0: EMI,  1: IMI (default)
#endif

    bx          lr

//-------------------------------------------------------------------------------------------------
// BootRom_PLLRecovery
// @param
// @return None
// @note
//-------------------------------------------------------------------------------------------------
BootRom_PLLRecovery:
    WREG        (MS_BUS_RIU_ADDR + (0x101E26 << 1)), 0x0200     //set ejtag padmux
    WREG        (MS_BUS_RIU_ADDR + (0x101882 << 1)), 0x0404     //Set L3 switch to xtali
    WREG        (MS_BUS_RIU_ADDR + (0x110C72 << 1)), 0x0101     //MIU_256BUS_PLL power down
    WREG        (MS_BUS_RIU_ADDR + (0x110C62 << 1)), 0x0101     //MIU_128BUS_PLL power down

    bx          lr

//================================================================================================
#if !defined(CONFIG_MSTAR_ROM_BOOT_WITH_NAND_FLASH) && \
    !defined(CONFIG_MSTAR_ROM_BOOT_WITH_EMMC_FLASH)
//-------------------------------------------------------------------------------------------------
// BootRom_LoadBootRam
// @param
// @return None
// @note
//-------------------------------------------------------------------------------------------------
BootRom_LoadBootRam:

    ldr         r10, =_ld_bootrom_end
    ldr         r11, =_ld_bootram_start
    ldr         r12, =_ld_bootram_end
    ldr         r9, =_ld_bootram_start
    sub         r12, r12, r9

_CopyDataLoop:
    ldr         r9, [r10], #4
    str         r9, [r11], #4
    subs        r12, r12, #4
    bne         _CopyDataLoop

    bx          lr
#endif

    .globl      gDRAMSize
gDRAMSize:
    .word 0xffffffff

    .globl      gInitialVec
gInitialVec:
    .word 0x00000000
    .word 0x00000000
    .word 0x00000000
    .word 0x00000000

//-------------------------------------------------------------------------------------------------
// BootRom_WriteUartCharactor
// @param
// @return None
// @note
//-------------------------------------------------------------------------------------------------
    .globl      BootRom_WriteUartCharactor
BootRom_WriteUartCharactor:
    ldr         r12, =(MS_BUS_RIU_ADDR + (0x100900 << 1))
    strb        r0, [r12, #(0x80 << 1)]     //REG_C2M     r0, (MS_BUS_RIU_ADDR + (0x100980 << 1))
BootRom_WriteUartCharactor_Loop:
    ldr         r0, [r12, #(0x94 << 1)]     //RREG        r0, (MS_BUS_RIU_ADDR + (0x100994 << 1))
    and         r0, r0, #0x0060
    cmp         r0, #0x0060
    bne         BootRom_WriteUartCharactor_Loop

    bx          lr

//-------------------------------------------------------------------------------------------------
// BootRom_WriteUartString
// @param
// @return None
// @note
//-------------------------------------------------------------------------------------------------
    .globl      BootRom_WriteUartString
BootRom_WriteUartString:

    ldrb        r11, [r0], #2
    and         r11, r11, #0xff
    cmp         r11, #0x00
    beq         BootRom_WriteUartString_Exit

    ldr         r12, =(MS_BUS_RIU_ADDR + (0x100900 << 1))
    str         r11, [r12, #(0x80 << 1)]     //REG_C2M     r0, (MS_BUS_RIU_ADDR + (0x100980 << 1))
BootRom_WriteUartString_Loop:
    ldr         r11, [r12, #(0x94 << 1)]     //RREG        r0, (MS_BUS_RIU_ADDR + (0x100994 << 1))
    and         r11, r11, #0x60
    cmp         r11, #0x60
    bne         BootRom_WriteUartString_Loop
    b           BootRom_WriteUartString

BootRom_WriteUartString_Exit:

    bx          lr

//-------------------------------------------------------------------------------------------------
// BootRom_SetL4Clock
// @param
// @return None
// @note
//-------------------------------------------------------------------------------------------------
BootRom_SetL4Clock:

    //Set L4 clock MUX_1 to 24MHz, Set fwp clock MIU_1 to 24MHz
    ldr         r1, =(MS_BUS_RIU_ADDR + (0x101800 << 1))
    ldr         r0, =0x00
    strb        r0, [r1, #(0x82 << 1)]

    //Set L4 clock MUX_2 from 432MHz to MIU clk
    ldr         r0, =0x01
    strb        r0, [r1, #(0x84 << 1)]

    //Set fwp clock MIU_2 from MIU clk to ARMPLL clk
    ldr         r0, =0x01
    strb        r0, [r1, #((0x9c << 1) + 1)]

    //Set L4 clock MUX_1 from 24MHz to MIU clk, Set fwp clock MIU_1 from 24MHz to ARMPLL clk
    ldr         r0, =0x80
    strb        r0, [r1, #(0x82 << 1)]

    bx          lr

//-------------------------------------------------------------------------------------------------
// BootRom_StrEntry
// @param  None
// @return None
// @note   None
//-------------------------------------------------------------------------------------------------
#ifdef CONFIG_MSTAR_STR_ENABLE
    .global     BootRom_StrEntry
BootRom_StrEntry:

    mov         r8, lr

.if (MSTAR_STR_SBOOT_RESUME == 1)
    bl          read_wkup_pmu
    bl          put_reg_val

    is_slept
    bne         1f

    set_wakeup
    b           2f

1:
    eor         r0, r0, r0
    bl          write_wkup_pmu

2:
    is_wakeup
    bne         3f
    PUTK        'W'
    PUTK        'K'
    PUTK        'P'
    bl          read_wkup_pmu

    bic         r0, r0, #WAKEUP_FLAG_MASK
    mov         r0, r0, lsl #16             // wake up info addr
    ldmia       r0, {r1-r2}
    ldr         r0, =MSTAR_SLEEP_MAGIC
    cmp         r1, r0
    bne         3f

    PUTK        'J'
    cmp         r2, #0
    beq         3f

    PUTK        'M'
    mov         pc, r2                      // jump to wakup addr
3:
.endif

    mov         lr, r8
    bx          lr

#endif

//================================================================================================
#ifdef CONFIG_MSTAR_STR_ENABLE
#if 0   //calculate CRC for STR debug
MEM_REGION1_ST      = 0x00200000
MEM_REGION1_SZ      = 0x09F00000
//MEM_REGION2_ST   = 0x10E00000    //MIU0
//MEM_REGION2_SZ   = 0x0C200000    //MIU0

MEM_REGION2_ST      = 0x01800000    //MIU1
MEM_REGION2_SZ      = 0x0E800000    //MIU1

//Input: r0-region address   r1-resion size
//Output: r0-CRC value
BDMABank = 0x1F201200
BDMACRC_Calc_MIU:
    ldr         r2, =BDMABank

    mov         r3, #0
    str         r3, [r2, #(0x0c<<2)]
    str         r3, [r2, #(0x0d<<2)]
// mov         r3, #0x0340
// str         r3, [r2, #(0x02<<2)]

    str         r0, [r2, #(0x04<<2)]
    str         r0, [r2, #(0x06<<2)]
    lsr         r0, r0, #16
    str         r0, [r2, #(0x05<<2)]
    str         r0, [r2, #(0x07<<2)]

    str         r1, [r2, #(0x08<<2)]
    lsr         r1, r1, #16
    str         r1, [r2, #(0x09<<2)]

    ldr         r3, =0x1DB7
    str         r3, [r2, #(0x0a<<2)]
    ldr         r3, =0x04c1
    str         r3, [r2, #(0x0b<<2)]

    ldr         r3, [r2]
    orr         r3, r3, #1
    str         r3, [r2]

BDMACRC_Calc_agn:
    ldr         r3, [r2, #(0x01<<2)]
    tst         r3, #0x08
    beq         BDMACRC_Calc_agn

    ldr         r3, [r2, #(0x0c<<2)]
    ldr         r0, [r2, #(0x0d<<2)]
    orr         r0, r3, r0, LSL #16

    mov         pc, lr

 SBootMemCRCCheck:
    mov         r8, lr
    PUTK        'S'
    PUTK        'B'
    PUTK        'O'
    PUTK        'O'
    PUTK        'T'
    PUTK        ' '
    PUTK        'C'
    PUTK        'R'
    PUTK        'C'
    PUTK        ':'

    PUTK        '\n'
    PUTK        '\r'

    PUTK        '1'
    PUTK        '.'
    ldr         r0, =MEM_REGION1_ST
    ldr         r1, =MEM_REGION1_SZ
    WREG        (MS_BUS_RIU_ADDR + (0x100904 << 1)), 0x0340
    bl          BDMACRC_Calc_MIU
    bl          put_reg_val
    PUTK        '\n'
    PUTK        '\r'

    PUTK        '2'
    PUTK        '.'
    ldr         r0, =MEM_REGION2_ST
    ldr         r1, =MEM_REGION2_SZ
    WREG        (MS_BUS_RIU_ADDR + (0x100904 << 1)), 0x0341
    bl          BDMACRC_Calc_MIU
    bl          put_reg_val
    PUTK        '\n'
    PUTK        '\r'
    mov         pc, r8
    .ltorg
#endif

.if (MSTAR_STR_SBOOT_RESUME == 1)
read_wkup_pmu:
    ldr         r2, =PMU_WAKEUP_ADDR_REGL
    ldr         r0, [r2]

    ldr         r2, =PMU_WAKEUP_ADDR_REGH
    ldr         r1, [r2]

    and         r0, r0, #PMU_WAKEUP_ADDR_LMASK
    and         r1, r1, #PMU_WAKEUP_ADDR_HMASK
    orr         r0, r0, r1
    mov         pc, lr
    .ltorg

write_wkup_pmu:
    ldr         r3, =PMU_WAKEUP_ADDR_REGL
    ldr         r1, [r3]
    bic         r1, #PMU_WAKEUP_ADDR_LMASK
    and         r2, r0, #PMU_WAKEUP_ADDR_LMASK
    orr         r1, r1, r2
    str         r1, [r3]

    ldr         r3, =PMU_WAKEUP_ADDR_REGH
    ldr         r1, [r3]
    bic         r1, #PMU_WAKEUP_ADDR_HMASK
    and         r2, r0, #PMU_WAKEUP_ADDR_HMASK
    orr         r1, r1, r2
    str         r1, [r3]
    mov         pc, lr
    .ltorg
.endif

text_tbl: .short '0','1','2','3','4','5','6','7','8','9','A','B','C','D','E','F'

// r9-r12 destroyed
put_reg_val:
    mov         r9, #32
    mov         r11, #0x0F
40:
    sub         r9, #4
    and         r10, r11, r0, LSR r9
    ldr         r12, =text_tbl
    add         r12, r12, r10, lsl #1
    ldr         r10,  [r12]
    mov         r12, #0x1F000000
    orr         r12, r12, #0x00200000
    orr         r12, r12, #0x1300
    strb        r10,[r12]
    cmp         r9, #0
    bgt         40b

    mov         r10, #'-'
    strb        r10,[r12]

    mov         pc, lr
    .ltorg
#endif

BootRom_AuthenticationFail:
    DPUTK       '\n'
    DPUTK       '\r'
    DPUTK       'A'
    DPUTK       'U'
    DPUTK       'T'
    DPUTK       'H'
    DPUTK       '_'
    DPUTK       'F'
    DPUTK       'A'
    DPUTK       'I'
    DPUTK       'L'

BootRom_AuthenticationFailLoop:
    b           BootRom_AuthenticationFailLoop

#ifdef CONFIG_MSTAR_EFUSE_DDR_ATOP
//-------------------------------------------------------------------------------------------------
// Initial DDR ATOP Trimming Control Setting
// @param
// @return None
// @note
//-------------------------------------------------------------------------------------------------
    .global     BootRom_InitDdrAtopTrimming
BootRom_InitDdrAtopTrimming:

    push        {lr}

//Initial DDR ATOP Trimming Control Setting
#if !defined(CONFIG_MIU0_DRAM_NONE)
    ldr         r0, =0x0138
    ldr         r1, =(MS_BUS_RIU_ADDR + (0x151500 << 1))
    ldr         r2, =(MS_BUS_RIU_ADDR + (0x152b00 << 1))
    bl          BootRom_InitDdrAtopDccTrimmingControl

    mov         r8, r0
    ldr         r0, =0x0138
    ldr         r1, =(MS_BUS_RIU_ADDR + (0x151500 << 1))
    bl          BootRom_InitDdrAtopTrimmingControl
#endif //CONFIG_MIU0_DRAM_NONE

#if !defined(CONFIG_MIU1_DRAM_NONE)
    ldr         r0, =0x013c
    ldr         r1, =(MS_BUS_RIU_ADDR + (0x151600 << 1))
    ldr         r2, =(MS_BUS_RIU_ADDR + (0x152c00 << 1))
    bl          BootRom_InitDdrAtopDccTrimmingControl

    mov         r8, r0
    ldr         r0, =0x013c
    ldr         r1, =(MS_BUS_RIU_ADDR + (0x151600 << 1))
    bl          BootRom_InitDdrAtopTrimmingControl

BootRom_Miu1DdrTrimEnd:
#endif //CONFIG_MIU1_DRAM_NONE

    pop         {lr}
    bx          lr


//-------------------------------------------------------------------------------------------------
// BootRom_InitDdrAtopTrimmingControl
// @param
// @return None
// @note
//-------------------------------------------------------------------------------------------------
    .global     BootRom_InitDdrAtopTrimmingControl
BootRom_InitDdrAtopTrimmingControl:

    mov         r11, lr

    //Get Trim Value of DDR_ATOP in eFuse
    ldr         r5, =(MS_BUS_RIU_ADDR + (0x002000 << 1))
    str         r0, [r5, #(0x50 << 1)]
    orr         r0, r0, #0x2000
    str         r0, [r5, #(0x50 << 1)]

BootRom_ReadEfuse_DdrAtopLoop_0:

    ldr         r0, [r5, #(0x50 << 1)]
    and         r0, r0, #(0x0001 << 13)
    cmp         r0, #0
    bne         BootRom_ReadEfuse_DdrAtopLoop_0

    ldr         r6, [r5, #(0x58 << 1)]
    ldr         r7, [r5, #(0x5a << 1)]

    mov         r7, r7, lsl #16
    orr         r0, r6, r7

    bl          BootRom_DdrDrivingControl

    // MIU_drvcal_offset
    and         r4, r0, #(0x01 << 16)
    cmp         r4, #0
    beq         BootRom_InitDdrAtopTrimmingControlExit

    ldr         r2, [r1, #(0xc2 << 1)]
    bic         r2, r2, #(0xff << 8)
    and         r4, r0, #(0xff << 8)
    orr         r2, r2, r4
    str         r2, [r1, #(0xc2 << 1)]

BootRom_InitDdrAtopTrimmingControlExit:

    mov         lr, r11
    bx          lr


//-------------------------------------------------------------------------------------------------
// BootRom_DdrDrivingControl
// @param
// @return None
// @note
//-------------------------------------------------------------------------------------------------
    .global     BootRom_DdrDrivingControl
BootRom_DdrDrivingControl:
BootRom_DdrDrivingControl_DRVP:
    mov         r10, lr
    //MIU_drvp
    and         r4, r0, #(0x01 << 3)
    cmp         r4, #0
    beq         BootRom_DdrDrivingControl_DRVN

    //eFuse IO[2:0] = Driving Strength
    and         r4, r0, #0x07

    cmp         r8, #1
    beq         BootRom_DdrDrivingControl_DRVP_MCLK_End

    //clkp: {0x1516_55[5:0]}
    ldr         r2, [r1, #(0xaa << 1)]
    and         r2, r2, #(0x3f << 0)
    lsr         r2, r2, #0

    bl          BootRom_DdrAtopTrimmingDataProcess

    ldr         r5, [r1, #(0xaa << 1)]
    bic         r5, r5, #(0x3f << 0)
    and         r6, r2, #0x3f
    lsl         r6, r6, #0
    orr         r5, r5, r6
    str         r5, [r1, #(0xaa << 1)]

    //clkn: {0x1516_55[13:8]}
    ldr         r2, [r1, #(0xaa << 1)]
    and         r2, r2, #(0x3f << 8)
    lsr         r2, r2, #8

    bl          BootRom_DdrAtopTrimmingDataProcess

    ldr         r5, [r1, #(0xaa << 1)]
    bic         r5, r5, #(0x3f << 8)
    and         r6, r2, #0x3f
    lsl         r6, r6, #8
    orr         r5, r5, r6
    str         r5, [r1, #(0xaa << 1)]

BootRom_DdrDrivingControl_DRVP_MCLK_End:
    //cs: {0x1516_56[5:0]}
    ldr         r2, [r1, #(0xac << 1)]
    and         r2, r2, #(0x3f << 0)
    lsr         r2, r2, #0

    bl          BootRom_DdrAtopTrimmingDataProcess

    ldr         r5, [r1, #(0xac << 1)]
    bic         r5, r5, #(0x3f << 0)
    and         r6, r2, #0x3f
    lsl         r6, r6, #0
    orr         r5, r5, r6
    str         r5, [r1, #(0xac << 1)]

    //cmd: {0x1516_56[13:8]}
    ldr         r2, [r1, #(0xac << 1)]
    and         r2, r2, #(0x3f << 8)
    lsr         r2, r2, #8

    bl          BootRom_DdrAtopTrimmingDataProcess

    ldr         r5, [r1, #(0xac << 1)]
    bic         r5, r5, #(0x3f << 8)
    and         r6, r2, #0x3f
    lsl         r6, r6, #8
    orr         r5, r5, r6
    str         r5, [r1, #(0xac << 1)]

    //dqsp: {0x1516_57[5:0]}
    ldr         r2, [r1, #(0xae << 1)]
    and         r2, r2, #(0x3f << 0)
    lsr         r2, r2, #0

    bl          BootRom_DdrAtopTrimmingDataProcess

    ldr         r5, [r1, #(0xae << 1)]
    bic         r5, r5, #(0x3f << 0)
    and         r6, r2, #0x3f
    lsl         r6, r6, #0
    orr         r5, r5, r6
    str         r5, [r1, #(0xae << 1)]

    //dqsn: {0x1516_57[13:8]}
    ldr         r2, [r1, #(0xae << 1)]
    and         r2, r2, #(0x3f << 8)
    lsr         r2, r2, #8

    bl          BootRom_DdrAtopTrimmingDataProcess

    ldr         r5, [r1, #(0xae << 1)]
    bic         r5, r5, #(0x3f << 8)
    and         r6, r2, #0x3f
    lsl         r6, r6, #8
    orr         r5, r5, r6
    str         r5, [r1, #(0xae << 1)]

    //dq: {0x1516_58[5:0]}
    ldr         r2, [r1, #(0xb0 << 1)]
    and         r2, r2, #(0x3f << 0)
    lsr         r2, r2, #0

    bl          BootRom_DdrAtopTrimmingDataProcess

    ldr         r5, [r1, #(0xb0 << 1)]
    bic         r5, r5, #(0x3f << 0)
    and         r6, r2, #0x3f
    lsl         r6, r6, #0
    orr         r5, r5, r6
    str         r5, [r1, #(0xb0 << 1)]

    //dqh: {0x1516_58[13:8]}
    ldr         r2, [r1, #(0xb0 << 1)]
    and         r2, r2, #(0x3f << 8)
    lsr         r2, r2, #8

    bl          BootRom_DdrAtopTrimmingDataProcess

    ldr         r5, [r1, #(0xb0 << 1)]
    bic         r5, r5, #(0x3f << 8)
    and         r6, r2, #0x3f
    lsl         r6, r6, #8
    orr         r5, r5, r6
    str         r5, [r1, #(0xb0 << 1)]

    //dqsph: {0x1516_59[5:0]}
    ldr         r2, [r1, #(0xb2 << 1)]
    and         r2, r2, #(0x3f << 0)
    lsr         r2, r2, #0

    bl          BootRom_DdrAtopTrimmingDataProcess

    ldr         r5, [r1, #(0xb2 << 1)]
    bic         r5, r5, #(0x3f << 0)
    and         r6, r2, #0x3f
    lsl         r6, r6, #0
    orr         r5, r5, r6
    str         r5, [r1, #(0xb2 << 1)]

    //dqsnh: {0x1516_59[13:8]}
    ldr         r2, [r1, #(0xb2 << 1)]
    and         r2, r2, #(0x3f << 8)
    lsr         r2, r2, #8

    bl          BootRom_DdrAtopTrimmingDataProcess

    ldr         r5, [r1, #(0xb2 << 1)]
    bic         r5, r5, #(0x3f << 8)
    and         r6, r2, #0x3f
    lsl         r6, r6, #8
    orr         r5, r5, r6
    str         r5, [r1, #(0xb2 << 1)]

BootRom_DdrDrivingControl_DRVN:

    //MIU_drvn
    and         r4, r0, #(0x01 << 7)
    cmp         r4, #0
    beq         BootRom_DdrDrivingControl_Exit

    //eFuse IO[2:0] = Driving Strength
    lsr         r4, r0, #0x4
    and         r4, r4, #0x7

    cmp         r8, #1
    beq         BootRom_DdrDrivingControl_DRVN_MCLK_End

    //clkp: {0x1516_50[5:0]}
    ldr         r2, [r1, #(0xa0 << 1)]
    and         r2, r2, #(0x3f << 0)
    lsr         r2, r2, #0

    bl          BootRom_DdrAtopTrimmingDataProcess

    ldr         r5, [r1, #(0xa0 << 1)]
    bic         r5, r5, #(0x3f << 0)
    and         r6, r2, #0x3f
    lsl         r6, r6, #0
    orr         r5, r5, r6
    str         r5, [r1, #(0xa0 << 1)]

    //clkn: {0x1516_50[13:8]}
    ldr         r2, [r1, #(0xa0 << 1)]
    and         r2, r2, #(0x3f << 8)
    lsr         r2, r2, #8

    bl          BootRom_DdrAtopTrimmingDataProcess

    ldr         r5, [r1, #(0xa0 << 1)]
    bic         r5, r5, #(0x3f << 8)
    and         r6, r2, #0x3f
    lsl         r6, r6, #8
    orr         r5, r5, r6
    str         r5, [r1, #(0xa0 << 1)]

BootRom_DdrDrivingControl_DRVN_MCLK_End:
    //cs: {0x1516_51[5:0]}
    ldr         r2, [r1, #(0xa2 << 1)]
    and         r2, r2, #(0x3f << 0)
    lsr         r2, r2, #0

    bl          BootRom_DdrAtopTrimmingDataProcess

    ldr         r5, [r1, #(0xa2 << 1)]
    bic         r5, r5, #(0x3f << 0)
    and         r6, r2, #0x3f
    lsl         r6, r6, #0
    orr         r5, r5, r6
    str         r5, [r1, #(0xa2 << 1)]

    //cmd: {0x1516_51[13:8]}
    ldr         r2, [r1, #(0xa2 << 1)]
    and         r2, r2, #(0x3f << 8)
    lsr         r2, r2, #8

    bl          BootRom_DdrAtopTrimmingDataProcess

    ldr         r5, [r1, #(0xa2 << 1)]
    bic         r5, r5, #(0x3f << 8)
    and         r6, r2, #0x3f
    lsl         r6, r6, #8
    orr         r5, r5, r6
    str         r5, [r1, #(0xa2 << 1)]

    //dqsp: {0x1516_52[5:0]}
    ldr         r2, [r1, #(0xa4 << 1)]
    and         r2, r2, #(0x3f << 0)
    lsr         r2, r2, #0

    bl          BootRom_DdrAtopTrimmingDataProcess

    ldr         r5, [r1, #(0xa4 << 1)]
    bic         r5, r5, #(0x3f << 0)
    and         r6, r2, #0x3f
    lsl         r6, r6, #0
    orr         r5, r5, r6
    str         r5, [r1, #(0xa4 << 1)]

    //dqsn: {0x1516_52[13:8]}
    ldr         r2, [r1, #(0xa4 << 1)]
    and         r2, r2, #(0x3f << 8)
    lsr         r2, r2, #8

    bl          BootRom_DdrAtopTrimmingDataProcess

    ldr         r5, [r1, #(0xa4 << 1)]
    bic         r5, r5, #(0x3f << 8)
    and         r6, r2, #0x3f
    lsl         r6, r6, #8
    orr         r5, r5, r6
    str         r5, [r1, #(0xa4 << 1)]

    //dq: {0x1516_53[5:0]}
    ldr         r2, [r1, #(0xa6 << 1)]
    and         r2, r2, #(0x3f << 0)
    lsr         r2, r2, #0

    bl          BootRom_DdrAtopTrimmingDataProcess

    ldr         r5, [r1, #(0xa6 << 1)]
    bic         r5, r5, #(0x3f << 0)
    and         r6, r2, #0x3f
    lsl         r6, r6, #0
    orr         r5, r5, r6
    str         r5, [r1, #(0xa6 << 1)]

    //dqh: {0x1516_53[13:8]}
    ldr         r2, [r1, #(0xa6 << 1)]
    and         r2, r2, #(0x3f << 8)
    lsr         r2, r2, #8

    bl          BootRom_DdrAtopTrimmingDataProcess

    ldr         r5, [r1, #(0xa6 << 1)]
    bic         r5, r5, #(0x3f << 8)
    and         r6, r2, #0x3f
    lsl         r6, r6, #8
    orr         r5, r5, r6
    str         r5, [r1, #(0xa6 << 1)]

    //dqsph: {0x1516_54[5:0]}
    ldr         r2, [r1, #(0xa8 << 1)]
    and         r2, r2, #(0x3f << 0)
    lsr         r2, r2, #0

    bl          BootRom_DdrAtopTrimmingDataProcess

    ldr         r5, [r1, #(0xa8 << 1)]
    bic         r5, r5, #(0x3f << 0)
    and         r6, r2, #0x3f
    lsl         r6, r6, #0
    orr         r5, r5, r6
    str         r5, [r1, #(0xa8 << 1)]

    //dqsnh: {0x1516_54[13:8]}
    ldr         r2, [r1, #(0xa8 << 1)]
    and         r2, r2, #(0x3f << 8)
    lsr         r2, r2, #8

    bl          BootRom_DdrAtopTrimmingDataProcess

    ldr         r5, [r1, #(0xa8 << 1)]
    bic         r5, r5, #(0x3f << 8)
    and         r6, r2, #0x3f
    lsl         r6, r6, #8
    orr         r5, r5, r6
    str         r5, [r1, #(0xa8 << 1)]

BootRom_DdrDrivingControl_Exit:
    mov         lr, r10
    bx          lr

//-------------------------------------------------------------------------------------------------
// BootRom_DdrAtopTrimmingDataProcess
// @param  r2: DDR ATOP value, r4: efuse value
// @return None
// @note r3,r4,r5 used
//-------------------------------------------------------------------------------------------------
    .global     BootRom_DdrAtopTrimmingDataProcess
BootRom_DdrAtopTrimmingDataProcess:

    //Check Driving Strength Group ([+4], [0, -4]
    and         r5, r4, #(0x01 << 2)
    cmp         r5, #0
    beq         BootRom_DdrAtopTrimmingDataProcess_1_1

BootRom_DdrAtopTrimmingDataProcess_Round_1_0:

    //Driving Strength Group [+4]
    and         r5, r4, #0x03

    //If Driving Strength was 2, That is a Fail Case
    cmp         r5, #0x2
    beq         BootRom_InitDdrAtopTrimmingDataProcessExit

    //If Driving Strength was 3, That is a Fail Case
    cmp         r5, #0x3
    beq         BootRom_InitDdrAtopTrimmingDataProcessExit

    //Add Driving Strength in eFuse
    add         r2, r2, #0x04

    cmp         r2, #0x3f
    ble         BootRom_InitDdrAtopTrimmingDataProcessExit

    ldr         r2, =0x3f
    b           BootRom_InitDdrAtopTrimmingDataProcessExit

BootRom_DdrAtopTrimmingDataProcess_1_1:

    //Driving Strength Group [0, -4]
    and         r5, r4, #0x03

    //If Driving Strength was 2, That is a Fail Case
    cmp         r5, #0x2
    beq         BootRom_InitDdrAtopTrimmingDataProcessExit

    //If Driving Strength was 3, That is a Fail Case
    cmp         r5, #0x3
    beq         BootRom_InitDdrAtopTrimmingDataProcessExit

    cmp         r5, #0x0
    beq         BootRom_InitDdrAtopTrimmingDataProcessExit

    //lsl       r5, #1
    cmp         r2, r5
    blt         BootRom_DdrAtopTrimmingDataProcess_1_2

    //Subtract Driving Strength in eFuse
    sub         r2, r2, #0x04
    b           BootRom_InitDdrAtopTrimmingDataProcessExit

BootRom_DdrAtopTrimmingDataProcess_1_2:

    //If The Default Value is less than The Value of Driving Strength, Force to 0
    ldr         r2, =0x00

BootRom_InitDdrAtopTrimmingDataProcessExit:

    bx          lr

#endif

//-------------------------------------------------------------------------------------------------
// BootRom_InitDdrAtopDccTrimmingControl
// @param
// @return None
// @note
//-------------------------------------------------------------------------------------------------
    .global     BootRom_InitDdrAtopDccTrimmingControl
BootRom_InitDdrAtopDccTrimmingControl:

    mov         r11, lr

    ldr         r3, [r2, #(0x20 << 1)]
    and         r3, r3, #0x1f
    cmp         r3, #0x3
    beq         BootRom_InitDdrAtopDccTrimmingControl_Exit_NoTrim

    //Get Trim Value of DDR_ATOP (MIU_dcc) in eFuse
    ldr         r5, =(MS_BUS_RIU_ADDR + (0x002000 << 1))
    str         r0, [r5, #(0x50 << 1)]
    orr         r0, r0, #0x2000
    str         r0, [r5, #(0x50 << 1)]

BootRom_ReadEfuse_DdrAtopDccLoop_0:

    ldr         r0, [r5, #(0x50 << 1)]
    and         r0, r0, #(0x0001 << 13)
    cmp         r0, #0
    bne         BootRom_ReadEfuse_DdrAtopDccLoop_0

    ldr         r6, [r5, #(0x58 << 1)]
    ldr         r7, [r5, #(0x5a << 1)]

    mov         r7, r7, lsl #16
    orr         r0, r6, r7

    //MIU_dcc
    //Activateefuse
    and         r4, r0, #(0x01 << 25)
    cmp         r4, #0
    beq         BootRom_InitDdrAtopDccTrimmingControl_Exit_NoTrim

    //Check trim value
    and         r4, r0, #(0x7F << 17)
    cmp         r4, #0
    beq         BootRom_InitDdrAtopDccTrimmingControl_Exit

    and         r4, r0, #(0x07 << 17)
    lsr         r4, r4, #17
    cmp         r4, #6
    bgt         BootRom_InitDdrAtopDccTrimmingControl_Exit

    //Check sign bit
    and         r4, r0, #(0x01 << 24)
    cmp         r4, #0
    bne         BootRom_InitDdrAtopDccTrimmingControl_sign_1


    //0x1515_55[13:8] + (trim value * 2)  0x1515_50[5:0] + (trim value * 2)
    and         r4, r0, #(0x07 << 17)
    lsr         r4, r4, #16     // trim value * 2
    ldr         r5, [r1, #(0xaa << 1)]
    lsl         r6, r4, #8
    add         r5, r5, r6
    str         r5, [r1, #(0xaa << 1)]
    ldr         r5, [r1, #(0xa0 << 1)]
    add         r5, r5, r4
    str         r5, [r1, #(0xa0 << 1)]

    b           BootRom_InitDdrAtopDccTrimmingControl_Exit

BootRom_InitDdrAtopDccTrimmingControl_sign_1:

    //0x1515_50[13:8] + (trim value * 2)  0x1515_55[5:0] + (trim value * 2)
    and         r4, r0, #(0x07 << 17)
    lsr         r4, r4, #16     // trim value * 2
    ldr         r5, [r1, #(0xa0 << 1)]
    lsl         r6, r4, #8
    add         r5, r5, r6
    str         r5, [r1, #(0xa0 << 1)]
    ldr         r5, [r1, #(0xaa << 1)]
    add         r5, r5, r4
    str         r5, [r1, #(0xaa << 1)]

BootRom_InitDdrAtopDccTrimmingControl_Exit:
    mov         r0, #0x1
    mov         lr, r11
    bx          lr

BootRom_InitDdrAtopDccTrimmingControl_Exit_NoTrim:
    mov         r0, #0x0
    mov         lr, r11
    bx          lr

#if defined(LED_CUSTOMIZED)
//-------------------------------------------------------------------------------------------------
// BootRom_LedCus
// @param
// @return None
// @note
//-------------------------------------------------------------------------------------------------
    .global     BootRom_LedCus
BootRom_LedCus:
    // set GPIO to PWM mode
    // reg[0e1c]#5 = 0b
    WREG        (MS_BUS_RIU_ADDR + (0x0e38 << 1)), 0x7704
    // set PWM DIV
    // reg[0e68]
    WREG        (MS_BUS_RIU_ADDR + (0x0ed0 << 1)), 0x00FF
    // set PWM Duty
    // reg[0e69]
    WREG        (MS_BUS_RIU_ADDR + (0x0ed2 << 1)), 0x5B8D
    // set PWM Period
    // reg[0e6a]
    WREG        (MS_BUS_RIU_ADDR + (0x0ed4 << 1)), 0xB71A
    bx          lr
#endif

//-------------------------------------------------------------------------------------------------
// Miu_DramSizeCheck
// @param
// @return None
// @note
//-------------------------------------------------------------------------------------------------
#ifdef ADAPTIVE
Miu_DramSizeCheck:

    //Disable Boundry Check
    ldr         r2, =0x0
    str         r2, [r0, #(0xDE << 1)]

    ldr         r2, =0xA0000000
    ldr         r3, =0x0
    str         r3, [r2]

Miu_DramSize128M:
    ldr         r4, =0xA8000000
    ldr         r3, =0x7
    str         r3, [r4]
    ldr         r5, [r2]
    cmp         r3, r5
    beq         Miu_DramSizeSet

Miu_DramSize256M:
    ldr         r4, =0xB0000000
    ldr         r3, =0x8
    str         r3, [r4]
    ldr         r5, [r2]
    cmp         r3, r5
    beq         Miu_DramSizeSet

Miu_DramSize512M:
    ldr         r4, =0xC0000000
    ldr         r3, =0x9
    str         r3, [r4]
    ldr         r5, [r2]
    cmp         r3, r5
    beq         Miu_DramSizeSet

Miu_DramSize1024M:
    ldr         r3, =0xA

Miu_DramSizeSet:

    ldr         r2, [r1, #(0xd2 << 1)]
    bic         r2, #0xf000
    orr         r2, r3, lsl #12
    str         r2, [r1, #(0xd2 << 1)]

    //Enable Boundry Check
    ldr         r2, =0x3
    str         r2, [r0, #(0xDE << 1)]

    bx          lr
#endif

BootRom_Enable_BitOperation:
    // enable bit operation before bank 0x1001 lock by seal
    ldr         r1, =(MS_BUS_RIU_ADDR + (0x100100 << 1))
    ldr         r0, [r1, #(0x2e << 1)]
    orr         r0, r0, #0x1
    str         r0, [r1, #(0x2e << 1)]

    bx          lr


#ifndef CONFIG_MSTAR_FAST_STR_BUILD_DC_LOADER
Copy_Hash1_Dc_Bin:
    ldr         r4, =0x4
Copy_Hash1_Dc_Bin_Loop:
    cmp         r4, r2
    bgt         Copy_Hash1_Dc_Bin_Exit
    ldr         r3, [r0], #0x04
    str         r3, [r1], #0x04
    add         r4, r4, #0x04
    b           Copy_Hash1_Dc_Bin_Loop
Copy_Hash1_Dc_Bin_Exit:
    bx          lr
#endif

amzn_identifier:
    .ascii "YAMA"
#if defined(CONFIG_MTK_BD_MT5889_M3V1_B2_S)
    // sboot version <LO, HI>
    .byte 0x1B, 0x00
    .ascii "MONT"
#elif defined(CONFIG_MTK_BD_MT5889_M3V1_B2_S_SANTA)
    // sboot version <LO, HI>
    .byte 0x08, 0x00
    .ascii "SANT"
#endif
