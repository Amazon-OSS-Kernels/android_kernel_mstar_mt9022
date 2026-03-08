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

//---------------------------------------------------------------------------

//---------------------------------------------------------------------------
#include "drvRIU.h"
#include "Board.h"
#include "boot.h"
#include "miu_inc.h"
#if defined(MIU_VERSION_SUPPORT)
#include "miu_version.h"
#endif
#if defined(CONFIG_ONEBIN_GET_MODEL_ENABLE)
#include "MIU_MT5889_SrcList.h"
#include "miu_model_mapping.h"
#endif

//-------------------------------------------------------------------------------------------------
//  Define
//-------------------------------------------------------------------------------------------------
#define STATE_NONE          0x0
#define STATE_WAIT_MASK     0x1
#define STATE_WAIT_POLL     0x2

#define MAGIC_PANIC 0x9631
#define PM_POR_STATUS 0x600
#define PM_POR_OFSET 0x6

typedef enum{
    REG_MIU_SIZE_1G = 0x0a,
    REG_MIU_SIZE_2G,
    REG_MIU_SIZE_4G,
    REG_MIU_SIZE_8G,
    REG_MIU_SIZE_MAX
} REG_MIU_SIZE;

#if defined (__GNUC__)
    #define UNUSED_PARA(x) UNUSED_ ## x __attribute__ ((__unused__))
#else
    #define UNUSED_PARA(x) x
#endif

#define RIU_PROTECT_REG_SIZE    27

const char MESSAGE_DC_ON_STR[] = "STR_ON";
extern u32 gDRAMSize;
//-------------------------------------------------------------------------------------------------
//  Prototypes
//-------------------------------------------------------------------------------------------------
void delayus(u32 us);
void putc(char a);
void put32(u32 value);
void puts(char* string);
void putns(char* string, u32 n);

//-------------------------------------------------------------------------------------------------
//  Local variables
//-------------------------------------------------------------------------------------------------


//-------------------------------------------------------------------------------------------------
//  Functions
//-------------------------------------------------------------------------------------------------
#if defined(CONFIG_EXT_MIU_SUPPORT)
u16 Miu_Get_Bonding(void)
#else
u8 Miu_Get_Bonding(void)
#endif
{
    return (REG16(0x101ec0) & 0xFF00) >> 8;
}

#if defined(CONFIG_EXT_MIU_SUPPORT)
u16 Miu_Check_ExtGpio(u16 bonding)
{
    u16 val = 0;
    u16 gpio = 0;

    // Check gpio
    val = REG8(CONFIG_EXT_MIU_GPIO_1_REG_BANK + CONFIG_EXT_MIU_GPIO_1_REG_ADDR) & CONFIG_EXT_MIU_GPIO_1_REG_IN;
    val >>= CONFIG_EXT_MIU_GPIO_1_REG_IN_SHIFT;
    gpio = val << 1;

    val = REG8(CONFIG_EXT_MIU_GPIO_2_REG_BANK + CONFIG_EXT_MIU_GPIO_2_REG_ADDR) & CONFIG_EXT_MIU_GPIO_2_REG_IN;
    val >>= CONFIG_EXT_MIU_GPIO_2_REG_IN_SHIFT;
    gpio |= val;

    if (gpio == CONFIG_NON_EXT_MIU_BONDING)
        return bonding;

    bonding = (bonding << 4) + gpio;

    return bonding;
}
#endif

#if defined(CONFIG_ONEBIN_GET_MODEL_ENABLE)
int BootRom_Get_model_ID(void)
{
    u16 bonding = 0;
    int model_ID = 0;
    u8 i = 0;

    bonding = Miu_Get_Bonding();

#if defined(CONFIG_EXT_MIU_SUPPORT)
    bonding = Miu_Check_ExtGpio(bonding);
#endif

    while (ModelTable[i].bonding != MIU_END)
    {
        if (bonding == ModelTable[i].bonding)
        {
            model_ID = ModelTable[i].model_id;
            break;
        }
        i++;
    }

    if (i >= MIU_MAX_SUPPORT_NUM)
        puts("Cannot match any model ID, use default model\r\n");

    return model_ID;
}
#endif

