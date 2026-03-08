/* SPDX-License-Identifier: GPL-2.0-only OR BSD-3-Clause */
/******************************************************************************
 *
 * This file is provided under a dual license.  When you use or
 * distribute this software, you may choose to be licensed under
 * version 2 of the GNU General Public License ("GPLv2 License")
 * or BSD License.
 *
 * GPLv2 License
 *
 * Copyright(C) 2019 MediaTek Inc.
 *
 * This program is free software; you can redistribute it and/or modify
 * it under the terms of version 2 of the GNU General Public License as
 * published by the Free Software Foundation.
 *
 * This program is distributed in the hope that it will be useful, but
 * WITHOUT ANY WARRANTY; without even the implied warranty of
 * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.
 * See http://www.gnu.org/licenses/gpl-2.0.html for more details.
 *
 * BSD LICENSE
 *
 * Copyright(C) 2019 MediaTek Inc.
 * All rights reserved.
 *
 * Redistribution and use in source and binary forms, with or without
 * modification, are permitted provided that the following conditions
 * are met:
 *
 *  * Redistributions of source code must retain the above copyright
 *    notice, this list of conditions and the following disclaimer.
 *  * Redistributions in binary form must reproduce the above copyright
 *    notice, this list of conditions and the following disclaimer in
 *    the documentation and/or other materials provided with the
 *    distribution.
 *  * Neither the name of the copyright holder nor the names of its
 *    contributors may be used to endorse or promote products derived
 *    from this software without specific prior written permission.
 *
 * THIS SOFTWARE IS PROVIDED BY THE COPYRIGHT HOLDERS AND CONTRIBUTORS
 * "AS IS" AND ANY EXPRESS OR IMPLIED WARRANTIES, INCLUDING, BUT NOT
 * LIMITED TO, THE IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS FOR
 * A PARTICULAR PURPOSE ARE DISCLAIMED. IN NO EVENT SHALL THE COPYRIGHT
 * HOLDER OR CONTRIBUTORS BE LIABLE FOR ANY DIRECT, INDIRECT, INCIDENTAL,
 * SPECIAL, EXEMPLARY, OR CONSEQUENTIAL DAMAGES (INCLUDING, BUT NOT
 * LIMITED TO, PROCUREMENT OF SUBSTITUTE GOODS OR SERVICES; LOSS OF USE,
 * DATA, OR PROFITS; OR BUSINESS INTERRUPTION) HOWEVER CAUSED AND ON ANY
 * THEORY OF LIABILITY, WHETHER IN CONTRACT, STRICT LIABILITY, OR TORT
 * (INCLUDING NEGLIGENCE OR OTHERWISE) ARISING IN ANY WAY OUT OF THE USE
 * OF THIS SOFTWARE, EVEN IF ADVISED OF THE POSSIBILITY OF SUCH DAMAGE.
 *
 *****************************************************************************/

#if defined(CONFIG_ONEBIN_GET_MODEL_ENABLE)
extern int BootRom_Get_model_ID(void);
#endif

void LDR_REVERSE(char* buf, int size)
{
    int i;
    int j;
    char tmp;

    for (i=0, j=size-1; i<j; ++i, --j)
    {
        tmp = buf[i];
        buf[i] = buf[j];
        buf[j] = tmp;
    }
}

