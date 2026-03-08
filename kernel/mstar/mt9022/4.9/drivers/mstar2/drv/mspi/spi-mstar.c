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

/* dts example for maxim 107B */
/*
	    spi@0x153A {
			compatible = "mstar,mstar-mspi";
			reg = <0 0 0x2A7400 0x1000>;
            interrupts = <43>;
            mspi_channel = <0>;
			#address-cells = <1>;
			#size-cells = <0>;
			status = "okay";
				spidev@1{
					compatible = "spidev";
					reg = <0x0>;
					spi-max-frequency = <2000000>;
				};
	    };

 */

#include <linux/clk.h>
#include <linux/completion.h>
#include <linux/delay.h>
#include <linux/err.h>
#include <linux/interrupt.h>
#include <linux/io.h>
#include <linux/kernel.h>
#include <linux/module.h>
#include <linux/of.h>
#include <linux/of_irq.h>
#include <linux/of_device.h>
#include <linux/spi/spi.h>
#include <linux/version.h>

#ifdef CONFIG_IDME
// temporary solution for distinguish between MT8570 and SueCreek
#define USR_FLAGS_LOAD_MT8570          (0x00000080ull)
extern u64 idme_get_usr_flags_value(void);
#endif

#define MSPI_PRINT(fmt, args...)        //printk("[MSPI][%05d] " fmt, __LINE__, ## args)
/*
 * CONFIG_DEBUG_MSPI:
 *      1:map MAXIM pins of mspi to  reg_ld_spi3_config
 *      0:require pins mapping at sboot/mboot stage.
 */
#define CONFIG_DEBUG_MSPI 0

/* SPI register offsets */
#define MSPI_WD0_1                      0x40
#define MSPI_WD2_3                      0x41
#define MSPI_WD4_5                      0x42
#define MSPI_WD6_7                      0x43
#define MSPI_WD8_9                      0x00
#define MSPI_WD10_11                      0x01
#define MSPI_WD12_13                      0x02
#define MSPI_WD14_15                      0x03
#define MSPI_WD16_17                      0x04
#define MSPI_WD18_19                      0x05
#define MSPI_WD20_21                      0x06
#define MSPI_WD22_23                      0x07
#define MSPI_WD24_25                      0x08
#define MSPI_WD26_27                      0x09
#define MSPI_WD28_29                      0x0A
#define MSPI_WD30_31                      0x0B

#if 0  // full-deplex fifo
#define MSPI_RD0_1                      0x78
#define MSPI_RD2_3                      0x79
#define MSPI_RD4_5                      0x7A
#define MSPI_RD6_7                      0x7B
#define MSPI_RD8_9                      0x7C
#define MSPI_RD10_11                      0x7D
#define MSPI_RD12_13                      0x7E
#define MSPI_RD14_15                      0x7F
#else
#define MSPI_RD0_1                     0x44
#define MSPI_RD2_3                     0x45
#define MSPI_RD4_5                     0x46
#define MSPI_RD6_7                     0x47
#define MSPI_RD8_9                     0x10
#define MSPI_RD10_11                      0x11
#define MSPI_RD12_13                      0x12
#define MSPI_RD14_15                      0x13
#endif
#define MSPI_RD16_17                      0x14
#define MSPI_RD18_19                      0x15
#define MSPI_RD20_21                      0x16
#define MSPI_RD22_23                      0x17
#define MSPI_RD24_25                      0x18
#define MSPI_RD26_27                      0x19
#define MSPI_RD28_29                      0x1A
#define MSPI_RD30_31                      0x1B
#define MSPI_WBF_RBF_SIZE               0x48
#define MSPI_WBF_RBF_SIZE_MAX           0x20
/*
#define WB16_INDEX                     0x4
#define WB8_INDEX                      0x3
#define MSPI_WRITE_BUF_OFFSET          0x40
#define MSPI_WRITE_EXT_BUF_OFFSET      0x00
#define MAX_WRITE_BUF_SIZE             0x20
#define MSPI_READ_EXT_BUF_OFFSET       0x10
#define MSPI_READ_BUF_OFFSET           0x44
*/

#define MSPI_CTRL_CLOCK_RATE            0x49
#define MSPI_ENABLE_BIT                 BIT(0)
#define MSPI_RESET_BIT                  BIT(1)
#define MSPI_ENABLE_INT_BIT             BIT(2)
#define MSPI_3WARE_MODE_BIT             BIT(4)
#define MSPI_CPHA_BIT                   BIT(6)
#define MSPI_CPOL_BIT                   BIT(7)
#define MSPI_CLK_CLOCK_BIT_OFFSET   8