#if defined(CONFIG_MSTAR_FAST_STR_LITE)
void Miu_BistTest(u8 miu, u32 str)
#else
void Miu_BistTest(u8 miu, u32 UNUSED_PARA(str))
#endif
{
    u32 bank = (miu == 1) ? 0x100600 : 0x101200;
    u32 BistLen = BIST_LEN;

#if defined(CONFIG_MSTAR_FAST_STR_LITE)
    if (str)
        BistLen = BIST_STR_LEN;
#endif
    REG16(bank + 0xe2) = 0x0000;
    REG16(bank + 0xe4) = BistLen & 0xFFFF;
    REG16(bank + 0xe6) = (BistLen >> 16) & 0xFFFF;
    REG16(bank + 0xe8) = 0x5AA5;
    REG16(bank + 0xe0) = 0x0007;
    while(!(REG16(bank + 0xe0) & 0x8000));
    if((REG16(bank + 0xe0) & 0x6000) == 0)
    {
        puts("OK\r\n");
        REG8(0x152b14) &= ~0x1;
    }
    else
    {
        // bist fail
        puts("FAIL\r\n");
        while(1);
    }

}

void Miu0_BistTest(u32 str)
{
    puts("BIST0-");
    //disable MIU protect
    REG16(0x301a02) = 0x0000;
    REG16(0x1615e6) = 0x7FFE;
    //reset bist test
    REG16(0x1012e0) = 0x0000;
    Miu_BistTest(0, str);
}

void MIU_Unmask_Bist(void)
{
    REG16(0x1615e6) = 0x7ffe;
    //REG16(0x110db2) = 0x0001;
    //REG16(0x1616b2) = 0x0001;
    REG16(0x1012fe) = 0xa004;
}

void Miu_UnmaskAll(void)
{
    //Unmask clients
    REG16(0x310206) = 0x0000;
    REG16(0x310306) = 0x0000;
    REG16(0x310406) = 0x0000;
    REG16(0x310506) = 0x0000;
    REG16(0x310606) = 0x0000;
    REG16(0x310706) = 0x0000;
    REG16(0x310806) = 0x0000;
    REG16(0x310906) = 0x0000;
    //REG16(0x310a06) = 0x0000;
    REG16(0x3102f0) = 0x0000;
    REG16(0x3103f0) = 0x0000;
    REG16(0x3104f0) = 0x0000;
    REG16(0x3105f0) = 0x0000;
    REG16(0x3106f0) = 0x0000;
    REG16(0x3107f0) = 0x0000;
    REG16(0x3108f0) = 0x0000;
    REG16(0x3109f0) = 0x0000;
    //REG16(0x310af0) = 0x0000;
    REG16(0x3102f2) = 0x0000;
    REG16(0x3103f2) = 0x0000;
    REG16(0x3104f2) = 0x0000;
    REG16(0x3105f2) = 0x0000;
    REG16(0x3106f2) = 0x0000;
    REG16(0x3107f2) = 0x0000;
    REG16(0x3108f2) = 0x0000;
    REG16(0x3109f2) = 0x0000;
    //REG16(0x310af2) = 0x0000;
    REG16(0x3102f4) = 0x0000;
    REG16(0x3103f4) = 0x0000;
    REG16(0x3104f4) = 0x0000;
    REG16(0x3105f4) = 0x0000;
    REG16(0x3106f4) = 0x0000;
    REG16(0x3107f4) = 0x0000;
    REG16(0x3108f4) = 0x0000;
    REG16(0x3109f4) = 0x0000;
    //REG16(0x310af4) = 0x0000;
    REG16(0x3102f6) = 0x0000;
    REG16(0x3103f6) = 0x0000;
    REG16(0x3104f6) = 0x0000;
    REG16(0x3105f6) = 0x0000;
    REG16(0x3106f6) = 0x0000;
    REG16(0x3107f6) = 0x0000;
    REG16(0x3108f6) = 0x0000;
    REG16(0x3109f6) = 0x0000;
    REG16(0x310af6) = 0x0000;
    REG16(0x31023e) = 0x0000;
    REG16(0x31033e) = 0x0000;
    REG16(0x31043e) = 0x0000;
    REG16(0x31053e) = 0x0000;
    REG16(0x31063e) = 0x0000;
    REG16(0x31073e) = 0x0000;
    REG16(0x31083e) = 0x0000;
    REG16(0x31093e) = 0x0000;
    //REG16(0x310a3e) = 0x0000;
    REG16(0x1615e6) = 0x0000;
    //REG16(0x110d2c) = 0xc114;
    //REG16(0x1012fe) = 0xa000;
    //REG16(0x10121e) = 0x8008;
    REG16(0x10121e) = 0x0c08;

}

