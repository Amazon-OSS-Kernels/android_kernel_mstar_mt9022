/* SPDX-License-Identifier: (GPL-2.0-only OR BSD-3-Clause) */
/*
 * Copyright (c) 2020 MediaTek Inc.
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