#define MSPI_TR_START_END_TIME          0x4a
#define MSPI_TBYTE_INTERVAL_AROUND_TIME 0x4b
#define MSPI_WD0_3_BIT_SEL              0x4c
#define MSPI_WD4_7_BIT_SEL              0x4d
#define MSPI_RD0_3_BIT_SEL              0x4e
#define MSPI_RD4_7_BIT_SEL              0x4f
#define MSPI_LSB_FIRST                  0x50
#define MSPI_LSB_FIRST_BIT              BIT(0)
#define MSPI_TRIGGER                    0x5a
#define MSPI_TRIGGER_BIT                BIT(0)
#define MSPI_DONE_FLAG                  0x5b
#define MSPI_CLEAR_DONE_FLAG            0x5c
#define MSPI_CLEAR_DONE_FLAG_BIT        BIT(0)
#define MSPI_CHIP_SELECT                0x5f
#define MSPI_CHIP_SELECT_BIT            BIT(0)

#define MSPI_CTR2                0x38
#define MSPI_DUAL_MODE_BIT            BIT(0)

//CLKGEN1 for mspi2
    // clk_spi_m_p2
#define  MSPI2_CLK_DIV                  0x1D
#define  MSPI2_CLK_DIV_MASK             0x0F
#define  MSPI2_CLK_CFG                  0x1D
#define  MSPI2_CLK_CFG_OFFSET           10
#define  MSPI2_CLK_MASK                 0x1F00
#define  MSPI2_CLK_DEFAULT              0x20
#define  MSPI2_MAXCLKLEVEL			    0x07
#define  MSPI2_CLK_ENABLE                  13

//CLKGEN0 for mspi_cilink
    // ckg_mspi_cilink
#define  MSPI_TSLINK_CLK_DIV                  0x12
#define  MSPI_TSLINK_CLK_DIV_MASK             0x0F
#define  MSPI_TSLINK_CLK_CFG                  0x12
#define  MSPI_TSLINK_CLK_CFG_OFFSET           2
#define  MSPI_TSLINK_CLK_MASK                 0x1F00
#define  MSPI_TSLINK_CLK_DEFAULT              0x20
#define  MSPI_TSLINK_MAXCLKLEVEL			    0x07
#define  MSPI_TSLINK_CLK_ENABLE                  5

#define MSTAR_SPI_TIMEOUT_MS	1000
#define MSTAR_SPI_MODE_BITS	(SPI_CPOL | SPI_CPHA | SPI_CS_HIGH | SPI_NO_CS | SPI_LSB_FIRST | SPI_RX_DUAL |SPI_TX_DUAL)

#define DRV_NAME	"mspi-mstar"

struct mstar_spi {
	u64 regs;
    u64 clkgen;
    u32 mspi_channel;
	struct clk *clk;
	int irq;
	struct completion done;
	const u8 *tx_buf;
	u8 *rx_buf;
	int len;
    int current_trans_len;
        int num_chipselect;
        int bus_num;
};

struct mstar_spi_data {
	u32 regs;
    u64 clkgen;
	u32 irq;
    u32 mspi_channel;
        int num_chipselect;
        int bus_num;
};
#if defined(CONFIG_ARM64)
extern ptrdiff_t mstar_pm_base;
#define REG_ADDR(addr)  (*((volatile u16 *)((mstar_pm_base + (addr )))))
#define BASEREG_ADDR(addr)  ((mstar_pm_base + (addr )))
#else
#define REG_RIU_BASE 0xFD000000
#define REG_ADDR(addr)  (*((volatile u16 *)((REG_RIU_BASE + (addr )))))
#define BASEREG_ADDR(addr)  (REG_RIU_BASE + (addr ))
#endif
// read 2 byte
#define MSPI_READ(_reg_)          (REG_ADDR(bs->regs + ((_reg_)<<2)))

// write 2 byte
#define MSPI_WRITE(_reg_, _val_)    \
        do{ REG_ADDR(bs->regs + ((_reg_)<<2)) =(_val_) ; }while(0)

#define CLK_READ(_reg_)                       (REG_ADDR(bs->clkgen + ((_reg_)<<2)))
#define CLK_WRITE(_reg_, _val_)    \
        do{ REG_ADDR(bs->clkgen + ((_reg_)<<2)) =(_val_) ; }while(0)

static inline u16 mstar_rd(struct mstar_spi *bs, u32 reg)
{
	return MSPI_READ(reg);
}
static inline u8 mstar_rdh(struct mstar_spi *bs, u32 reg)
{
	return mstar_rd(bs,reg)>>8;
}
static inline u8 mstar_rdl(struct mstar_spi *bs, u16 reg)
{
	return mstar_rd(bs,reg)&0xff;
}
static inline void mstar_wr(struct mstar_spi *bs, u16 reg, u32 val)
{
	MSPI_WRITE(reg,val);
}
static inline void mstar_wrh(struct mstar_spi *bs, u16 reg, u8 val)
{
    u16 val16 = mstar_rd(bs,reg)&0xff;
    val16 |= ((u16)val)<<8;
	mstar_wr(bs,reg,val16);
}
static inline void mstar_wrl(struct mstar_spi *bs, u16 reg, u8 val)
{
    u16 val16 = mstar_rd(bs,reg)&0xff00;
    val16 |= val;
	mstar_wr(bs,reg,val16);
}