void Exit_DDR_RefreshMode(void)
{
    u16 reg = 0;
#ifndef CONFIG_MIU0_DRAM_NONE
    // [DDR4][DDR3][Exit Self-Refresh Start]
    REG16(0x152b14) &= ~0x02;                                       //[1]    : reg_self_refresh          = 0

#ifndef CONFIG_MIU1_DRAM_NONE
    REG16(0x152c14) &= ~0x02;                                       //[1]    : reg_self_refresh          = 0
#endif
    REG16(0x1615e6) = 0xfffe;                                       // turn on miu_cmd client
#endif /* CONFIG_MIU0_DRAM_NONE */

    delayus(1);
#ifndef CONFIG_MIU0_DRAM_NONE
    //------------------------------------------
    //Insert Refresh cmd & Trun on auto-refresh
    //------------------------------------------
    reg = REG16(0x152b1e);
    reg &= ~0xf;
    reg |= 0x1;
    REG16(0x152b1e) = reg;                                          //[ 3: 0]    : reg_single_cmd            = 1 (refresh)

    REG8_HI(0x152b1e) |= 0x40;                                      //[14]    : reg_single_cmd_en         = 1

    REG16(0x152b1e) = 0x0000;                                       //[15: 0]    : clear single cmd

    reg = REG16(0x152b14);
    reg &= ~0x0001;
    REG16(0x152b14) = reg;                                          //[    0]    : reg_auto_ref_off          = 0

    REG16(0x101200) &= ~0x10;                                       //[    4]    : reg_odt                   = 0

    delayus(50);
    //---------------------------
    //Enable ODT
    //---------------------------
    REG16(0x101200) |= 0x10;

    delayus(2000);

    REG16(0x10121e) = 0x8c08;
    REG16(0x152006) = 0x0000; //arb4, client 1 = bist
    REG16(0x1615e6) = 0x0000; //ctrl arb, client 0 = miu_cmd, client f = BIST
#endif /* CONFIG_MIU0_DRAM_NONE */

#ifndef CONFIG_MIU1_DRAM_NONE

    delayus(2000);
#endif /* CONFIG_MIU1_DRAM_NONE */

#ifndef CONFIG_MIU0_DRAM_NONE
    REG16(0x101206) = 0x1000;
#endif

#ifndef CONFIG_MIU1_DRAM_NONE
    REG16(0x100606) = 0x1000;
#endif
}

