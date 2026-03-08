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
#include <stdlib.h>
#include "drvRIU_c.h"
#include "mstar_addr.h"
#include "miu_inc.h"
//-------------------------------------------------------------------------------------------------
//  Define
//-------------------------------------------------------------------------------------------------

#define STATE_NONE         0x0
#define STATE_WAIT_MASK    0x1
#define STATE_WAIT_POLL    0x2

#if 0
#define DBG_MIU(x)        x
#else
#define DBG_MIU(x)
#endif

//-------------------------------------------------------------------------------------------------
//  Prototypes
//-------------------------------------------------------------------------------------------------
void delayus(u32 us);
void putc(char a);
void put32(u32 value);
void puts(char* string);

//-------------------------------------------------------------------------------------------------
//  Local variables
//-------------------------------------------------------------------------------------------------
void timer_start()
{
    REG16(0x3040) = 0x0000;
    REG16(0x3044) = 0xFFFF;
    REG16(0x3046) = 0xFFFF;
    REG16(0x3040) = 0x0001;
}

u32 timer_end()
{
    u32 time = (REG16(0x3048) | (REG16(0x304a) << 16)) / 12;
    puts("time = ");
    put32(time);
    puts("\r\n");

    return time;
}

void delayus(u32 us)
{
    REG16(0x3024) = ( us * 12 ) & 0xFFFF;
    REG16(0x3026) = (( us * 12 ) >> 16 ) & 0xFFFF;
    REG16(0x3020) = 2;
    while(REG16(0x3022) != 1);
}

void putc(char a)
{
    REG16(0x100980) = a;
    while ((REG16(0x100994) & 0x60) != 0x60);
}

void put32(u32 value)
{
    int bit = 28;
    u32 val = value;
    putc('0');
    putc('x');
    do
    {
        val = (value >> bit) & 0xF;
        if(val >= 0 && val <= 0x9)
            putc(val+=0x30);
        else if(val >= 0xa && val <= 0xf)
            putc(val+=0x37);

        bit-=4;
    }while(bit >= 0);
    putc('\r');
    putc('\n');
}

void puts(char* string)
{
    if(string!=0x0)

    while(*string!=0x0)
    {
        putc(*string++);
    };
}

void putns(char* string, u32 n)
{
    if(string!=0x0)

    while((*string!=0x0) && n--)
    {
        putc(*string++);
    };
}
//-------------------------------------------------------------------------------------------------
//  Functions
//-------------------------------------------------------------------------------------------------
#if 0
void MDrv_WriteRegTbl32(const MS_REG_INIT *pRegTbl32)
{
    reg_tbl_old_1* ptbl = (reg_tbl_old_1*)pRegTbl32;
    u32 reg = 0;
    //puts("MDrv_WriteRegTbl32\n");
    //__asm__ __volatile__("mov %0, r13" : "=r"(reg) :  : );
    //puts("sp = ");
    //put32(reg);
    while(1)
    {
//        puts("addr : ");
//        put32(ptbl->addr);
        reg = ((ptbl->addr & 0x0000FF) << 16 | \
               (ptbl->addr & 0x00FF00) << 0  | \
               (ptbl->addr & 0xFF0000) >> 16 );

//        puts("addr : ");
//        put32(reg);
//        puts(", ");
//        put32(ptbl->data);
//        puts("\r\n");
        if(reg == 0xFFFFFF)
            break;

        reg &= ~0xC00000;
        REG16(reg) = ptbl->data;
        ptbl++;
    }
}

void MDrv_WriteRegMaskTbl(const MS_REG_INIT *pRegMaskTbl)
{
    reg_tbl_old_2* ptbl = (reg_tbl_old_2*)pRegMaskTbl;

    puts("pRegMaskTbl\n");
    puts("addr : ");
    put32(ptbl->addr);
    puts("data : ");
    put32(ptbl->data);
}

#endif