static const u16 mspi_txfifoaddr[] = {
    MSPI_WD0_1,
    MSPI_WD2_3,
    MSPI_WD4_5,
    MSPI_WD6_7,
    MSPI_WD8_9,
    MSPI_WD10_11,
    MSPI_WD12_13,
    MSPI_WD14_15,
    MSPI_WD16_17,
    MSPI_WD18_19,
    MSPI_WD20_21,
    MSPI_WD22_23,
    MSPI_WD24_25,
    MSPI_WD26_27,
    MSPI_WD28_29,
    MSPI_WD30_31,
};
static const u16 mspi_rxfifoaddr[] = {
    MSPI_RD0_1,
    MSPI_RD2_3,
    MSPI_RD4_5,
    MSPI_RD6_7,
    MSPI_RD8_9,
    MSPI_RD10_11,
    MSPI_RD12_13,
    MSPI_RD14_15,
    MSPI_RD16_17,
    MSPI_RD18_19,
    MSPI_RD20_21,
    MSPI_RD22_23,
    MSPI_RD24_25,
    MSPI_RD26_27,
    MSPI_RD28_29,
    MSPI_RD30_31,
};

/* HIFI4DSP SPI xfer speed */
#define SPI_LOAD_IMAGE_SPEED		(52*1000*1000)
#define SPI_SPEED_LOW				(13*1000*1000)
#define SPI_SPEED_HIGH				(52*1000*1000)
static void mstar_hw_set_clock(struct mstar_spi *bs,struct spi_device *spi,struct spi_transfer *tfr)
{
   /*
    * FIXME:
    *   Setup mspi clock from clock tree.
    */
    u16 u16ClkDiv = 0;
    u16 u16ClkLevel = 0;
    u16 u16TempDiv = 0;
    u32 u32Clock = 0;
    u32 u32TempClock = 0;
    u32 u32ClockMatch = 0;
    u8  u8ClkIdx = 0;
    u8  u8DivIdx = 0;
    u32 u32MaxClock = tfr->speed_hz;

//Fix SPI SPEED LOW as 12M
if (u32MaxClock==SPI_SPEED_LOW) {
    u16TempDiv = 1 <<MSPI_CLK_CLOCK_BIT_OFFSET;
    MSPI_WRITE(MSPI_CTRL_CLOCK_RATE, u16TempDiv);
    #if 1 //for MSPI2
    u16ClkLevel =1 << MSPI2_CLK_CFG_OFFSET;
    u16ClkLevel |= 1<<MSPI2_CLK_ENABLE;
    CLK_WRITE(MSPI2_CLK_CFG, u16ClkLevel);
    #else //for MSPI-TSLINK
    u16ClkLevel =4 << 2;
    u16ClkLevel |= 1<<MSPI_TSLINK_CLK_ENABLE;
    CLK_WRITE(MSPI_TSLINK_CLK_CFG, u16ClkLevel);
    #endif
}
else //Fix SPI SPEED HIGH as 18M
{
    u16TempDiv = 0 <<MSPI_CLK_CLOCK_BIT_OFFSET;
    MSPI_WRITE(MSPI_CTRL_CLOCK_RATE, u16TempDiv);
    #if 1 //for MSPI2
    u16ClkLevel =1 << MSPI2_CLK_CFG_OFFSET;
    u16ClkLevel |= 1<<MSPI2_CLK_ENABLE;
    CLK_WRITE(MSPI2_CLK_CFG, u16ClkLevel);
    #else //for MSPI-TSLINK
    //u16ClkLevel =3 << MSPI_TSLINK_CLK_CFG_OFFSET;
    //u16ClkLevel |= 1<<MSPI_TSLINK_CLK_ENABLE;
    //CLK_WRITE(MSPI_TSLINK_CLK_CFG, u16ClkLevel);
    #endif
}

}
#if CONFIG_DEBUG_MSPI
static void mstar_hw_set_pin_mode(struct mstar_spi *bs,struct spi_device *spi)
{
   /*
    * FIXME:
    *   Setup mspi pin mode from pinctrl.
    */
    u64 PINCTL_REG = 0x101E<<9;
    u64 PM_SLEEP_REG = 0x0E<<9;
    REG_ADDR(PM_SLEEP_REG + (0x72<<2)) = BIT(15);
    REG_ADDR(PINCTL_REG + (0x4e<<2)) = BIT(5);

}
#endif
static void mstar_hw_enable_interrupt(struct mstar_spi *bs,bool enable)
{
    u8 val = mstar_rdl(bs,MSPI_CTRL_CLOCK_RATE);
    if (enable){
        val |= MSPI_ENABLE_INT_BIT;
    }
    else{
        val &= ~MSPI_ENABLE_INT_BIT;
    }
    mstar_wrl(bs,MSPI_CTRL_CLOCK_RATE,val);
}
static void mstar_hw_set_bits(struct mstar_spi *bs,struct spi_device *spi)
{
    int bits = spi->bits_per_word - 1;
    bits = bits|(bits<<3)|(bits<<6)|(bits<<9);
    mstar_wr(bs,MSPI_WD0_3_BIT_SEL,bits);
    mstar_wr(bs,MSPI_WD4_7_BIT_SEL,bits);
    mstar_wr(bs,MSPI_RD0_3_BIT_SEL,bits);
    mstar_wr(bs,MSPI_RD4_7_BIT_SEL,bits);
}
static void mstar_hw_set_mode(struct mstar_spi *bs,struct spi_device *spi)
{
    u8 val = mstar_rdl(bs,MSPI_CTRL_CLOCK_RATE);
    if(spi->mode&SPI_CPOL){
        val|= MSPI_CPOL_BIT;
    }else{
        val&= ~MSPI_CPOL_BIT;
    }
    if(spi->mode&SPI_CPHA){
        val|= MSPI_CPHA_BIT;
    }else{
        val&= ~MSPI_CPHA_BIT;
    }
    mstar_wrl(bs,MSPI_CTRL_CLOCK_RATE,val);
    val = mstar_rdl(bs,MSPI_LSB_FIRST);
    if (spi->mode&SPI_LSB_FIRST){
        val |= MSPI_LSB_FIRST_BIT;
    }else{
        val &= ~MSPI_LSB_FIRST_BIT;
    }
    mstar_wrl(bs,MSPI_LSB_FIRST,val);

}
static inline void mstar_hw_chip_select(struct mstar_spi *bs,struct spi_device *spi,bool enable)
{
    u8 val;
    if (spi->mode&SPI_NO_CS){
        return ;
    }

    val = mstar_rdl(bs, MSPI_CHIP_SELECT);

    if (enable != ((spi->mode&SPI_CS_HIGH))){
        val &= ~MSPI_CHIP_SELECT_BIT;
    }else{
        val |= MSPI_CHIP_SELECT_BIT;
    }

    mstar_wrl(bs,MSPI_CHIP_SELECT,val);
}
static inline void mstar_hw_clear_done(struct mstar_spi *bs)
{
    mstar_wrl(bs,MSPI_CLEAR_DONE_FLAG,MSPI_CLEAR_DONE_FLAG_BIT);
}
static inline void mstar_hw_enable(struct mstar_spi *bs,bool enable)
{
    u8 val;
    val = mstar_rdl(bs,MSPI_CTRL_CLOCK_RATE);
    if (enable){
        val |= MSPI_ENABLE_BIT;
        val |= MSPI_RESET_BIT;
    }else{
        val &= ~MSPI_ENABLE_BIT;
        val &= ~MSPI_RESET_BIT;
    }
    mstar_wrl(bs,MSPI_CTRL_CLOCK_RATE,val);
}
static inline void mstar_hw_transfer_trigger(struct mstar_spi *bs)
{
    mstar_wr(bs,MSPI_TRIGGER,MSPI_TRIGGER_BIT);
}
static void mstar_hw_txdummy(struct mstar_spi *bs,u8 len)
{
    int cnt;
    for (cnt = 0; cnt < len>>1;cnt++)
    {
        mstar_wr(bs,mspi_txfifoaddr[cnt],0xffff);
    }
    if (len&1)
    {
        mstar_wrl(bs,mspi_txfifoaddr[cnt],0xff);
    }
}
static void mstar_hw_txfillfifo(struct mstar_spi *bs,const u8*buffer,u8 len)
{
    int cnt;
    for (cnt = 0; cnt < len>>1;cnt++)
    {
        mstar_wr(bs,mspi_txfifoaddr[cnt],buffer[cnt<<1]|(buffer[(cnt<<1)+1]<<8));
    }
    if (len&1)
    {
        mstar_wrl(bs,mspi_txfifoaddr[cnt],buffer[cnt<<1]);
    }
}
static void mstar_hw_rxgetfifo(struct mstar_spi *bs,u8*buffer,u8 len)
{
    int cnt;
    for (cnt = 0; cnt < (len>>1);cnt++)
    {
        u16 val = mstar_rd(bs,mspi_rxfifoaddr[cnt]);
        buffer[cnt<<1] = val &0xff;
        buffer[(cnt<<1)+1] = val>>8;
    }
    if (len&1)
    {
        buffer[cnt<<1] = mstar_rdl(bs,mspi_rxfifoaddr[cnt]);
    }
}