void Enter_DDR_RefreshMode(void)
{
    u16 reg = 0;
    REG16(0x1012e0) = 0x0000;
    REG16(0x1006e0) = 0x0000;

#ifndef CONFIG_MIU0_DRAM_NONE
    // cke always on = 1
    REG16(0x101206) = 0x1000;
#endif

#ifndef CONFIG_MIU1_DRAM_NONE
    // cke always on = 1
    REG16(0x100606) = 0x1000;
#endif

#ifndef CONFIG_MIU0_DRAM_NONE
    // [DDR3][enter] <MIU0>
    REG16(0x10121e) = 0x8c00;
    //arb4, client 1 = bist
    REG16(0x152006) = 0xfffd;
    //ctrl arb, client 0 = miu_cmd, client f = BIST
    REG16(0x1615e6) = 0x7ffe;
    delayus(2000);

    //---------------------------
    //Pre-charge all
    //---------------------------
    REG16(0x152b1a) |= 0x2;                                      //[1]     : reg_individual_mr_set_off = 1
    REG16(0x152b1c) = 0x0400;                                    //          reg_mrx = 0400 (precharege all)

#ifndef CONFIG_MIU1_DRAM_NONE
    REG16(0x152c1c) = 0x0400;                                    //          reg_mrx = 0400 (precharege all)
#endif
    REG16(0x152b14) |= 0x1;                                      //[0]     : reg_auto_ref_off          = 1
    REG16(0x152b1a) |= 0x1;                                      //[0]     : reg_single_cmd_old_mode   = 1

    reg = REG16(0x152b1e);
    reg &= ~0xf;
    reg |= 0x2;
    REG16(0x152b1e) = reg;                                       //[3:0]   : reg_single_cmd            = 2 (precharege)
    REG8_HI(0x152b1e) |= 0x40;                                   //[14]    : reg_single_cmd_en         = 1
    reg = REG16(0x152b1e);
    reg &= ~0xf;
    reg |= 0x1;
    REG16(0x152b1e) = reg;                                       //[3:0]   : reg_single_cmd            = 1 (refresh)
    REG8_HI(0x152b1e) |= 0x40;                                   //[14]    : reg_single_cmd_en         = 1
    REG16(0x152b1e) = 0x0;                                       //[15:0]  : clear single cmd
    REG16(0x1615e6) = 0xffff;                                    //[15:0]  : turn off cmd request
    delayus(1);
    //---------------------------
    //Enter self-refresh
    //---------------------------

    REG16(0x152b14) |= 0x2;                                       //[1]     : reg_self_refresh          = 1

#endif /* CONFIG_MIU0_DRAM_NONE */


#ifndef CONFIG_MIU1_DRAM_NONE
    REG16(0x152c14) |= 0x2;                                      //[1]     : reg_self_refresh          = 1
#endif /* CONFIG_MIU1_DRAM_NONE */
}

void Miu_str_oenz_disable(void)
{
#ifndef CONFIG_MIU0_DRAM_NONE
    REG8_HI(0x101202) &= ~0xf0;
#endif /* CONFIG_MIU0_DRAM_NONE */

#ifndef CONFIG_MIU1_DRAM_NONE
    REG8_HI(0x100602) &= ~0xf0;
#endif /* CONFIG_MIU1_DRAM_NONE */
}

void Miu_InitMobf(void)
{
    while((REG16(0x113d06) & 0x0002) == 0);

    REG16(0x113bec) &= ~0x0060;
    REG16(0x113bec) |= 0xc000;
}

#if defined(CONFIG_ENABLE_MIU_SSC)
void Miu_EnableSSC(void)
{
    if ((REG16(0x152b20) & 0x01f) != 0x04)
    {
        REG16(MIU_SSC_REG_1) = MIU_SSC_VAL_1;
        REG16(MIU_SSC_REG_2) = MIU_SSC_VAL_2;
    }
    else
    {
        REG16(MIU_SSC_REG_1) = MIU_SSC_VAL_DDR4_1;
        REG16(MIU_SSC_REG_2) = MIU_SSC_VAL_DDR4_2;
    }
}
#endif

void Miu_SetSecureRange(u8 index, unsigned long long start, unsigned long long end)
{
    u32 StartAddr = (u32)((start >> 12) & 0xFFFFFFFF);
    u32 EndAddr = (u32)((end >> 12) & 0xFFFFFFFF);
    u32 RegBase = 0x123700 + (index * 8);

    //MIU0
    REG16(RegBase) = StartAddr & 0xffff;                // start address low
    REG16(RegBase + 0x02) = (StartAddr >> 16) & 0x3f;   // start address high
    REG16(RegBase + 0x04) = EndAddr & 0xffff;           // end address low
    REG16(RegBase + 0x06) = (EndAddr >> 16) & 0x3f;    // end address high
    REG16(RegBase + 0x06) |= 0x8000;
    REG16(0x1237ec) = (0x0001 << index);                // secure range 0 det en
}

void Miu_Secure_RiuProtect(u8 enable)
{
    u8 i;
    u16 RegVal = 0;

    if (!enable)
        RegVal = 0xffff;

    for (i = 0; i < RIU_PROTECT_REG_SIZE; i++)
    {
        REG16(0x123920 + (i * 2)) = RegVal;
    }
}

void Miu_Secure_RiuProtect_Disable_By_Index(u16 index)
{
    u16 offset = 0;
    u16 shift = index;

    while (shift > 16)
    {
        shift -= 16;
        offset++;
    }

    REG16(0x123920 + (offset * 2)) |= 0x01 << shift;
}

