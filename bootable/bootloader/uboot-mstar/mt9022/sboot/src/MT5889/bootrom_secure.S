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

//-------------------------------------------------------------------------------------------------
// Bootrom_Secure_Init
// @param
// @return None
// @note
//-------------------------------------------------------------------------------------------------
    .global     Bootrom_Secure_Init
Bootrom_Secure_Init:
    push        {lr}

    push        {r0}
    DBGREG      0xDEE1
    bl          MDrv_SEAL_Init
    cmp         r0, #1
    bne         BootRom_Secure_AuthenticationFail
    DBGREG      0xDEE2
    ldr         r0, =(_ld_TEE_LDR_load_start - CONFIG_MIU0_BUSADDR) @//Set the star address of Secure Range
    ldr         r1, =0x0
    ldr         r2, =(_ld_TEE_LDR_load_end   - CONFIG_MIU0_BUSADDR) @//Set the end address of Secure Range
    add         r2, #0x10000                                        @//Secure range end=_ld_TEE_LDR_load_end+stack/bss session(64KB)
    movw        r6, #0xfff                                          @//4K align
    add         r2, r6
    mov         r2, r2, LSR#12
    mov         r2, r2, LSL#12
    ldr         r3, =0x0
    ldr         r7, =0x3                                            @//SEAL_ATTR_SECURE_RW (0x03),
    str         r7, [sp, #0]
    bl          MDrv_SEAL_SetSecureRange
    cmp         r0, #1
    bne         BootRom_Secure_AuthenticationFail

    pop         {r0}
    pop         {lr}
    bx          lr

//-------------------------------------------------------------------------------------------------
// BootRom_Secure_LoadTeeLoader
// @param
// @return None
// @note
//-------------------------------------------------------------------------------------------------
    .global     BootRom_Secure_LoadTeeLoader
BootRom_Secure_LoadTeeLoader:
    push        {lr}
#if defined(CONFIG_MSTAR_ROM_BOOT_WITH_NAND_FLASH)
    bl          BootRom_SwitchIMI
    bl          GetBody_sizeFromTLHeader
    mov         r1, r0
    add         r1, r1 ,#0x200
    add         r1, r1 ,#0x400
    bl          GetLoadAddrLFromTLHeader

    bl          drvNAND_Load2ndBL

#elif defined(CONFIG_MSTAR_ROM_BOOT_WITH_EMMC_FLASH)
    bl          BootRom_SwitchIMI
#ifndef CONFIG_MSTAR_FAST_STR_BUILD_DC_LOADER
    ldr         r0, =_ld_TEE_LDR_load_start
    ldr         r1, =_ld_TEE_LDR_size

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
    #error      "Teeloader only support NAND / eMMC boot"
#endif

#ifdef CONFIG_MSTAR_AUTHEN_ENABLE
#ifndef CONFIG_MSTAR_FAST_STR_BUILD_DC_LOADER
    ldr         r0, =_ld_TEE_LDR_load_start                    //Set the starting address of HASH for Authentication
    ldr         r1, =(_ld_TEE_LDR_size - 0x400)                //Set the HASH size for Authentication
    ldr         r2, =(_ld_TEE_LDR_load_end - 0x100)            //Set the starting address of SIG for Authentication
    #ifdef CONFIG_AUTH_BY_TLRSAKEY
    ldr         r3, =RSA_TLPUB
    bl          MDrv_AESDMA_SecureMain_v2
    #else
    ldr         r3, =0x0
    bl          MDrv_AESDMA_SecureMain_SHA384
    #endif

    //If authentication fail, jump to reset whole system
    cmp         r0, #1
    bne         BootRom_Secure_AuthenticationFail
#endif
#endif

    pop         {lr}
    bx          lr

//-------------------------------------------------------------------------------------------------
// BootRom_Secure_Decrypt_Teeloader
// @param
// @return None
// @note
//-------------------------------------------------------------------------------------------------
    .global     BootRom_Secure_Decrypt_Teeloader
BootRom_Secure_Decrypt_Teeloader:
    push        {lr}

    push        {r0}
    push        {r0}
    push        {r0}

#ifndef CONFIG_MSTAR_FAST_STR_BUILD_DC_LOADER
    DBGREG      0xDEE3
#if defined(CONFIG_DECRYPT_BY_TLAESKEY)
    ldr         r10, = AES_TLENC
    ldr         r11, = _ld_TEE_LDR_load_end
    ldr         r12, = 32
    MEMCPY32
    ldr         r0, = (_ld_TEE_LDR_load_end - CONFIG_MIU0_BUSADDR)  @//Set the starting address for AES Decrypt
    ldr         r1, = 32                                            @//Set the size for AES Decrypt
    ldr         r2, = 0x0                                           @//Don't care
    ldr         r3, = 0xA100                                        @//AESDMA_ENGINE_CBC
    ldr         r7, = 0x110                                         @//E_AESDMA_UNIFORM256KEY0 = 0x110,
    str         r7, [sp, #0]
    bl          MDrv_AESDMA_Decrypt
    ldr         r0, =(_ld_TEE_LDR_load_start - CONFIG_MIU0_BUSADDR) @//Set the starting address for AES Decrypt
    ldr         r1, =(_ld_TEE_LDR_load_start - CONFIG_MIU0_BUSADDR) @//Set the starting address for AES Decrypt
    ldr         r2, =(_ld_TEE_LDR_size - 0x400)                     @//Set the size for AES Decrypt
    ldr         r3, = 0xA100                                        @//AESDMA_ENGINE_CBC
    ldr         r7, = 0x2                                           @//E_AESDMA_SW256KEY = 0x2
    str         r7, [sp, #0]
    ldr         r7, = _ld_TEE_LDR_load_end                          @//AES_TL
    str         r7, [sp, #4]
    ldr         r7, =gInitialVec                                    @//iv
    str         r7, [sp, #8]
#else
    ldr         r0, =(_ld_TEE_LDR_load_start - CONFIG_MIU0_BUSADDR) @//Set the starting address for AES Decrypt
    ldr         r1, =(_ld_TEE_LDR_load_start - CONFIG_MIU0_BUSADDR) @//Set the starting address for AES Decrypt
    ldr         r2, =(_ld_TEE_LDR_size - 0x400)                     @//Set the size for AES Decrypt
    ldr         r3, = 0xA100                                        @//AESDMA_ENGINE_CBC
    ldr         r7, = 0x110                                         @//E_AESDMA_UNIFORM256KEY0 = 0x110
    str         r7, [sp, #0]
    ldr         r7, = 0x0                                           @//Don't care
    str         r7, [sp, #4]
    ldr         r7, =gInitialVec                                    @//iv
    str         r7, [sp, #8]
#endif
    bl          MDrv_AESDMA_Decrypt_Ext
    ldr         r1, =(_ld_TEE_LDR_load_start)
    ldr         r2, [r1]
    ldr         r3, =0x3052444c                                     @//Check LDR0 tag

    cmp         r2, r3
    beq         BootRom_Secure_Decrypt_Teeloader_EXIT

    bl          setTeeLoaderDecryptFailFlag

#endif

BootRom_Secure_Decrypt_Teeloader_EXIT:

    pop         {r0}
    pop         {r0}
    pop         {r0}

    pop         {lr}
    bx          lr

#if defined( CONFIG_PROGRAM_EMMC_RPMB_KEY)
//-------------------------------------------------------------------------------------------------
// BootRom_Secure_RPMB_Init
// @param
// @return None
// @note
//-------------------------------------------------------------------------------------------------
    .global     BootRom_Secure_RPMB_Init
BootRom_Secure_RPMB_Init:
    push        {lr}
#ifndef CONFIG_MSTAR_FAST_STR_BUILD_DC_LOADER
    /* Use CONFIG_PROGRAM_EMMC_RPMB_KEY to distinguish OPTEE and R2TEE */

    # Anti-rollbacok
    DBGREG      0xDEE4

    @// Check if RPMB Key was programmed
    @// If not, the device is at 1st boot and the key will be programmed in TEE loader later
    bl          eMMC_RPMB_IfKeyWritten
    cmp         r0, #1
    bne         EmptyRPMB

    @// Copy rpmb_fs_partition to DRAM Buffer
    ldr         r0, =_ld_TEE_LDR_load_end
    bl          bootrom_read_rpmb_data
    cmp         r0, #0
    bne         BootRom_Secure_AuthenticationFail

    ldr         r0, =_ld_TEE_LDR_load_end
    ldr         r1, =0x100
    bl          LDR_REVERSE
#if (ERASE_RPMB_DEBUG == 1)
    PUTK        'E'
    ldr         r0, =_ld_TEE_LDR_load_end
    bl          bootrom_erase_rpmb_data
    cmp         r0, #0
    bne         ERASE_RPMBVER_DONE
    PUTK        'E'
ERASE_RPMBVER_DONE:
    ldr         r0, =_ld_TEE_LDR_load_end
    ldr         r1, =0x100
    bl          LDR_REVERSE
#endif

#if defined(CONFIG_TEE_LOADER)

emmc_ReadUBOOT_MBOT:
    bl          UartHandShake                     //unbrick check
    cmp         r0, #1
    beq         BOOTROM_SECURE_CHECK

    DPUTK        '\r'
    DPUTK        'K'
    DPUTK        'O'
    DPUTK        '\r'

    bl          UartWaitRXSTop
    DPUTK        '\r'
    DPUTK        'S'
    DPUTK        '\r'

    bl          UartLoadContent
    cmp         r0, #1
    beq         BootRom_Secure_AuthenticationFail

    ldr         r1, =_ld_TEE_LDR_load_end
    ldr         r3, [r1, #124]                       @//anti_rollback_init_flag in rpmb_fs_partition
    ldr         r2, =CONFIG_RPMB_ANTIROLLBACK_INITIALIZATION_LABEL

    cmp         r3, r2                               @//Check if anti-rollback enabled or not
    bne         AUTH_OK                              @//no anti-rollback, jump to AUTH_OK

    DPUTK        '\r'
    DPUTK        'R'                                 @// print R on unbrick in anti-rollback check.
    DPUTK        '\r'

    @// Get Rpmb uboot_version
    ldr         r0, =_ld_TEE_LDR_load_end
    ldr         r4, [r0, #96]                        @//uboot_version in rpmb_fs_partition

    bl          UartGetUbootVersion
    mov         r1, r0                               @//store uboot_version on image to r1

    cmp         r1, r4
    blt         BootRom_Secure_AuthenticationFail    @//image uboot_version < rpmb uboot_version


AUTH_OK:
    DPUTK       '\r'
    DPUTK       'A'
    DPUTK       'U'
    DPUTK       'T'
    DPUTK       'H'
    DPUTK       '_'
    DPUTK       'O'
    DPUTK       'K'
    DPUTK       '\r'

    ldr         pc, =CONFIG_UBOOT_LOADADDR

BOOTROM_SECURE_CHECK:

    ldr         r1, =_ld_TEE_LDR_load_end
    ldr         r3, [r1, #124]                       @//anti_rollback_init_flag in rpmb_fs_partition
    ldr         r2, =CONFIG_RPMB_ANTIROLLBACK_INITIALIZATION_LABEL

    cmp         r3, r2                               @//Check if anti-rollback enabled or not
    bne         EmptyRPMB

    @// Load HASH2_VER_REF
    ldr         r0, =_ld_TEE_LDR_load_end
    ldr         r2, [r0]                             @//teeloader header in rpmb_fs_partition
    ldr         r1, [r0, #108]                       @//teeloader_version in rpmb_fs_partition
    ldr         r4, [r0, #100]                       @//hash1_version in rpmb_fs_partition
    cmn         r2, #1                               @//detect empty flash
    cmneq       r1, #1                               @//if ((header == 0xFFFFFFFF) && (ver_ref == 0xFFFFFFFF))
    beq         EmptyRPMB                            @//    EmptyRPMB
    cmp         r2, #0                               @//else if((header == 0x0) && (ver_ref == 0x0))
    cmpeq       r1, #0                               @//    EmptyRPMB
    beq         EmptyRPMB

    @// Clear DRAM Buf
    ldr         r10, =_ld_TEE_LDR_load_end
    ldr         r11, =_ld_TEE_LDR_load_end + 0x100
    movw        r12, #:lower16:0xDEADBEEF
    movt        r12, #:upper16:0xDEADBEEF

    MEMSET32    RPMB_FS                              @//Clear RPMB_FS on DRAM buffer

    @// Fail if HASH1_VER_REF > HASH1_VER_EXT
    ldr         r3, =(HASH1_VERSION)                 @//hash1 version of hash1 binary
    cmp         r4, r3
    bhi         BootRom_Secure_AuthenticationFail

    @// Fail if HASH2_VER_REF > HASH2_VER_EXT
    ldr         r2, =(_ld_TEE_LDR_load_start)
    ldr         r3, [r2, #4]                         @//teeloader_version in loaded teeloader
    cmp         r1, r3
    bhi         BootRom_Secure_AuthenticationFail
#endif

EmptyRPMB:
    nop
#endif
    pop         {lr}
    bx          lr
#endif

//-------------------------------------------------------------------------------------------------
// BootRom_Secure_Teeloader_Entry
// @param
// @return None
// @note
//-------------------------------------------------------------------------------------------------
    .global     BootRom_Secure_Teeloader_Entry
BootRom_Secure_Teeloader_Entry:
    bl          LDR_GetModelId
    mov         r6, r0

    @//Jump to the entry of TEELOADER
#if defined(CONFIG_MSTAR_BUILD_TEE_LOADER_DAT)
    ldr         r0, =teeloader_entry
    bx          r0
#elif defined(CONFIG_TEE_LOADER)
    ldr         r1, =TEE_loader
    ldr         r0, [r1,#24]    //_ld_TEE_LDR_arg_start
    ldr         r1, =_ld_bootram_start
    str         r6, [r0, #56]    //ModelID
    str         r1, [r0, #0]    //ree_entry
    ldr         r1, =_ld_bootram_size
    str         r1, [r0, #4]    //ree_size
    mov         r1, #0
#if defined(CONFIG_VERIFY_REE_LOADER)
    orr         r1,r1,#1
#endif
#if defined(CONFIG_ENCRYPTED_REE_LOADER)
    orr         r1,r1,#2
#endif
#if defined(CONFIG_VERIFY_CUSTOMER_KEYBANK)
    orr         r1,r1,#8
#endif
#if defined(CONFIG_ENCRYPTED_CUSTOMER_KEYBANK)
    orr         r1,r1,#16
#endif
    orr         r1,r1,#32       //bEnableCKB
    orr         r1,r1,#64       //bEnableDoubleMboot
    str         r1, [r0, #8]    //ree_opt
#if defined(CONFIG_MSTAR_ROM_BOOT_WITH_EMMC_FLASH) && defined(CONFIG_OPTEE_TEELOADER)
    ldr         r1, =0x400
#if defined (CONFIG_ENABLE_RPMBPROGRAMMER)
    ldr         r2, =_ld_TLDestruct_load_size
    add         r1,r1,r2
#endif
#else
    ldr         r1, =0x400
#endif
    str         r1, [r0, #12]    //CKB_Offset
    ldr         r1, =CONFIG_CUSTOMER_KEYBANK_LOADADDR
    str         r1, [r0, #16]    //CKB_address
#if defined(CONFIG_SW_RPMB_KEY)
#ifndef CONFIG_MSTAR_FAST_STR_BUILD_DC_LOADER
    mov         r1, #0
    orr         r1, r1, #1       //bUseRpmbswkey
    str         r1, [r0, #36]    //mmc_opt
    bl          bootrom_copy_sw_key
#endif
#endif
#if defined(CONFIG_R2TEE_TEELOADER)
    mov         r1, #1120
#elif defined(CONFIG_OPTEE_TEELOADER)
    mov         r1, #1120
#endif
    str         r1, [r0, #20]    //CKB_size
    ldr         r1, =CONFIG_REELOADER_ARGS_LOADADDR
    str         r1, [r0, #32]    //ree_arg_addr
    ldr         r2, =gDRAMSize
    ldr         r1, [r2, #0]
    str         r1, [r0, #60]    //DRAMSize
    ldr         r3, =TEE_loader
    add         r3,r3,#0x100
    ldr         r4, =ree_entry
#if defined(CONFIG_ENABLE_RPMBPROGRAMMER)
    ldr         r4, =rpmbprog
#endif
    bx          r3
#endif


.global     BootRom_Secure_DecryptFail
BootRom_Secure_DecryptFail:
    DPUTK       '\n'
    DPUTK       '\r'
    DPUTK       'D'
    DPUTK       'E'
    DPUTK       'C'
    DPUTK       'R'
    DPUTK       'Y'
    DPUTK       'P'
    DPUTK       'T'
    DPUTK       '_'
    DPUTK       'F'
    DPUTK       'A'
    DPUTK       'I'
    DPUTK       'L'
    b           BootRom_Secure_FailHandler

BootRom_Secure_AuthenticationFail:
    DPUTK       '\n'
    DPUTK       '\r'
    DPUTK       'S'
    DPUTK       'E'
    DPUTK       'C'
    DPUTK       'U'
    DPUTK       'R'
    DPUTK       'E'
    DPUTK       '_'
    DPUTK       'A'
    DPUTK       'U'
    DPUTK       'T'
    DPUTK       'H'
    DPUTK       '_'
    DPUTK       'F'
    DPUTK       'A'
    DPUTK       'I'
    DPUTK       'L'

BootRom_Secure_FailHandler:
    ldr         r10, =(_ld_TEE_LDR_load_start)
    ldr         r11, =(_ld_TEE_LDR_load_end  )
    movw        r12, #:lower16:0xDEADBEEF
    movt        r12, #:upper16:0xDEADBEEF
    MEMSET32    TEELoader

BootRom_Secure_AuthenticationFailLoop:
    b           BootRom_Secure_AuthenticationFailLoop