static void mstar_spi_hw_receive(struct mstar_spi *bs)
{
    MSPI_PRINT("%s\n",__func__);
    if (bs->rx_buf != NULL)
    {
        mstar_hw_rxgetfifo(bs, bs->rx_buf, bs->current_trans_len);
        bs->rx_buf += bs->current_trans_len;
    }
}
static void mstar_spi_hw_transfer(struct mstar_spi *bs)
{
    int len = bs->len;
    MSPI_PRINT("%s start len=%d \n",__func__,len);
    if (len >= MSPI_WBF_RBF_SIZE_MAX){
        len = MSPI_WBF_RBF_SIZE_MAX;
    }
    if (bs->tx_buf != NULL){
        mstar_hw_txfillfifo(bs, bs->tx_buf, len);
        bs->tx_buf += len;
    }else{
        mstar_hw_txdummy(bs,len);
    }
    mstar_wrl(bs,MSPI_WBF_RBF_SIZE,len);
    bs->current_trans_len = len;
    bs->len -= len;
    mstar_hw_transfer_trigger(bs);
    MSPI_PRINT("%s:%d end\n",__func__,__LINE__);
}

static void mstar_spi_hw_rx_ext(struct mstar_spi *bs)
{
    int  u8Index = 0;
    int  u16TempBuf = 0;
    int  addr_tmp = 0;
    int  j = 0;
    MSPI_PRINT("%s %d\n",__func__,__LINE__);
    j =  bs->current_trans_len;
    if (bs->rx_buf != NULL)
    {
    #if 0
        for(u8Index = 0; u8Index < j; u8Index++)
        {
            if(u8Index & 1)
            {
                u16TempBuf = ((bs->tx_buf)[u8Index] << 8) | ((bs->tx_buf)[u8Index-1]);
                if(u8Index >>WB16_INDEX)
                {
                   addr_tmp = MSPI_READ_EXT_BUF_OFFSET+WB16_INDEX+((u8Index&(~(1<<WB16_INDEX)))>> 1);
                }
                else if(u8Index >>WB8_INDEX)
                {
                   addr_tmp = MSPI_READ_EXT_BUF_OFFSET+((u8Index&(~(1<<WB8_INDEX)))>> 1);
                }
                else
                {
                   addr_tmp = (MSPI_READ_BUF_OFFSET + (u8Index >> 1));
                }
                u16TempBuf =  mstar_rd(bs,addr_tmp);
                (bs->rx_buf)[u8Index] = u16TempBuf >> 8;
                (bs->rx_buf)[u8Index-1] = u16TempBuf & 0xFF;
            }
            else if(u8Index == (j -1))
            {
                if(u8Index >>WB16_INDEX)
                {
                   addr_tmp = MSPI_READ_EXT_BUF_OFFSET+WB16_INDEX+((u8Index&(~(1<<WB16_INDEX)))>> 1);
                }
                else if(u8Index >>WB8_INDEX)
                {
                   addr_tmp = MSPI_READ_EXT_BUF_OFFSET+((u8Index&(~(1<<WB8_INDEX)))>> 1);
                }
                else
                {
                   addr_tmp = (MSPI_READ_BUF_OFFSET + (u8Index >> 1));
                }
                u16TempBuf =  mstar_rd(bs,addr_tmp);
                (bs->rx_buf)[u8Index] = u16TempBuf >> 8;
            }
        }
        #else
        mstar_hw_rxgetfifo(bs, bs->rx_buf, j);
        #endif
        bs->rx_buf += j;
    }
}