void MIU_Secure_flow_str(void)
{
    unsigned long long EndAddr;

    //1. Set all DRAM in secure range
    //MIU0
    EndAddr = Miu_Get_Max_Size();
    Miu_SetSecureRange(0, 0, EndAddr);

    //2. Set all RIU to secure, except MIU bank
    Miu_Secure_RiuProtect(1);
    REG16(0x123902) |= (0x01 << 2);

    //reg_tzpc2nonpm_protn[8]: MIUbank (0x1006)
    Miu_Secure_RiuProtect_Disable_By_Index(8);
    //reg_tzpc2nonpm_protn[26]: MIU bank (0x1012)
    Miu_Secure_RiuProtect_Disable_By_Index(26);
    //reg_tzpc2nonpm_protn[100]: MIU0 atop bank (0x110D)
    Miu_Secure_RiuProtect_Disable_By_Index(100);
    //reg_tzpc2nonpm_protn[211]: MIU0 atop_e bank (0x1515)
    Miu_Secure_RiuProtect_Disable_By_Index(211);
    //reg_tzpc2nonpm_protn[212]: MIU0 atop_e2 bank (0x1516)
    Miu_Secure_RiuProtect_Disable_By_Index(212);
    //reg_tzpc2nonpm_protn[262]: MIU1 atop bank (0x1616);
    Miu_Secure_RiuProtect_Disable_By_Index(262);

    //3. enable block 51 patch
    REG16(0x3964) |= 0x01;
    REG16(0x123960) |= (0x01 << 2);
    REG16(0x0eaa) =0xbabe;

    //4. announce 51 to access die domain
    while(REG16(0x0eaa)!=0xdead);

#ifndef CONFIG_BOOTING_FROM_EXT_SPI_WITH_PM51
    //5. ARM kill PM51, pull PM51 reset
    REG16(0x2e52) &= ~0x1000;               //Reset PM51
#endif

    //6. ARM Release all DRAM in secure range
    REG16(0x123706) = 0x0000;               // end address high
    REG16(0x1237ec) = 0x0000;               // secure range 0 det en

    Miu_Secure_RiuProtect(0);
}

void Miu_PowerUp(void)
{
    Miu_str_oenz_disable();
    delayus(1);

    // ATOP_PD on
#ifndef CONFIG_MIU0_DRAM_NONE
    REG8(0x110d54) &= ~0x70; //ATOP_PD off
#endif
#ifndef CONFIG_MIU1_DRAM_NONE
    REG8(0x161654) &= ~0x70; //ATOP_PD off
#endif

    // rx enable
#ifndef CONFIG_MIU0_DRAM_NONE
    if ((REG16(0x152b20) & 0x01f) == 0x04)
    {
        // DDR4
        REG16(0x110d08) = 0x007f;
    }
    else
    {
        // DDR3
        REG16(0x110d08) = 0x003f;
    }
#endif
#ifndef CONFIG_MIU1_DRAM_NONE
    if ((REG16(0x152c20) & 0x01f) == 0x04)
    {
        // DDR4
        if ((REG16(0x152c20) & 0x0300) == 0x0)
            REG16(0x161608) = 0x007c;
        else
            REG16(0x161608) = 0x007f;
    }
    else
    {
        // DDR3
        REG16(0x161608) = 0x003f;
    }
#endif

    // DQSM RST
#if !defined(CONFIG_MIU0_DRAM_NONE)
    REG16(0x110d1e) = 0x0005;
    REG16(0x110d1e) = 0x000f;
    REG16(0x110d1e) = 0x0005;
#endif

#if !defined(CONFIG_MIU1_DRAM_NONE)
    REG16(0x16161e) = 0x0005;
    REG16(0x16161e) = 0x000f;
    REG16(0x16161e) = 0x0005;
#endif
}

void Miu_push_dram(void)
{
    // miu0
    REG16(0x110d1e) |= 0x05;    //set bit1 & bit3 = 1
    REG16(0x110d1e) |= 0x0a;    //set bit0 & bit2 = 1
    REG16(0x110d1e) &= ~0x0a;   // clear bit1 & bit3
    REG16(0x110d1e) |= 0x0a;    //set bit0 & bit2 = 1
    REG16(0x110d1e) &= ~0x0a;   // clear bit1 & bit3

    // miu1
    REG16(0x16161e) |= 0x05;    //set bit1 & bit3 = 1
    REG16(0x16161e) |= 0x0A;    //set bit0 & bit2 = 1
    REG16(0x16161e) &= ~0x0A;   // clear bit1 & bit3
    REG16(0x16161e) |= 0x0A;    //set bit0 & bit2 = 1
    REG16(0x16161e) &= ~0x0A;   // clear bit1 & bit3
}

