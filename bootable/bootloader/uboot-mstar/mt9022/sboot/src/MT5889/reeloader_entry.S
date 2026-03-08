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
#include "boot.inc"

#if defined (CONFIG_TEE_LOADER)
@//================================================================================================
@//ree_entry
@//================================================================================================
.globl      ree_entry
ree_entry:
    PUTK 'r'
    PUTK 'e'
    PUTK 'e'
    PUTK '_'
    PUTK 'e'
    PUTK 'n'
    PUTK 't'
    PUTK 'r'
    PUTK 'y'
    PUTK '\n'

    # Initial Stack Pointer
    ldr     r13, =_ld_bootstack_end

    b  BOOTRAM_Entry
#endif