static void mstar_spi_hw_xfer_ext(struct mstar_spi *bs)
{
    int  u8Index = 0;
    int  u16TempBuf = 0;
    int  addr_tmp = 0;
    int  j = 0;

    j = bs->len;
    if (j >= MSPI_WBF_RBF_SIZE_MAX){
        j = MSPI_WBF_RBF_SIZE_MAX;
    }

    if (bs->tx_buf != NULL)
    {
    #if 0
        for(u8Index = 0; u8Index < j; u8Index++)
        {
            if(u8Index & 1)
            {
                u16TempBuf = ((bs->tx_buf)[u8Index] << 8) | ((bs->tx_buf)[u8Index-1]);
                if(u8Index >>WB16_INDEX)
                {
                   addr_tmp = MSPI_WRITE_EXT_BUF_OFFSET+WB16_INDEX+((u8Index&(~(1<<WB16_INDEX)))>> 1);
                }
                else if(u8Index >>WB8_INDEX)
                {
                   addr_tmp = MSPI_WRITE_EXT_BUF_OFFSET+((u8Index&(~(1<<WB8_INDEX)))>> 1);
                }
                else
                {
                   addr_tmp = (MSPI_WRITE_BUF_OFFSET + (u8Index >> 1));
                }
                //if (bs->len > 30)
                //    printk("%s %d,  bs->len= %d, 0x%02x = 0x%04x\n",__func__,__LINE__,bs->len,addr_tmp,u16TempBuf);
                mstar_wr(bs,addr_tmp,u16TempBuf);
            }
            else if(u8Index == (j -1))
            {
                if(u8Index >>WB16_INDEX)
                {
                   addr_tmp = MSPI_WRITE_EXT_BUF_OFFSET+WB16_INDEX+((u8Index&(~(1<<WB16_INDEX)))>> 1);
                }
                else if(u8Index >>WB8_INDEX)
                {
                   addr_tmp = MSPI_WRITE_EXT_BUF_OFFSET+((u8Index&(~(1<<WB8_INDEX)))>> 1);
                }
                else
                {
                   addr_tmp = (MSPI_WRITE_BUF_OFFSET + (u8Index >> 1));
                }
                mstar_wr(bs,addr_tmp,(bs->tx_buf)[u8Index]);

                //if (bs->len ==9)
                //    printk("%s %d,  bs->len= %d,read[ 0x%02x] = 0x%04x , read back= 0x%04x\n",__func__,__LINE__,bs->len,addr_tmp,(bs->tx_buf)[u8Index],mstar_rd(bs,addr_tmp));
            }
        }
#else
        mstar_hw_txfillfifo(bs, bs->tx_buf, j);
#endif
        bs->tx_buf += j;
        mstar_wr(bs,MSPI_WBF_RBF_SIZE,j);
    }
    else
    {
        if (bs->rx_buf != NULL)
        {
           mstar_wr(bs,MSPI_WBF_RBF_SIZE,j<<8);
        }
    }
    bs->len -= j;
    bs->current_trans_len = j;
    mstar_hw_transfer_trigger(bs);

}