void Miu_dram_STR(void)
{
    Enter_DDR_RefreshMode();
    delayus(1000);

    Miu_PowerUp();

    // exit refresh
    Exit_DDR_RefreshMode();

    delayus(300);

    // push dram
    Miu_push_dram();
}

void Miu_SetDramInfo(void)
{
    u32 u32Size;
    u16 RegVal = 0;

    gDRAMSize = (REG16(0x301ac8) << 16) + REG16(0x301ac6) + 1;

    gDRAMSize <<= 2;

    u32Size = REG16(0x301ac8) + 1;

    if (u32Size <= 0x4)
        RegVal = REG_MIU_SIZE_1G;
    else if (u32Size <= 0x8)
        RegVal = REG_MIU_SIZE_2G;
    else if (u32Size <= 0x10)
        RegVal = REG_MIU_SIZE_4G;
    else if (u32Size <= 0x20)
        RegVal = REG_MIU_SIZE_8G;

    // Set DRAM size for OPTEE tsp used
#if !defined(CONFIG_MIU0_DRAM_NONE)
    REG16(0x1012d2) = (RegVal << 12);
#endif
}

void MiuBandwidthTableSetting(void)
{
    REG16(0x31021c) = 0x0000;
    REG16(0x31031c) = 0x0000;
    REG16(0x31041c) = 0x0000;
    REG16(0x31051c) = 0x0000;
    REG16(0x31061c) = 0x0000;
    REG16(0x31071c) = 0x0000;
    REG16(0x31081c) = 0x0000;
    REG16(0x31091c) = 0x0000;
    REG16(0x310212) = 0x0000;
    REG16(0x310312) = 0x0000;
    REG16(0x310412) = 0x0000;
    REG16(0x310512) = 0x0000;
    REG16(0x310612) = 0x0000;
    REG16(0x310712) = 0xffff;
    REG16(0x310812) = 0xffff;
    REG16(0x310912) = 0xffff;
    REG16(0x310204) = 0x0080;
    REG16(0x310304) = 0x0080;
    REG16(0x310404) = 0x0080;
    REG16(0x310504) = 0x0080;
    REG16(0x310604) = 0x0080;
    REG16(0x310704) = 0x0080;
    REG16(0x310804) = 0x0080;
    REG16(0x310904) = 0x0080;
    REG16(0x310230) = 0x0019;
    REG16(0x310330) = 0x0019;
    REG16(0x310430) = 0x0019;
    REG16(0x310530) = 0x0019;
    REG16(0x310630) = 0x0019;
    REG16(0x310730) = 0x0019;
    REG16(0x310830) = 0x0019;
    REG16(0x310930) = 0x0019;
    REG16(0x310538) = 0x0000;
    REG16(0x3105de) = 0xffff;
    REG16(0x310638) = 0x0000;
    REG16(0x3106de) = 0xffff;
    REG16(0x310738) = 0x0000;
    REG16(0x3107de) = 0xffff;
    REG16(0x310838) = 0x0000;
    REG16(0x3108de) = 0xffff;
    REG16(0x310938) = 0x0000;
    REG16(0x3109de) = 0xffff;
    REG16(0x161500) = 0x0000;
    REG16(0x161520) = 0x1010;
    REG16(0x161522) = 0x0808;
    REG16(0x161524) = 0x3030;
    REG16(0x161526) = 0x1010;
    REG16(0x161528) = 0x0808;
    REG16(0x16152a) = 0x0808;
    REG16(0x16152c) = 0x0808;
    REG16(0x16152e) = 0x0404;
    REG16(0x161502) = 0x0320;
    REG16(0x161504) = 0x0000;
    REG16(0x161506) = 0x0000;
    REG16(0x16150c) = 0x1f0f;
    REG16(0x16150e) = 0x3f0f;
    REG16(0x16150a) = 0xfe00;
    REG16(0x161510) = 0xaaab;
    REG16(0x161512) = 0xaffa;
    REG16(0x161530) = 0xaaa3;
    REG16(0x161532) = 0x8aaa;
    REG16(0x161534) = 0x0000;
    REG16(0x1615e2) = 0xffff;
    REG16(0x1615e8) = 0xfffe;
    REG16(0x1615e4) = 0x000e;
    REG16(0x1615d0) = 0x01f0;
}