/// The implementation of this function must match the ReadProjectIdFromBoot() implementation in MstarApp/src/MsUtilityOneSN.c
int LDR_GetModelId(void)
{
#if defined(CONFIG_MSTAR_M7332)
    #define DDR_SIZE_DDR0_D3_256M_256M_DDR1_D3_512M_NANYA20_INSIDE (0)         //1G
    #define DDR_SIZE_DDR0_D3_256M_256M_DDR1_D3_512M_SAMSUNG_INSIDE (1)         //1G
    #define DDR_SIZE_DDR0_D3_256M_256M_DDR1_D3_512M_WINBOND_INSIDE (2)         //1G
    #define DDR_SIZE_DDR0_D3_512M_256M_DDR1_D3_512M_NANYA20_INSIDE (4)         //1.25G
    #define DDR_SIZE_DDR0_D3_512M_256M_DDR1_D3_512M_SAMSUNG_INSIDE (5)         //1.25G
    #define DDR_SIZE_DDR0_D3_512M_256M_DDR1_D3_512M_WINBOND_INSIDE (6)         //1.25G
    #define DDR_SIZE_DDR0_D3_512M_512M_DDR1_D3_512M_NANYA20_INSIDE (8)         //1.5G
    #define DDR_SIZE_DDR0_D3_512M_512M_DDR1_D3_512M_SAMSUNG_INSIDE (9)         //1.5G
    #define DDR_SIZE_DDR0_D3_512M_512M_DDR1_D3_512M_WINBOND_INSIDE (10)        //1.5G
    #define DDR_SIZE_DDR0_D3_512M_512M_DDR1_D3_512M_512M_NANYA20_INSIDE (12)   //2G
    #define DDR_SIZE_DDR0_D3_512M_512M_DDR1_D3_512M_512M_SAMSUNG_INSIDE (13)   //2G
    #define DDR_SIZE_DDR0_D3_512M_512M_DDR1_D3_512M_512M_WINBOND_INSIDE (14)   //2G
    #define DDR_SIZE_DDR0_D4_512M_512M_DDR1_D4_512M_NANYA_INSIDE (16)          //1.5G
    #define DDR_SIZE_DDR0_D4_512M_512M_DDR1_D4_512M_SAMSUNG_INSIDE (17)        //1.5G
    #define DDR_SIZE_DDR0_D4_512M_512M_DDR1_D4_1G_NANYA_INSIDE (20)            //2G
    #define DDR_SIZE_DDR0_D4_512M_512M_DDR1_D4_1G_SAMSUNG_INSIDE (21)          //2G
    #define DDR_SIZE_DDR0_D4_512M_512M_NANYA20_INSIDE (24)                     //1G
    #define DDR_SIZE_DDR0_D4_512M_512M_SAMSUNG_INSIDE (25)                     //1G
    #define DDR_SIZE_DDR0_D3_512M_256M_NANYA20_INSIDE (28)                     //756M
    #define DDR_SIZE_DDR0_D3_512M_256M_SAMSUNG_INSIDE (29)                     //756M
    #define DDR_SIZE_DDR0_D3_512M_512M_NANYA20_INSIDE (30)                     //1G
    #define DDR_SIZE_DDR0_D3_512M_512M_SAMSUNG_INSIDE (31)                     //1G
    #define DDR_SIZE_MAX_INSIDE (32)

    unsigned int bonding_option =0;
    bonding_option = (unsigned int)((*(unsigned volatile short*)(0x1f000000 + (0x101e<<9) + (0xc0<<1)))>>9) & 0x1F;    //0x101E_60[13~9]

    switch(bonding_option)
    {
        case DDR_SIZE_DDR0_D3_512M_256M_NANYA20_INSIDE:
        case DDR_SIZE_DDR0_D3_512M_256M_SAMSUNG_INSIDE:
            //756M
            return 0;
        case DDR_SIZE_DDR0_D3_256M_256M_DDR1_D3_512M_NANYA20_INSIDE:
        case DDR_SIZE_DDR0_D3_256M_256M_DDR1_D3_512M_SAMSUNG_INSIDE:
        case DDR_SIZE_DDR0_D3_256M_256M_DDR1_D3_512M_WINBOND_INSIDE:
            //1G
            return 1;
        case DDR_SIZE_DDR0_D4_512M_512M_NANYA20_INSIDE:
        case DDR_SIZE_DDR0_D4_512M_512M_SAMSUNG_INSIDE:
        case DDR_SIZE_DDR0_D3_512M_512M_NANYA20_INSIDE:
        case DDR_SIZE_DDR0_D3_512M_512M_SAMSUNG_INSIDE:
            //1G no ddr1
            return 2;
        case DDR_SIZE_DDR0_D3_512M_256M_DDR1_D3_512M_NANYA20_INSIDE:
        case DDR_SIZE_DDR0_D3_512M_256M_DDR1_D3_512M_SAMSUNG_INSIDE:
        case DDR_SIZE_DDR0_D3_512M_256M_DDR1_D3_512M_WINBOND_INSIDE:
            //1.25G
            return 3;
        case DDR_SIZE_DDR0_D3_512M_512M_DDR1_D3_512M_NANYA20_INSIDE:
        case DDR_SIZE_DDR0_D3_512M_512M_DDR1_D3_512M_SAMSUNG_INSIDE:
        case DDR_SIZE_DDR0_D3_512M_512M_DDR1_D3_512M_WINBOND_INSIDE:
        case DDR_SIZE_DDR0_D4_512M_512M_DDR1_D4_512M_NANYA_INSIDE:
        case DDR_SIZE_DDR0_D4_512M_512M_DDR1_D4_512M_SAMSUNG_INSIDE:
            //1.5G
            return 4;
        case DDR_SIZE_DDR0_D3_512M_512M_DDR1_D3_512M_512M_NANYA20_INSIDE:
        case DDR_SIZE_DDR0_D3_512M_512M_DDR1_D3_512M_512M_SAMSUNG_INSIDE:
        case DDR_SIZE_DDR0_D3_512M_512M_DDR1_D3_512M_512M_WINBOND_INSIDE:
        case DDR_SIZE_DDR0_D4_512M_512M_DDR1_D4_1G_NANYA_INSIDE:
        case DDR_SIZE_DDR0_D4_512M_512M_DDR1_D4_1G_SAMSUNG_INSIDE:
            //2G
            return 5;
            break;
        case DDR_SIZE_MAX_INSIDE:
            return 4;
        default:
            return 4;
    }
#elif defined(CONFIG_ONEBIN_GET_MODEL_ENABLE)
    return BootRom_Get_model_ID();
#else
    return 0;
#endif
}