static irqreturn_t mstar_spi_interrupt(int irq, void *dev_id)
{
	struct spi_master *master = dev_id;
	struct mstar_spi *bs = spi_master_get_devdata(master);
    MSPI_PRINT("%s %d  bs->current_trans_len=%d \n",__func__,__LINE__,bs->current_trans_len);
    if(mstar_rd(bs,MSPI_DONE_FLAG)){
        mstar_hw_clear_done(bs);
        if (bs->current_trans_len != 0){
#if 0  // for full-deplex fifo
            mstar_spi_hw_receive(bs);
 #else  // for half-deplex fifo or dual mode used
            mstar_spi_hw_rx_ext(bs);
#endif
        }else{
            return IRQ_NONE;
        }
        if (bs->len != 0){
#if 0  // for full-deplex fifo
           mstar_spi_hw_transfer(bs);
#else  // for half-deplex fifo or dual mode used
            mstar_spi_hw_xfer_ext(bs);
#endif
        }
        else{
            bs->current_trans_len = 0;
            complete(&bs->done);
        }
        MSPI_PRINT("%s\n",__func__);
		return IRQ_HANDLED;
	}
    dev_err(&master->dev, "Error:incorrect irq num!\n");
    mstar_hw_clear_done(bs);
    MSPI_PRINT("%s\n",__func__);
	return IRQ_NONE;
}

static int mstar_spi_start_transfer(struct spi_device *spi,
		struct spi_transfer *tfr)
{
	struct mstar_spi *bs = spi_master_get_devdata(spi->master);
    MSPI_PRINT("%s:%d start\n",__func__,__LINE__);
#if CONFIG_DEBUG_MSPI
    mstar_hw_set_pin_mode(bs,spi);
#endif

    /*
    *   Setup mspi clock for this transfer.
    */
    mstar_hw_set_clock(bs,spi,tfr);

    /*
    *   Setup mspi cpol & cpha for this transfer.
    */
    mstar_hw_set_mode(bs,spi);

    /*
    *   Setup mspi transfer bits for this transfer.
    */
    mstar_hw_set_bits(bs,spi);

    /*
    * Enable SPI master controller&&Interrupt.
    */
    mstar_hw_enable(bs,true);
    mstar_hw_clear_done(bs);
    mstar_hw_enable_interrupt(bs,true);

    /*
    *   Setup mspi chip select for this transfer.
    */
    mstar_hw_chip_select(bs,spi,true);
#if LINUX_VERSION_CODE < KERNEL_VERSION(3, 13, 1)
    INIT_COMPLETION(bs->done);
#else
	reinit_completion(&bs->done);
#endif
    bs->tx_buf = tfr->tx_buf;
    bs->rx_buf = tfr->rx_buf;
    bs->len = tfr->len;

   /*
    *   Start transfer loop.
    */
    //Check if dual mode or single mode
    u8 val = mstar_rdl(bs,MSPI_CTR2);
    if(tfr->rx_nbits == SPI_NBITS_DUAL || tfr->tx_nbits == SPI_NBITS_DUAL) {
        val|= MSPI_DUAL_MODE_BIT;
    }
    else {
        val &= ~MSPI_DUAL_MODE_BIT;
    }
    mstar_wrl(bs,MSPI_CTR2,val);

#if 0  // for full-deplex fifo
    mstar_spi_hw_transfer(bs);
#else  // for half-deplex fifo or dual mode used
    mstar_spi_hw_xfer_ext(bs);
#endif
    MSPI_PRINT("%s:%d  end\n",__func__,__LINE__);
    return 0;
}

static int mstar_spi_finish_transfer(struct spi_device *spi,
		struct spi_transfer *tfr, bool cs_change)
{
    struct mstar_spi *bs = spi_master_get_devdata(spi->master);
    MSPI_PRINT("%s:%d start\n",__func__,__LINE__);
    if (tfr->delay_usecs)
	udelay(tfr->delay_usecs);

    /* Cancel chip select.*/  // false: pull H,  ture: pull L
    mstar_hw_chip_select(bs,spi,cs_change);
    MSPI_PRINT("%s:%d end\n",__func__,__LINE__);
	return 0;
}

static int mstar_spi_transfer_one(struct spi_master *master,
		struct spi_message *mesg)
{
    struct mstar_spi *bs = spi_master_get_devdata(master);
    struct spi_transfer *tfr;
    struct spi_device *spi = mesg->spi;
    int err = 0;
    unsigned int timeout;
        bool cs_change = true;
        MSPI_PRINT("%s:%d start \n",__func__,__LINE__);

