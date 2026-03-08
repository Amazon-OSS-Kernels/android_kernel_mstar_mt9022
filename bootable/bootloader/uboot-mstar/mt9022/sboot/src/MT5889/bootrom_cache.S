/* SPDX-License-Identifier: (GPL-2.0-only OR BSD-3-Clause) */
/*
 * Copyright (c) 2020 MediaTek Inc.
 */

#ifndef _BOOT_INC_
#include "boot.inc"
#endif

    .text

    .global     BootRom_InitCache
BootRom_InitCache:
    mrc         p15, 0, r0, c1, c0, 0
    orr         r0, r0, #(0x1 << 12) | (1 << 11)    @//Enable L1 I-Cache and Branch Prediction
    isb
    mcr         p15, 0, r0, c1, c0, 0
    isb
    dsb

    bx          lr

    .size       BootRom_InitCache,.-BootRom_InitCache

    .end