void MDrv_WriteRegTbl32_C(reg_tbl* tbl, int str, reg_tbl* tbl_diff)
{
    u32 state = STATE_NONE;
    u32 reg = 0;
    u32 data = 0;
    u32 mask = 0;
    u8 diff_table_end = 0;

    if (tbl_diff == NULL)
        diff_table_end = 1;

    while(1)
    {

        if(tbl->cmd == CMD_END)
        {
            DBG_MIU(puts("CMD_END\r\n"));
            break;
        }

        if(str)
        {
            // str stage, skip AC cmd (previous cmd before dc must be ac)
            reg_tbl* next_entry = tbl+1;
            if(next_entry->cmd != CMD_END && next_entry->str == E_DC)
            {
                tbl++;
                continue;
            }
        }
        else
        {
            // ac stage, skip DC cmd
            if(tbl->str == E_DC)
            {
                DBG_MIU(puts("skip dc cmd\n"));
                tbl++;
                continue;
            }
        }

        if(((state == STATE_WAIT_MASK) && (tbl->cmd != CMD_WREG_16_MASK_2)) || \
           ((state == STATE_WAIT_POLL) && (tbl->cmd != CMD_POLL_2)))
        {
/*
            puts("state error!!!\n");
            puts("reg ");
            put32(reg);
            puts("\r\n");
*/
            state = STATE_NONE;
        }

        switch(tbl->cmd)
        {
            case CMD_WREG_16:
                DBG_MIU(puts("CMD_WREG_16, addr "));
                DBG_MIU(put32(tbl->wreg.reg));
                DBG_MIU(puts(" data "));
                DBG_MIU(put32(tbl->wreg.dat));
                DBG_MIU(puts("\r\n"));

                if((tbl->type == REG_DQS) && str && (REG16(0x101260) != 0xbabe))
                {
                    break;
                }
                reg = MiuRegBankMapping[tbl->wreg.bank] + tbl->wreg.reg;
                if ((diff_table_end == 0) && (tbl->wreg.reg == tbl_diff->wreg.reg) && (tbl->wreg.bank == tbl_diff->wreg.bank))
                {
                    REG16(reg) = tbl_diff->wreg.dat;
                    DBG_MIU(puts("write diff setting\r\n"));
                    DBG_MIU(put32(reg));
                    DBG_MIU(put32(tbl_diff->wreg.dat));
                    tbl_diff++;
                    if (str)
                    {
                        while (tbl_diff->type != REG_MIU)
                        {
                            DBG_MIU(puts("Ignore DQS setting\r\n"));
                            DBG_MIU(put32(tbl_diff->wreg.bank));
                            DBG_MIU(put32(tbl_diff->wreg.reg));
                            DBG_MIU(put32(tbl_diff->wreg.dat));
                            tbl_diff++;
                        }
                    }
                    if (tbl_diff->cmd == CMD_END)
                        diff_table_end = 1;
                }
                else
                    REG16(reg) = tbl->wreg.dat;
                break;
            case CMD_WREG_16_MASK_1:
                DBG_MIU(puts("CMD_WREG_16_MASK_1\r\n"));
                if((tbl->type == REG_DQS) && str && (REG16(0x101260) != 0xbabe))
                    break;

                reg = MiuRegBankMapping[tbl->wreg.bank] + tbl->wreg.reg;
                data = tbl->wreg.dat;
                state = STATE_WAIT_MASK;
                break;
            case CMD_WREG_16_MASK_2:
                DBG_MIU(puts("CMD_WREG_16_MASK_2\r\n"));
                if((tbl->type == REG_DQS) && str && (REG16(0x101260) != 0xbabe))
                    break;

                if(state == STATE_WAIT_MASK)
                {
                    reg = MiuRegBankMapping[tbl->wreg.bank] + tbl->wreg.reg;
                    REG16(reg) = (REG16(reg) & ~ tbl->mask.mask ) | (data & tbl->mask.mask);
                    state = STATE_NONE;
                }
                else
                {
//                    puts("CMD_WREG_MASK_2 error\n");
                }
                break;
            case CMD_POLL_1:
                DBG_MIU(puts("CMD_POLL_1\r\n"));
                reg = tbl->wreg.reg;
                state = STATE_WAIT_POLL;
                break;
            case CMD_POLL_2:
                DBG_MIU(puts("CMD_POLL_2\r\n"));
                if(state == STATE_WAIT_POLL)
                {
                    REG16(reg) = (REG16(reg) & ~ tbl->mask.mask ) | (data & tbl->mask.mask);
                    while((REG16(reg) & tbl->poll.mask) != tbl->poll.status);
                    state = STATE_NONE;
                }
                else
                {
//                    puts("CMD_POLL_2 error\n");
                }
                break;
            case CMD_DELAYUS:
                DBG_MIU(puts("CMD_DELAYUS "));
                DBG_MIU(put32(tbl->delay.us));
                DBG_MIU(puts("us\r\n"));

                delayus(tbl->delay.us);
                break;

            default:
//                puts("unknown cmd");
                put32(tbl->cmd);
                break;
        }
        tbl++;
    };
}