    list_for_each_entry(tfr, &mesg->transfers, transfer_list) {
        err = mstar_spi_start_transfer(spi, tfr);
        if (err) {
            printk("%s:%d \n",__func__,__LINE__);
    	    goto out;
        }
    	timeout = wait_for_completion_timeout(&bs->done,
    			msecs_to_jiffies(MSTAR_SPI_TIMEOUT_MS));
    	if (!timeout) {
            printk("MSPI timeout!!%s:%d \n",__func__,__LINE__);
            err = -ETIMEDOUT;
            goto out;
    	}
        #if 1 //8570 read command for each spi_transfer not for each list
    	cs_change = tfr->cs_change;  // false: pull H,  ture: pull L
        #endif
    	err = mstar_spi_finish_transfer(spi, tfr, cs_change);
        if (err) {
            printk("%s:%d \n",__func__,__LINE__);
            goto out;
        }
        mesg->actual_length += (tfr->len - bs->len);

        //Disable dual mode when finished.
        u8 val = mstar_rdl(bs,MSPI_CTR2);
        val &= ~MSPI_DUAL_MODE_BIT;
        mstar_wrl(bs,MSPI_CTR2,val);
    }

out:

    mesg->status = err;
    spi_finalize_current_message(master);
    MSPI_PRINT("%s:%d  end\n",__func__,__LINE__);
    return 0;
}
static const struct of_device_id mstar_mspi_match[] = {
	{ .compatible = "mstar,mstar-mspi", },
	{}
};
MODULE_DEVICE_TABLE(of, mstar_mspi_match);

static int mstar_spi_probe(struct platform_device *pdev)
{
    struct spi_master *master;
    struct mstar_spi *bs;
    int err = -ENODEV;

    master = spi_alloc_master(&pdev->dev, sizeof(*bs));
    if (!master) {
        dev_err(&pdev->dev, "spi_alloc_master() failed\n");
        return -ENOMEM;
    }

    platform_set_drvdata(pdev, master);
#ifdef CONFIG_IDME
    if ((idme_get_usr_flags_value() & USR_FLAGS_LOAD_MT8570)) {
	    printk("DSP_ON set On %s:%d \n",__func__,__LINE__);
            REG_ADDR((0x0F<<9) + (0x08<<2)) &= ~(BIT(1));
    }
    REG_ADDR((0x0F<<9) + (0x08<<2)) &= ~(BIT(1));
#endif
    master->mode_bits = MSTAR_SPI_MODE_BITS;
    master->bits_per_word_mask = BIT(8 - 1)|BIT(7 - 1)
                            |BIT(6 - 1)|BIT(5 - 1)
                            |BIT(4 - 1)|BIT(3 - 1)
                            |BIT(2 - 1)|BIT(1 - 1);

    master->transfer_one_message = mstar_spi_transfer_one;
    master->dev.of_node = pdev->dev.of_node;

    bs = spi_master_get_devdata(master);

    init_completion(&bs->done);
#if 1  // use MSPI2, PAD_PCM2*
    if(of_match_device(mstar_mspi_match,&pdev->dev)){
        dev_err(&pdev->dev, "in mstar_mspi_match.\n");
        err = of_property_read_u32_index(pdev->dev.of_node, "reg",2,&bs->regs);
        if (err){
            dev_err(&pdev->dev, "could not get resource\n");
            return -EINVAL;
        } else {
            printk("[mspi] bs->regs = 0x%x\n",bs->regs);
        }

        err = of_property_read_u32(pdev->dev.of_node, "interrupts",&bs->irq);
        if (err){
            dev_err(&pdev->dev, "could not get resource\n");
            return -EINVAL;
        } else {
            printk("[mspi] bs->irq = %d\n",bs->irq);
        }
        err = of_property_read_u32(pdev->dev.of_node, "mspi_channel",&bs->mspi_channel);
        if (err){
            dev_err(&pdev->dev, "could not get resource\n");
            return -EINVAL;
        } else {
            printk("[mspi] bs->mspi_channel = %d\n",bs->mspi_channel);
        }
        //err = of_property_read_u32(pdev->dev.of_node, "num_chipselect",&bs->num_chipselect);
        err = of_property_read_u32(pdev->dev.of_node, "num-cs",&bs->num_chipselect);
		if (err){
            dev_err(&pdev->dev, "could not get resource num_chipselect, set default 1.\n");
			bs->num_chipselect = 1;
            //return -EINVAL;
        } else {
            printk("[mspi] bs->num_chipselect = %d\n",bs->num_chipselect);
        }
        err = of_property_read_u32(pdev->dev.of_node, "bus_num",&bs->bus_num);
        if (err){
            dev_err(&pdev->dev, "could not get resource bus_num, set default 0.\n");
			bs->bus_num = 0;
            //return -EINVAL;
        } else {
            printk("[mspi] bs->bus_num = %d\n",bs->bus_num);
        }
        //clk bank for mspi channel.
        bs->clkgen = 0x103300*2;  // should read from dts later.
	}else{
        struct mstar_spi_data *data = dev_get_platdata(&pdev->dev);
        if (!data){
            dev_err(&pdev->dev, "could not get resource %d\n",__LINE__);
            return -EINVAL;
        }
        bs->regs = data->regs;
        bs->irq = data->irq;
        bs->mspi_channel = data->mspi_channel;
        bs->num_chipselect = data->num_chipselect;
        bs->bus_num = data->bus_num;
        bs->clkgen = data->clkgen;
		dev_err(&pdev->dev, "not in mstar_mspi_match.\n");
    }
	master->num_chipselect = bs->num_chipselect;
	master->bus_num = bs->bus_num;
    #else  // for MSPI_TSLINK, PAD_MIC_*
        bs->regs = 0x153E00*2;
        bs->irq = 73;
        bs->mspi_channel = 3;
        bs->num_chipselect = 1;
        bs->bus_num = 1;
        bs->clkgen = 0x100B00*2;  // should read from dts later.

        //CONFIG MSPI_TSLINK pad ( reg_mic_md = 12)
        u16 temp = REG_ADDR((0x3229<<9) + (0x10<<2));
        //printk("%s::%d TSLINK pad = %d\n", __func__,__LINE__,temp);
        temp = temp & ~(BIT(0)) & ~(BIT(1)) | (BIT(2)) | (BIT(3));
        //printk("%s::%d temp = %d\n", __func__,__LINE__,temp);
        REG_ADDR((0x3229<<9) + (0x10<<2)) = temp ;
        temp = REG_ADDR((0x3229<<9) + (0x10<<2));
        printk("%s::%d TSLINK pad = %d\n", __func__,__LINE__,temp);
        //driving to 16mA
        REG_ADDR((0x322E<<9) + (0x20<<2)) |= (BIT(4));
        REG_ADDR((0x322E<<9) + (0x20<<2)) |= (BIT(5));
        REG_ADDR((0x322E<<9) + (0x21<<2)) |= (BIT(4));
        REG_ADDR((0x322E<<9) + (0x21<<2)) |= (BIT(5));
        REG_ADDR((0x322E<<9) + (0x22<<2)) |= (BIT(4));
        REG_ADDR((0x322E<<9) + (0x22<<2)) |= (BIT(5));
    #endif
    if (!bs->regs || !bs->irq) {
        dev_err(&pdev->dev, "could not get resource  %d\n",__LINE__);
        return -EINVAL;
    }

    err = devm_request_irq(&pdev->dev,bs->irq, mstar_spi_interrupt, 0,
        dev_name(&pdev->dev), master);
    if (err) {
        dev_err(&pdev->dev, "could not request IRQ: %d:%d\n", bs->irq,err);
        return err;
    }

    master->rt = true;
    err = spi_register_master(master);
    if (err) {
        dev_err(&pdev->dev, "could not register SPI master: %d\n", err);
        return err;
    }
    return 0;
}