void BootRom_InitMiu(u32 str)
{
#if defined(CONFIG_EXT_MIU_SUPPORT)
    u16 bonding = 0;
    u16 bonding_gpio = 0;
#endif

    // reboot reason is panic
    if(REG16(PM_POR_STATUS + PM_POR_OFSET) == MAGIC_PANIC)
    {
        str = 1;
        // modify boot flag to AC
        REG16(0xe70) |= 0xFF00;

        // clear panic flag
        REG16(PM_POR_STATUS + PM_POR_OFSET) = 0x0;
    }

    if(str)
    {
        puts("STR_ON\r\n");
    }
    else
    {
#ifndef CONFIG_MSTAR_FAST_STR_BUILD_DC_LOADER
#if !defined(CONFIG_MSTAR_HAPS)
        Miu_Check_DramSupport();
#if !defined(CONFIG_EXT_MIU_SUPPORT)
        puts(MiuBoardType);
#else
        bonding = Miu_Get_Bonding();
        bonding_gpio = Miu_Check_ExtGpio(bonding);
        if (bonding_gpio == bonding)
        {
            putns(MiuBoardType, 3);
            putc('4');
            puts(MiuBoardType + 4);
        }
        else
            puts(MiuBoardType);
#endif
        puts(MiuDate);
        puts("\r\n");
#endif
#endif
    }

    if(str)
    {
        MIU_Secure_flow_str();
    }

    //Disable the function that PM51 is blocked from accessing DIE domain riu & miu
    REG16(0x3964) |= 0x1;

    //PM 51 can access nonPM RIU
    REG16(0x123960) |= (0x1 << 2);
    REG8(0x1615a0) = 0x0;

    Miu_Load_Script(str);
    MiuBandwidthTableSetting();

    if ((REG16(DVFS_INFO_BANK | DVFS_INFO_CHIP_TYPE_REG) & 0xc) != 0)
    {
#if !defined(CONFIG_MIU0_DRAM_NONE)
        if ((REG16(0x152b20) & 0x01f) == 0x04)
        {
            REG16(0x110d74) = 0x0303;
            REG16(0x110d76) = 0x0303;
        }
#endif
#if !defined(CONFIG_MIU1_DRAM_NONE)
        if ((REG16(0x152c20) & 0x01f) == 0x04)
        {
            REG16(0x161674) = 0x0303;
            REG16(0x161676) = 0x0303;
        }
#endif
    }

#if !defined(CONFIG_MIU0_DRAM_NONE)
    // Check MIU0 init done
    while(!(REG16(0x101200) & 0x8000));
#endif
    if(str)
    {
        Miu_dram_STR();
    }

#ifndef CONFIG_MSTAR_FAST_STR_BUILD_DC_LOADER
#if defined(CONFIG_ENABLE_MIU0_AUTO_DQS)
#if !defined(CONFIG_MIU0_DRAM_NONE)
    if(!str)
    {
        BootRom_MiuDdrDqs(0);
    }
#endif //CONFIG_MIU0_DRAM_NONE
#endif
#endif

#if !defined(CONFIG_MIU0_DRAM_NONE)
#if defined(CONFIG_ENABLE_MIU_SSC)
    Miu_EnableSSC();
#endif
#endif /* CONFIG_MIU0_DRAM_NONE */

    MIU_Unmask_Bist();

#if !defined(CONFIG_MIU0_DRAM_NONE)
    //BIST test
    Miu0_BistTest(str);
#endif

    //Disable BIST
    REG16(0x1012fe) |= (0x1 << 11);

    Miu_UnmaskAll();

    Miu_SetDramInfo();

#if defined(CONFIG_MSTAR_MOBF_ENABLE)
    Miu_InitMobf();
#endif
}