static int mstar_spi_remove(struct platform_device *pdev)
{
	struct spi_master *master = platform_get_drvdata(pdev);
	struct mstar_spi *bs = spi_master_get_devdata(master);

	devm_free_irq(&pdev->dev,bs->irq, master);
	spi_unregister_master(master);

	spi_master_put(master);

	return 0;
}

static int mstar_spi_pm_resume(struct platform_device *pdev)
{
    printk("%s is resume!\n",__func__);
#ifdef CONFIG_IDME
    if ((idme_get_usr_flags_value() & USR_FLAGS_LOAD_MT8570)) {
	    printk("DSP_ON set On %s:%d \n",__func__,__LINE__);
            REG_ADDR((0x0F<<9) + (0x08<<2)) &= ~(BIT(1));
    }
#endif
    return 0;
}

static int mstar_spi_pm_suspend(struct platform_device *pdev)
{
    printk("%s is suspend!\n",__func__);
#ifdef CONFIG_IDME
    if ((idme_get_usr_flags_value() & USR_FLAGS_LOAD_MT8570)) {
        printk("DSP_ON set Off  %s:%d \n",__func__,__LINE__);
        REG_ADDR((0x0F<<9) + (0x08<<2)) |= (BIT(1));
    }
#endif
    return 0;
}

struct dev_pm_ops const mstar_spi_pm_ops = {
	.suspend         = mstar_spi_pm_suspend,
	.resume           = mstar_spi_pm_resume,
};

static struct platform_driver mstar_spi_driver = {
	.driver		= {
		.name		= DRV_NAME,
		.owner		= THIS_MODULE,
		.of_match_table	= mstar_mspi_match,
		.pm = &mstar_spi_pm_ops,
	},
	.probe		= mstar_spi_probe,
	.remove		= mstar_spi_remove,
};

module_platform_driver(mstar_spi_driver);

MODULE_DESCRIPTION("MSPI controller driver for MSTAR");
MODULE_AUTHOR("Vick Sun <vick.sun@mstarsemi.com>");
MODULE_LICENSE("GPL v2");
