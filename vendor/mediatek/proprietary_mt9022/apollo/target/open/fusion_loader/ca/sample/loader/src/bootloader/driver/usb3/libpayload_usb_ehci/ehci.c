/*
 * This file is part of the libpayload project.
 *
 * Copyright (C) 2010 coresystems GmbH
 *
 * Redistribution and use in source and binary forms, with or without
 * modification, are permitted provided that the following conditions
 * are met:
 * 1. Redistributions of source code must retain the above copyright
 *    notice, this list of conditions and the following disclaimer.
 * 2. Redistributions in binary form must reproduce the above copyright
 *    notice, this list of conditions and the following disclaimer in the
 *    documentation and/or other materials provided with the distribution.
 * 3. The name of the author may not be used to endorse or promote products
 *    derived from this software without specific prior written permission.
 *
 * THIS SOFTWARE IS PROVIDED BY THE AUTHOR AND CONTRIBUTORS ``AS IS'' AND
 * ANY EXPRESS OR IMPLIED WARRANTIES, INCLUDING, BUT NOT LIMITED TO, THE
 * IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS FOR A PARTICULAR PURPOSE
 * ARE DISCLAIMED.  IN NO EVENT SHALL THE AUTHOR OR CONTRIBUTORS BE LIABLE
 * FOR ANY DIRECT, INDIRECT, INCIDENTAL, SPECIAL, EXEMPLARY, OR CONSEQUENTIAL
 * DAMAGES (INCLUDING, BUT NOT LIMITED TO, PROCUREMENT OF SUBSTITUTE GOODS
 * OR SERVICES; LOSS OF USE, DATA, OR PROFITS; OR BUSINESS INTERRUPTION)
 * HOWEVER CAUSED AND ON ANY THEORY OF LIABILITY, WHETHER IN CONTRACT, STRICT
 * LIABILITY, OR TORT (INCLUDING NEGLIGENCE OR OTHERWISE) ARISING IN ANY WAY
 * OUT OF THE USE OF THIS SOFTWARE, EVEN IF ADVISED OF THE POSSIBILITY OF
 * SUCH DAMAGE.
 */

//#define USB_DEBUG

#if 0 //MSTAR_USB
#include <libpayload.h>
#include <arch/barrier.h>
#include <arch/cache.h>
#endif
#include "MsCommon.h"
#include "virtual.h"

#include "ehci.h"
#include "ehci_private.h"

#ifdef MS_USB
#define EHCI_MEM_FREE		0x01
#define EHCI_MEM_USED		0x02

#define EHCI_QTD_SIZE		sizeof(qtd_t)
#define EHCI_QTD_COUNT		0x20
u8 qtd_buf[EHCI_QTD_SIZE * EHCI_QTD_COUNT] __attribute__ ((aligned (128)));
u8 qtd_manage[EHCI_QTD_COUNT];
u8 *qtd_buf_ptr = NULL;

#define EHCI_QH_SIZE		64
#define EHCI_QH_COUNT		0x20
u8 qh_buf[EHCI_QH_SIZE * EHCI_QH_COUNT] __attribute__ ((aligned (128)));
u8 qh_manage[EHCI_QH_COUNT];
u8 *qh_buf_ptr = NULL;

#define EHCI_PERIOD_COUNT	1024
u32 period_list[EHCI_PERIOD_COUNT] __attribute__ ((aligned (4096)));

struct ehci_hcd ehci_hcds[] =
{
	{0, MSTAR_UTMI_BASE,MSTAR_UHC_BASE, MSTAR_USBC_BASE, MSTAR_INIT_FLAG, MSTAR_COMP0},
	{1, MSTAR_UTMI1_BASE,MSTAR_UHC1_BASE, MSTAR_USBC1_BASE, MSTAR_INIT1_FLAG, MSTAR_COMP1},
	{2, MSTAR_UTMI2_BASE,MSTAR_UHC2_BASE, MSTAR_USBC2_BASE, MSTAR_INIT2_FLAG, MSTAR_COMP2},
	{3, MSTAR_UTMI3_BASE,MSTAR_UHC3_BASE, MSTAR_USBC3_BASE, MSTAR_INIT3_FLAG, MSTAR_COMP3},
	{4, MSTAR_UTMI4_BASE,MSTAR_UHC4_BASE, MSTAR_USBC4_BASE, MSTAR_INIT4_FLAG, MSTAR_COMP4},
};

static u32 miu0_bus_base_addr;
#if defined(MIU1_BUS_BASE_ADDR)
static u32 miu1_bus_base_addr;
#endif
#if defined(MIU2_BUS_BASE_ADDR)
static u32 miu2_bus_base_addr;
#endif

u8 ehci_readb(u32 base, u16 offset)
{
	offset = (offset & ~(1<<0)) * 2 + (offset & (1<<0));

	return(*((u8 volatile *) ( base + offset)));
}

void ehci_writeb(u32 base, u16 offset, u8 value)
{
	offset = (offset & ~(1<<0)) * 2 + (offset & (1<<0));

	(*((u8 volatile *) ( base + offset))) = value;
}

u16 ehci_readw(u32 base, u16 bOffset)
{
	if (bOffset & (1<<0)) {
		ehci_error("ehci_readw: invalid offset %x\n", bOffset);
		return 0;
	}

	return(*((u16 volatile *) ( base + bOffset*2)));
}

void ehci_writew(u32 base, u16 bOffset, u16 value)
{
	if (bOffset & (1<<0)) {
		ehci_error("ehci_writew: invalid offset %x\n", bOffset);
		return;
	}

	(*((u16 volatile *) ( base + bOffset*2))) = value;
}

u32 ehci_readl(u32 base, u16 offset)
{
	if (offset & ((1<<0)|(1<<1))) {
		ehci_error("ehci_readl: invalid offset %x\n", offset);
		return 0;
	}

	return ( ((u32) ehci_readw(base, offset+2)) << 16 |
			ehci_readw(base, offset) );
}

void ehci_writel(u32 base, u16 offset, u32 value)
{
	if (offset & ((1<<0)|(1<<1))) {
		ehci_error("ehci_writel: invalid offset %x\n", offset);
		return;
	}

	ehci_writew(base, offset, value & 0xffff);
	ehci_writew(base, offset+2, (value >> 16) & 0xffff);
}

/* for real 32bits register access, for example xhci bank */
#define ehci_read32(addr) 		*((volatile u32 *)(addr))
#define ehci_write32(val, addr)	(*((volatile u32 *)(addr)) = (u32)val)


unsigned int VA2PA(unsigned int u32_DMAAddr)
{
	u32_DMAAddr = MsOS_VA2PA(u32_DMAAddr);

#if defined(MIU1_BUS_BASE_ADDR)
	if(u32_DMAAddr < miu1_bus_base_addr)
	{
		u32_DMAAddr -= miu0_bus_base_addr;
		u32_DMAAddr += MIU0_PHY_BASE_ADDR;
	}
#if defined(MIU2_BUS_BASE_ADDR)
	else if(u32_DMAAddr < miu2_bus_base_addr)
	{
		u32_DMAAddr -= miu1_bus_base_addr;
		u32_DMAAddr |= MIU1_PHY_BASE_ADDR;
	}
	else
	{
		u32_DMAAddr -= miu2_bus_base_addr;
		u32_DMAAddr |= MIU2_PHY_BASE_ADDR;
	}
#else
	else
	{
		u32_DMAAddr -= miu1_bus_base_addr;
		u32_DMAAddr |= MIU1_PHY_BASE_ADDR;
	}
#endif
#else
	u32_DMAAddr -= miu0_bus_base_addr;
	u32_DMAAddr += MIU0_PHY_BASE_ADDR;
#endif
	return u32_DMAAddr;
}

unsigned int PA2VA(unsigned int u32_DMAAddr)
{
#if defined(MIU1_BUS_BASE_ADDR)
	if(u32_DMAAddr < MIU1_PHY_BASE_ADDR)
	{
		u32_DMAAddr -= MIU0_PHY_BASE_ADDR;
		u32_DMAAddr += miu0_bus_base_addr;
	}
#if defined(MIU2_BUS_BASE_ADDR)
	else if(u32_DMAAddr < MIU2_PHY_BASE_ADDR)
	{
		u32_DMAAddr -= MIU1_PHY_BASE_ADDR;
		u32_DMAAddr |= miu1_bus_base_addr;
	}
	else
	{
		u32_DMAAddr -= MIU2_PHY_BASE_ADDR;
		u32_DMAAddr |= miu2_bus_base_addr;
	}
#else
	else
	{
		u32_DMAAddr -= MIU1_PHY_BASE_ADDR;
		u32_DMAAddr |= miu1_bus_base_addr;
	}
#endif
#else
	u32_DMAAddr -= MIU0_PHY_BASE_ADDR;
	u32_DMAAddr += miu0_bus_base_addr;
#endif
	u32_DMAAddr=MsOS_PA2KSEG1(u32_DMAAddr); // mapping to uncache address

	return  u32_DMAAddr;
}

#if 0
void *
ehci_align(const size_t min_align, const size_t size)
{
	size_t align;
	void * ptr = NULL;
	u32 u4AllocSize;

	ehci_debug("Aligning %ld to %ld\n", size, min_align);

	if (!(size & (size - 1)))
		align = size; /* It's a power of 2 */
	else
		align = 1 << ((sizeof(unsigned) << 3) - __builtin_clz(size));

	if (size < min_align)
		align = min_align;

	u4AllocSize = size + align;
	ptr = x_mem_alloc(u4AllocSize);
	ehci_debug("[EHCI] alloc mem ptr: 0x%x\n", (u32)ptr);
	if(ptr == NULL){
		ehci_error("[EHCI] NO_MEMORY\n");
		return 0;
	}
	ptr = (void *)(((virt_to_phys(ptr + align))&(~(align - 1))));

	ehci_debug("[EHCI] return mem ptr: 0x%x\n", (u32)ptr);
	return x_memset(ptr, 0 , size);
}
#endif

void ehci_qtd_buf_init(void)
{
	int i;

	if (qtd_buf_ptr != NULL)
		return;

	qtd_buf_ptr = (u8*) KSEG02KSEG1(qtd_buf);
	for (i=0; i<EHCI_QTD_COUNT; i++)
		qtd_manage[i] = EHCI_MEM_FREE;

	ehci_info("[EHCI] qtd_buf: 0x%x(0x%x), qtd size: %d\n", (u32) qtd_buf, (u32) qtd_buf_ptr, EHCI_QTD_SIZE);
}

void *ehci_qtd_alloc(void)
{
	int i;
	u8 *pbuf;

	for (i = 0;i < EHCI_QTD_COUNT; i++) {
		if (qtd_manage[i] == EHCI_MEM_FREE) {
			/*mark free qtd as used*/
			qtd_manage[i] = EHCI_MEM_USED;

			/*clear qtd buffer*/
			pbuf = (u8*) (qtd_buf_ptr + i * EHCI_QTD_SIZE);
			memset((unsigned char *)pbuf, 0, EHCI_QTD_SIZE);

			ehci_debug("[EHCI] alloc qtd 0x%x\n", (u32) pbuf);
			return pbuf;
		}
	}

	ehci_error("[EHCI] no free qtd!! \n");
	return NULL;
}

void ehci_qtd_free(void *qtd)
{
	u16 index;

	ehci_debug("[EHCI] free qtd 0x%x\n", (u32) qtd);

	if (((u32)qtd < (u32)qtd_buf_ptr) ||
		((u32)qtd > (u32)qtd_buf_ptr + EHCI_QTD_SIZE * (EHCI_QTD_COUNT-1)) ) {
		ehci_error("[EHCI] invalid qtd addess(0x%x) to free\n", (u32)qtd);
		return;
	}

	index = ((u32)qtd - (u32)qtd_buf_ptr) / EHCI_QTD_SIZE;

	qtd_manage[index] = EHCI_MEM_FREE;

	ehci_debug("[EHCI] qtd[%d] is freed\n", index);
}

void ehci_qh_buf_init(void)
{
	int i;

	if (qh_buf_ptr != NULL)
		return;

	qh_buf_ptr = (u8*) KSEG02KSEG1(qh_buf);
	for (i=0; i<EHCI_QH_COUNT; i++)
		qh_manage[i] = EHCI_MEM_FREE;

	ehci_info("[EHCI] qh_buf: 0x%x(0x%x) qh size: %d\n", (u32) qh_buf, (u32) qh_buf_ptr, EHCI_QH_SIZE);
}

void *ehci_qh_alloc(void)
{
	int i;
	u8 *pbuf;

	for (i = 0;i < EHCI_QH_COUNT; i++) {
		if (qh_manage[i] == EHCI_MEM_FREE) {
			/*mark free qh as used*/
			qh_manage[i] = EHCI_MEM_USED;

			/*clear qh buffer*/
			pbuf = (u8*) (qh_buf_ptr + i * EHCI_QH_SIZE);
			memset((unsigned char *)pbuf, 0, EHCI_QH_SIZE);

			ehci_debug("[EHCI] alloc qh 0x%x\n", (u32) pbuf);
			return pbuf;
		}
	}

	ehci_error("[EHCI] no free qh!! \n");
	return NULL;
}

void ehci_qh_free(void *qh)
{
	u16 index;

	ehci_debug("[EHCI] free qh 0x%x\n", (u32) qh);

	if (((u32)qh < (u32)qh_buf_ptr) ||
		((u32)qh > (u32)qh_buf_ptr + EHCI_QH_SIZE * (EHCI_QH_COUNT-1)) ) {
		ehci_error("[EHCI] invalid qh addess(0x%x) to free\n", (u32)qh);
		return;
	}

	index = ((u32)qh - (u32)qh_buf_ptr) / EHCI_QH_SIZE;

	qh_manage[index] = EHCI_MEM_FREE;

	ehci_debug("[EHCI] qh[%d] is freed\n", index);
}
#endif

static void dump_td(u32 addr)
{
#ifdef MS_USB
	qtd_t *td = (qtd_t *) addr;
#else
	qtd_t *td = (qtd_t *) phys_to_virt(addr);
#endif
	ehci_debug("+---------------------------------------------------+\n");
	if (((td->token & (3UL << 8)) >> 8) == 2)
		ehci_debug("|..[SETUP]..........................................|\n");
	else if (((td->token & (3UL << 8)) >> 8) == 1)
		ehci_debug("|..[IN].............................................|\n");
	else if (((td->token & (3UL << 8)) >> 8) == 0)
		ehci_debug("|..[OUT]............................................|\n");
	else
		ehci_debug("|..[]...............................................|\n");
	ehci_debug("|:|============ EHCI TD at [0x%08lx] ==========|:|\n", addr);
	ehci_debug("|:| ERRORS = [%ld] | TOKEN = [0x%08lx] |         |:|\n",
		3 - ((td->token & QTD_CERR_MASK) >> QTD_CERR_SHIFT), td->token);
	ehci_debug("|:+-----------------------------------------------+:|\n");
	ehci_debug("|:| Next qTD        [0x%08lx]                  |:|\n", td->next_qtd);
	ehci_debug("|:+-----------------------------------------------+:|\n");
	ehci_debug("|:| Alt. Next qTD   [0x%08lx]                  |:|\n", td->alt_next_qtd);
	ehci_debug("|:+-----------------------------------------------+:|\n");
	ehci_debug("|:|       | Bytes to Transfer            |[%05ld] |:|\n", (td->token & QTD_TOTAL_LEN_MASK) >> 16);
	ehci_debug("|:|       | PID CODE:                    |    [%ld] |:|\n", (td->token & (3UL << 8)) >> 8);
	ehci_debug("|:|       | Interrupt On Complete (IOC)  |    [%ld] |:|\n", (td->token & (1UL << 15)) >> 15);
	ehci_debug("|:|       | Status Active                |    [%ld] |:|\n", (td->token & (1UL << 7)) >> 7);
	ehci_debug("|:|       | Status Halted                |    [%ld] |:|\n", (td->token & (1UL << 6)) >> 6);
	ehci_debug("|:| TOKEN | Status Data Buffer Error     |    [%ld] |:|\n", (td->token & (1UL << 5)) >> 5);
	ehci_debug("|:|       | Status Babble detected       |    [%ld] |:|\n", (td->token & (1UL << 4)) >> 4);
	ehci_debug("|:|       | Status Transaction Error     |    [%ld] |:|\n", (td->token & (1UL << 3)) >> 3);
	ehci_debug("|:|       | Status Missed Micro Frame    |    [%ld] |:|\n", (td->token & (1UL << 2)) >> 2);
	ehci_debug("|:|       | Split Transaction State      |    [%ld] |:|\n", (td->token & (1UL << 1)) >> 1);
	ehci_debug("|:|       | Ping State                   |    [%ld] |:|\n", td->token & 1UL);
	ehci_debug("|:|-----------------------------------------------|:|\n");
	ehci_debug("|...................................................|\n");
	ehci_debug("+---------------------------------------------------+\n");
}

#if 0 && defined(USB_DEBUG)
static void dump_qh(ehci_qh_t *cur)
{
	qtd_t *tmp_qtd = NULL;
	ehci_debug("+===================================================+\n");
	ehci_debug("| ############# EHCI QH at [0x%08lx] ########### |\n", virt_to_phys(cur));
	ehci_debug("+---------------------------------------------------+\n");
	ehci_debug("| Horizonal Link Pointer         [0x%08lx]       |\n", cur->horiz_link_ptr);
	ehci_debug("+------------------[ 0x%08lx ]-------------------+\n", cur->epchar);
	ehci_debug("|        | Maximum Packet Length           | [%04ld] |\n", ((cur->epchar & (0x7ffUL << 16)) >> 16));
	ehci_debug("|        | Device Address                  |    [%ld] |\n", cur->epchar & 0x7F);
	ehci_debug("|        | Inactivate on Next Transaction  |    [%ld] |\n", ((cur->epchar & (1UL << 7)) >> 7));
	ehci_debug("|        | Endpoint Number                 |    [%ld] |\n", ((cur->epchar & (0xFUL << 8)) >> 8));
	ehci_debug("| EPCHAR | Endpoint Speed                  |    [%ld] |\n", ((cur->epchar & (3UL << 12)) >> 12));
	ehci_debug("|        | Data Toggle Control             |    [%ld] |\n", ((cur->epchar & (1UL << 14)) >> 14));
	ehci_debug("|        | Head of Reclamation List Flag   |    [%ld] |\n", ((cur->epchar & (1UL << 15)) >> 15));
	ehci_debug("|        | Control Endpoint Flag           |    [%ld] |\n", ((cur->epchar & (1UL << 27)) >> 27));
	ehci_debug("|        | Nak Count Reload                |    [%ld] |\n", ((cur->epchar & (0xFUL << 28)) >> 28));
	if (((cur->epchar & (1UL << QH_NON_HS_CTRL_EP_SHIFT)) >> QH_NON_HS_CTRL_EP_SHIFT) == 1) { /* Split transaction */
		ehci_debug("+--------+---------[ 0x%08lx ]----------+--------+\n", cur->epcaps);
		ehci_debug("|        | Hub Port                        |    [%ld] |\n", ((cur->epcaps & (0x7FUL << 23)) >> 23)); /* [29:23] */
		ehci_debug("|        | Hub Address                     |    [%ld] |\n", ((cur->epcaps & (0x7FUL << 16)) >> 16)); /* [22:16] */
	}
	ehci_debug("+---------------------------------------------------+\n");
	ehci_debug("| Current QTD                   [0x%08lx]        |\n", cur->current_td_ptr);

	if (!((cur->horiz_link_ptr == 0) && (cur->epchar == 0))) {
		/* Dump overlay QTD for this QH */
		ehci_debug("+---------------------------------------------------+\n");
		ehci_debug("|::::::::::::::::::: QTD OVERLAY :::::::::::::::::::|\n");
		dump_td(virt_to_phys((void *)&(cur->td)));
		/* Dump all TD tree for this QH */
		tmp_qtd = (qtd_t *)phys_to_virt((cur->td.next_qtd & ~0x1FUL));
		if (tmp_qtd != NULL)
			ehci_debug("|:::::::::::::::::: EHCI QTD CHAIN :::::::::::::::::|\n");
		while (tmp_qtd != NULL)
		{
			dump_td(virt_to_phys(tmp_qtd));
			tmp_qtd = (qtd_t *)phys_to_virt((tmp_qtd->next_qtd & ~0x1FUL));
		}
		ehci_debug("|:::::::::::::::: EOF EHCI QTD CHAIN :::::::::::::::|\n");
		ehci_debug("+---------------------------------------------------+\n");
	} else {
		ehci_debug("+---------------------------------------------------+\n");
	}
}
#endif

static void ehci_start (hci_t *controller)
{
#ifdef MS_USB
	int i = 0;

	ehci_debug("[EHCI] ehci %d start\n", EHCI_INST(controller)->port_index);
	ehci_writel(EHCI_INST(controller)->ehc_base, EHCI_REG_USBCMD,
		ehci_readl(EHCI_INST(controller)->ehc_base, EHCI_REG_USBCMD) | HC_OP_RS);

	while (i++ < 16 * 125) {
		if (!(ehci_readl(EHCI_INST(controller)->ehc_base, EHCI_REG_USBSTS) & HC_OP_HC_HALTED)) {
			return; /* succeed */
		}
		udelay(1); /* delay 1us */
	}
	/* timeout: 16 microframes */
	ehci_error("[EHCI] timeout when starting HC\n");

#else
	EHCI_INST(controller)->operation->usbcmd |= HC_OP_RS;
#endif
}

static void ehci_stop (hci_t *controller)
{
#ifdef MS_USB
	int i = 0;

	ehci_debug("[EHCI] ehci %d stop\n", EHCI_INST(controller)->port_index);
	ehci_writel(EHCI_INST(controller)->ehc_base, EHCI_REG_USBCMD,
		ehci_readl(EHCI_INST(controller)->ehc_base, EHCI_REG_USBCMD) & ~HC_OP_RS);

	while (i++ < 16 * 125) {
		if (ehci_readl(EHCI_INST(controller)->ehc_base, EHCI_REG_USBSTS) & HC_OP_HC_HALTED) {
			return; /* succeed */
		}
		udelay(1); /* delay 1us */
	}
	/* timeout: 16 microframes */
	ehci_error("[EHCI] timeout when stopping HC\n");
#else
	EHCI_INST(controller)->operation->usbcmd &= ~HC_OP_RS;
#endif
}

static void ehci_reset (hci_t *controller)
{
#ifdef MS_USB
	int count = 0;

	ehci_debug("[EHCI] ehci %d reset\n", EHCI_INST(controller)->port_index);
	ehci_stop(controller);

	if (ehci_readl(EHCI_INST(controller)->ehc_base, EHCI_REG_USBSTS) & HC_OP_HC_HALTED) {
		ehci_writel(EHCI_INST(controller)->ehc_base, EHCI_REG_USBCMD, HC_OP_HC_RESET);

		/* wait 100 ms */
		for (count = 0; count < 1000; count++) {
			if (!(ehci_readl(EHCI_INST(controller)->ehc_base, EHCI_REG_USBCMD) & HC_OP_HC_RESET)) {
				return;
			}
			udelay(100);
		}
	}
	ehci_error("[EHCI] ehci reset failed!\n");
#else
	short count = 0;
	ehci_stop(controller);
	/* wait 10 ms just to be shure */
	mdelay(10);
	if (EHCI_INST(controller)->operation->usbsts & HC_OP_HC_HALTED) {
		EHCI_INST(controller)->operation->usbcmd = HC_OP_HC_RESET;
		/* wait 100 ms */
		for (count = 0; count < 10; count++) {
			mdelay(10);
			if (!(EHCI_INST(controller)->operation->usbcmd & HC_OP_HC_RESET)) {
				return;
			}
		}
	}
	usb_debug("ehci_reset(): reset failed!\n");
#endif
}

static void ehci_reinit (hci_t *controller)
{
}

static int ehci_set_periodic_schedule(ehci_t *ehcic, int enable)
{
#ifdef MS_USB
	ehci_debug("[EHCI] %s ehci %d periodic scheduler\n",
		enable ? "enable" : "disable", ehcic->port_index);
	/* Set periodic schedule status. */
	if (enable)
		ehci_writel(ehcic->ehc_base, EHCI_REG_USBCMD,
			ehci_readl(ehcic->ehc_base, EHCI_REG_USBCMD) | HC_OP_PERIODIC_SCHED_EN);
	else
		ehci_writel(ehcic->ehc_base, EHCI_REG_USBCMD,
			ehci_readl(ehcic->ehc_base, EHCI_REG_USBCMD) & ~HC_OP_PERIODIC_SCHED_EN);

	/* Wait for the controller to accept periodic schedule status.
	 * This shouldn't take too long, but we should timeout nevertheless.
	 */
	enable = enable ? HC_OP_PERIODIC_SCHED_STAT : 0;
	int timeout = 100000; /* time out after 100ms */
	while (((ehci_readl(ehcic->ehc_base, EHCI_REG_USBSTS) & HC_OP_PERIODIC_SCHED_STAT) != enable)
			&& timeout--)
		udelay(1);
	if (timeout < 0) {
		ehci_error("[EHCI] ehci periodic schedule status change timed out.\n");
		return 1;
	}
	return 0;
#else
	/* Set periodic schedule status. */
	if (enable)
		ehcic->operation->usbcmd |= HC_OP_PERIODIC_SCHED_EN;
	else
		ehcic->operation->usbcmd &= ~HC_OP_PERIODIC_SCHED_EN;
	/* Wait for the controller to accept periodic schedule status.
	 * This shouldn't take too long, but we should timeout nevertheless.
	 */
	enable = enable ? HC_OP_PERIODIC_SCHED_STAT : 0;
	int timeout = 100000; /* time out after 100ms */
	while (((ehcic->operation->usbsts & HC_OP_PERIODIC_SCHED_STAT) != enable)
			&& timeout--)
		udelay(1);
	if (timeout < 0) {
		usb_debug("ehci periodic schedule status change timed out.\n");
		return 1;
	}
	return 0;
#endif
}

#ifdef MS_USB
#if defined(ENABLE_USB_NEW_MIU_SEL)
void ehci_miu_sel_setting(u32 usbc_base)
{
	ehci_info("[USB] config miu select [%x] [%x] [%x] ][%x]\n", USB_MIU_SEL0, USB_MIU_SEL1, USB_MIU_SEL2, USB_MIU_SEL3);
	ehci_writeb(usbc_base, 0x14, USB_MIU_SEL0);        //Setting MIU0 segment
	ehci_writeb(usbc_base, 0x16, USB_MIU_SEL1);        //Setting MIU1 segment
	ehci_writeb(usbc_base, 0x17, USB_MIU_SEL2);        //Setting MIU2 segment
	ehci_writeb(usbc_base, 0x18, USB_MIU_SEL3);        //Setting MIU3 segment

	ehci_writeb(usbc_base, 0x19, ehci_readb(usbc_base, 0x19) | 0x01); //Enable miu partition mechanism

	ehci_info("[USB] enable miu lower bound address subtraction\n");
	ehci_writeb(usbc_base, 0x0F, ehci_readb(usbc_base, 0x0F) | 0x01);
}
#endif

void U3phy_init(struct xhc_comp *xhci)
{
#ifdef XHCI_SINGLE_PORT_ENABLE_MAC
        ehci_writeb(xhci->u3phy_D_base, 0x84,
			ehci_readb(xhci->u3phy_D_base, 0x84) | 0x40); // open XHCI MAC clock
#endif

	//-- 28 hpm mstar only---
	ehci_writew(xhci->u3phy_A_base, 0x06, 0x0104);  // for Enable 1G clock pass to UTMI //[2] reg_pd_usb3_purt [7:6] reg_gcr_hpd_vsel

	//U3phy initial sequence
	ehci_writew(xhci->u3phy_A_base, 0x00, 0); 		 // power on rx atop
	ehci_writew(xhci->u3phy_A_base, 0x02, 0);	 // power on tx atop
	//writew(0x0910, (void*) (U3PHY_D_base+0x4*2));        // the same as default
	ehci_writew(xhci->u3phy_A_base, 0x3A, 0);  // overwrite power on rx/tx atop
	ehci_writew(xhci->u3phy_D_base, 0x18, 0x160);
	ehci_writew(xhci->u3phy_D_base, 0x20, 0);	 // power on u3_phy clockgen
	ehci_writew(xhci->u3phy_D_base, 0x22, 0);	 // power on u3_phy clockgen

#ifdef XHCI_ENABLE_PD_OVERRIDE
        ehci_writew(xhci->u3phy_A_base, 0x3A, 0x308); // [9,8,3] PD_TXCLK_USB3TXPLL, PD_USB3_IBIAS, PD_USB3TXPLL override enable
        ehci_writeb(xhci->u3phy_A_base, 0x03,
			ehci_readb(xhci->u3phy_A_base, 0x03) & 0xbb); // override value 0
#endif

	ehci_writeb(xhci->u3phy_D_base, 0x12, 0xF4);	  //TX lock threshold

	if(xhci->xhci_base != NULL) {
		//disable compliance mode
		ehci_writeb(xhci->xhci_base+0x6817, 0x00,
			ehci_readb(xhci->xhci_base+0x6817, 0x00) | BIT(7));
	}
}

void xhci_enable_clock(struct xhc_comp *xhci)
{
	static int clock_enable = 0;

	if (clock_enable)
		return;

	ehci_info("xhci_enable_clock\n");
	U3phy_init(xhci);
	clock_enable = 1;
}

#define PORT_PE				(1 << 1)
#define PORT_PLS_MASK		(0xf << 5)
#define PORT_LINK_STROBE	(1 << 16)

#define XHCI_PORT_RO	((1<<0) | (1<<3) | (0xf<<10) | (1<<30))
#define XHCI_PORT_RWS	((0xf<<5) | (1<<9) | (0x3<<14) | (0x7<<25))

#define USB_SS_PORT_LS_SS_DISABLED	0x0080
#define USB_SS_PORT_LS_RX_DETECT		0x00a0

u32 xhci_port_state_to_neutral(u32 state)
{
	/* Save read-only status and port state */
	return (state & XHCI_PORT_RO) | (state & XHCI_PORT_RWS);
}

void xhci_ssport_set_state(struct xhc_comp *xhci, int bOn)
{
	u32 temp;

	temp = ehci_read32((void*)(xhci->xhci_port_addr));
	ehci_info("port status 0x%lx: 0x%lx\n", xhci->xhci_port_addr, temp);
	if (bOn) {
		if ((temp & PORT_PLS_MASK) == USB_SS_PORT_LS_SS_DISABLED) {

			temp = xhci_port_state_to_neutral(temp);
			temp &= ~PORT_PLS_MASK;
			temp |= PORT_LINK_STROBE | USB_SS_PORT_LS_RX_DETECT;

			ehci_write32(temp, (void*)(xhci->xhci_port_addr));

			mdelay(10);
			temp = ehci_read32((void*)(xhci->xhci_port_addr));
			ehci_info("port status: 0x%lx\n", temp);
		}
	} else {
		if ((temp & PORT_PLS_MASK) != USB_SS_PORT_LS_SS_DISABLED) {

			temp = xhci_port_state_to_neutral(temp);
			ehci_write32(temp | PORT_PE, (void*)(xhci->xhci_port_addr));

			mdelay(10);
			temp = ehci_read32((void*)(xhci->xhci_port_addr));
			ehci_info("port status: 0x%lx\n", temp);
		}
	}

}

void xhci_ppc(struct xhc_comp *xhci, int	bOn)
{
	u16 addr_w, bit_num;
	u32 addr, gpio_addr;
	u8  value, low_active;

	switch (xhci->port_index) {
	case 0:
		addr_w = ehci_readw(xhci->u3top_base, 0xFC);
		addr = (u32)addr_w << 8;
		addr_w = ehci_readw(xhci->u3top_base, 0xFE);
		addr |= addr_w & 0xFF;
		bit_num = (addr_w >> 8) & 0x7;
		low_active = (u8)((addr_w >> 11) & 0x1);
		break;
	case 1:
		addr_w = ehci_readw(xhci->u3top_base, 0xE6);
		addr = (u32)addr_w << 8;
		addr_w = ehci_readw(xhci->u3top_base, 0xE8);
		addr |= addr_w & 0xFF;
		bit_num = (addr_w >> 8) & 0x7;
		low_active = (u8)((addr_w >> 11) & 0x1);
		break;
	default:	/* "can't happen" */
		return;
	}

	if (addr)
	{
		ehci_info("xhci_ppc: turn %s USB3.0 port %d power \n", (bOn) ? "on" : "off", xhci->port_index);
		ehci_info("Addr: 0x%x bit_num: %d low_active:%d\n", addr, bit_num, low_active);

		value = (u8)(1 << bit_num);
		if (low_active^bOn)
		{
			ehci_writeb(_MSTAR_PM_BASE, addr,
				ehci_readb(_MSTAR_PM_BASE, addr)  | value);
		}
		else
		{
			ehci_writeb(_MSTAR_PM_BASE, addr,
				ehci_readb(_MSTAR_PM_BASE, addr) & (u8)(~value));
		}
	}
	else {
		ehci_info("\n\n!!!! ERROR : xhci: no GPIO information for vbus port power control  !!!! \n\n");
		return;
	}


}

void ehci_hw_init(struct ehci_hcd *hcd)
{
	ehci_debug("[EHCI] ehci_hw_init++\n");

	ehci_info("ehc_base: 0x%x, utmi_base: 0x%x, usbc_base: 0x%x\n",
		hcd->ehc_base,
		hcd->utmi_base,
		hcd->usbc_base);
#if defined(ENABLE_USB_DISK_UPGRADE_EMI_SWITCH)
	if (hcd->init_flag & EHCFLAG_EMI_SET) {
		usb_port_emi_switch();
	}
#endif

#if defined(ENABLE_USB_NEW_MIU_SEL)
	ehci_miu_sel_setting(hcd->usbc_base);
#endif

	/* force DP/DM pull down while HC reset: set */
	ehci_writeb(hcd->utmi_base, 0, ehci_readb(hcd->utmi_base, 0) | 0xc2);

	/* new HW term overwrite: on */
	ehci_writeb(hcd->utmi_base, 0x52,
		ehci_readb(hcd->utmi_base, 0x52) | BIT(5)|BIT(4)|BIT(3)|BIT(2)|BIT(1)|BIT(0));

	ehci_writeb(hcd->usbc_base, 0, 0x0A);	/* Disable MAC initial suspend, Reset UHC */
	ehci_writeb(hcd->usbc_base, 0, 0x28);	/* Release UHC reset, enable UHC XIU function */

	/* Init UTMI squelch level setting before CA */
	if(UTMI_DISCON_LEVEL_2A & (BIT(3)|BIT(2)|BIT(1)|BIT(0)))
	{
		ehci_writeb(hcd->utmi_base, 0x2a,
			UTMI_DISCON_LEVEL_2A & (BIT(3)|BIT(2)|BIT(1)|BIT(0)));
		ehci_info("[USB] init squelch level 0x%x\n", ehci_readb(hcd->utmi_base,0x2a));
	}

	ehci_writeb(hcd->utmi_base, 0x3C,
		ehci_readb(hcd->utmi_base, 0x3C) | 0x01);  /* set CA_START as 1 */

	mdelay(1); // 10->1

	ehci_writeb(hcd->utmi_base, 0x3C,
		ehci_readb(hcd->utmi_base, 0x3C) & ~0x01); /* release CA_START */
#if defined(ENABLE_HS_DM_KEEP_HIGH_ECO)
	ehci_writeb(hcd->utmi_base, 0x10,
		ehci_readb(hcd->utmi_base, 0x10) | 0x40);  // bit<6> for monkey test and HS current
#endif
	while ( (ehci_readb(hcd->utmi_base, 0x3C) & 0x02) == 0);	/* polling bit <1> (CA_END) */

	if (hcd->init_flag & EHCFLAG_DPDM_SWAP)
		ehci_writeb(hcd->utmi_base, 0x0b,
			ehci_readb(hcd->utmi_base, 0x0b) | 0x20);	/* dp dm swap */

	ehci_writeb(hcd->usbc_base, 0x02,
		ehci_readb(hcd->usbc_base, 0x02) & ~0x03);	/* UHC select enable */
	ehci_writeb(hcd->usbc_base, 0x02,
		ehci_readb(hcd->usbc_base, 0x02) | 0x01);	/* UHC select enable */

	ehci_writeb(hcd->ehc_base, 0x40,
		ehci_readb(hcd->ehc_base, 0x40) & ~0x10);	/* 0: VBUS On. */
	udelay(1);	/* delay 1us */
	ehci_writeb(hcd->ehc_base, 0x40,
		ehci_readb(hcd->ehc_base, 0x40) | 0x08);	/* Active HIGH */

	/* force DP/DM pull down while HC reset: release */
	ehci_writeb(hcd->utmi_base, 0, ehci_readb(hcd->utmi_base, 0) & ~0xc2);
	/* new HW term overwrite: off */
	ehci_writeb(hcd->utmi_base, 0x52,
		ehci_readb(hcd->utmi_base, 0x52) & ~(BIT(5)|BIT(4)|BIT(3)|BIT(2)|BIT(1)|BIT(0)));

	ehci_writeb(hcd->utmi_base, 0x06,
		(ehci_readb(hcd->utmi_base, 0x06) & 0x9F) | 0x40);	/* reg_tx_force_hs_current_enable */

	ehci_writeb(hcd->utmi_base, 0x03,
		ehci_readb(hcd->utmi_base, 0x03) | 0x28);	/* Disconnect window select */
	ehci_writeb(hcd->utmi_base, 0x03,
		ehci_readb(hcd->utmi_base, 0x03) & 0xef);	/* Disconnect window select */
	ehci_writeb(hcd->utmi_base, 0x07,
		ehci_readb(hcd->utmi_base, 0x07)  & 0xfd);	/* Disable improved CDR */

#if defined(ENABLE_UTMI_240_AS_120_PHASE_ECO)
	#if defined(UTMI_240_AS_120_PHASE_ECO_INV)
	ehci_writeb(hcd->utmi_base, 0x08,
		ehci_readb(hcd->utmi_base, 0x08) & ~0x08); // bit<3> special for Eiffel analog LIB issue
	#elif defined(UTMI_240_AS_120_PHASE_ECO_INV_IF_REV_0)
	if (MDrv_SYS_GetChipRev() == 0x0) {
		ehci_writeb(hcd->utmi_base, 0x08,
			ehci_readb(hcd->utmi_base, 0x08) & ~0x08); // bit<3> special for Eiffel analog LIB issue
	}
	#else
	ehci_writeb(hcd->utmi_base, 0x08,
		ehci_readb(hcd->utmi_base, 0x08) | 0x08);	/* bit<3> for 240's phase as 120's clock set 1, bit<4> for 240Mhz in mac 0 for faraday 1 for etron */
	#endif
#endif

	ehci_writeb(hcd->utmi_base, 0x09,
		ehci_readb(hcd->utmi_base, 0x09) | 0x81);	/* UTMI RX anti-dead-loc, ISI effect improvement */
#if defined(UTMI_TX_TIMING_SEL_LATCH_PATH_INV_IF_REV_0)
	if (MDrv_SYS_GetChipRev() == 0x0) {
		ehci_writeb(hcd->utmi_base, 0x0b,
			ehci_readb(hcd->utmi_base, 0x0b) & ~0x80);	/* TX timing select latch path */
	}
#else
	ehci_writeb(hcd->utmi_base, 0x0b,
		ehci_readb(hcd->utmi_base, 0x0b) | 0x80);	/* TX timing select latch path */
#endif
	ehci_writeb(hcd->utmi_base, 0x15,
		ehci_readb(hcd->utmi_base, 0x15) | 0x20);	/* Chirp signal source select */
#if defined(ENABLE_UTMI_55_INTERFACE)
	ehci_writeb(hcd->utmi_base, 0x15,
		ehci_readb(hcd->utmi_base, 0x15) | 0x40);	/* change to 55 interface */
#endif

#if defined(ENABLE_PV2MI_BRIDGE_ECO)
	ehci_writeb(hcd->usbc_base, 0x0a,
		ehci_readb(hcd->usbc_base, 0x0a) | 0x40);
#endif

	/* Init UTMI eye diagram parameter setting */
	ehci_writeb(hcd->utmi_base, 0x2c,
		ehci_readb(hcd->utmi_base, 0x2c) | UTMI_EYE_SETTING_2C);
	ehci_writeb(hcd->utmi_base, 0x2d,
		ehci_readb(hcd->utmi_base, 0x2d) | UTMI_EYE_SETTING_2D);
	ehci_writeb(hcd->utmi_base, 0x2e,
		ehci_readb(hcd->utmi_base, 0x2e) | UTMI_EYE_SETTING_2E);
	ehci_writeb(hcd->utmi_base, 0x2f,
		ehci_readb(hcd->utmi_base, 0x2f) | UTMI_EYE_SETTING_2F);

#if _USB_MIU_WRITE_WAIT_LAST_DONE_Z_PATCH
	/* Enabe PVCI i_miwcplt wait for mi2uh_last_done_z */
	ehci_writeb(hcd->ehc_base, 0x83,
		ehci_readb(hcd->ehc_base, 0x83) | BIT(4));
#endif

#if 0 //CHECK ME
	usb_bc_enable(hcd->utmi_base, hcd->bc_base, FALSE);
#endif
	if (hcd->init_flag & EHCFLAG_XHC_COMP)
	{
		//enable xHCI clock
		xhci_enable_clock(&hcd->xhci);
		//disable port
		xhci_ssport_set_state(&hcd->xhci, false);
		//turn on power
		xhci_ppc(&hcd->xhci, true);
	}

	ehci_debug("[EHCI] ehci_hw_init--\n");
}

void ehci_hw_shutdown(struct ehci_hcd *hcd)
{
	if (hcd->init_flag & EHCFLAG_XHC_COMP)
	{
		//turn off power
		xhci_ppc(&hcd->xhci, false);
		//enable port
		xhci_ssport_set_state(&hcd->xhci, true);
		mdelay(1000);
	}
}
#endif

static void ehci_shutdown (hci_t *controller)
{
#ifdef MS_USB
	ehci_info("[EHCI] ehci shutdown++\n");
	detach_controller(controller);

	/* Make sure periodic schedule is disabled */
	ehci_set_periodic_schedule(EHCI_INST(controller), 0);
	controller->stop(controller);
	controller->reset(controller);
	ehci_hw_shutdown(&ehci_hcds[EHCI_INST(controller)->port_index]);

	/* Free all dynamic allocations */
	free((void*)EHCI_INST(controller)->dma_buffer);
	ehci_qtd_free((void *)EHCI_INST(controller)->dummy_qh);
	free((void*)EHCI_INST(controller));
	free((void*)controller);
	ehci_info("[EHCI] ehci shutdown--\n");
#else
	detach_controller(controller);

	/* Make sure periodic schedule is disabled */
	ehci_set_periodic_schedule(EHCI_INST(controller), 0);

	/* Give all ports back to companion controller */
	EHCI_INST(controller)->operation->configflag = 0;

	/* Free all dynamic allocations */
	free((void*)EHCI_INST(controller)->dma_buffer);
	free((void*)phys_to_virt(EHCI_INST(controller)->operation->periodiclistbase));
	free((void *)EHCI_INST(controller)->dummy_qh);
	free((void*)EHCI_INST(controller));
	free((void*)controller);
#endif
}

enum { EHCI_OUT=0, EHCI_IN=1, EHCI_SETUP=2 };

/* returns handled bytes. assumes that the fields it writes are empty on entry */
static int fill_td(qtd_t *td, void* data, int datalen)
{
	u32 total_len = 0;
	u32 page_no = 0;

#ifdef MS_USB
	u32 start = VA2PA((u32)data);
#else
	u32 start = virt_to_phys(data);
#endif
	u32 page = start & ~4095;
	u32 offset = start & 4095;
	u32 page_len = 4096 - offset;

	td->token |= 0 << QTD_CPAGE_SHIFT;
	td->bufptrs[page_no++] = start;

	if (datalen <= page_len) {
		total_len = datalen;
	} else {
		datalen -= page_len;
		total_len += page_len;

		while (page_no < 5) {
			/* we have a continguous mapping between virtual and physical memory */
			page += 4096;

			td->bufptrs[page_no++] = page;
			if (datalen <= 4096) {
				total_len += datalen;
				break;
			}
			datalen -= 4096;
			total_len += 4096;

			/* end TD at a packet boundary if transfer not complete */
			if (page_no == 5)
				total_len &= ~511;
		}
	}
	td->token |= total_len << QTD_TOTAL_LEN_SHIFT;
	return total_len;
}

/* free up data structures */
static void free_qh_and_tds(ehci_qh_t *qh, qtd_t *cur)
{
	qtd_t *next;
	while (cur) {
#ifdef MS_USB
		next = (qtd_t*)PA2VA((u32)(cur->next_qtd & ~31));
		ehci_qtd_free((void *)cur);

		if (cur->next_qtd & QTD_TERMINATE) /*cur is last qtd*/
			break;
#else
		next = (qtd_t*)phys_to_virt(cur->next_qtd & ~31);
		free((void *)cur);
#endif
		cur = next;
	}
#ifdef MS_USB
	ehci_qh_free((void *) qh);
#else
	free((void *)qh);
#endif
}

static int wait_for_tds(qtd_t *head)
{
	/* returns the amount of bytes *not* transmitted, or -1 for error */
	int result = 0;
	qtd_t *cur = head;
	while (1) {
		if (0) dump_td(virt_to_phys(cur));

		/* wait for results */
		/* how long to wait?
		 * tested with some USB2.0 flash sticks:
		 * TUR turn around took
		 *   about 2.2s for the slowest (13fe:3800)
		 *   max. 250ms for the others
		 * slowest non-TUR turn around took about 1.3s
		 * set to 3s to be safe as a failed TUR can be fatal
		 */
#ifdef MS_USB
		int timeout = 3000000; /* time out after 300000 * 1us == 3s */
		while ((cur->token & QTD_ACTIVE) && !(cur->token & QTD_HALTED)
				&& timeout--)
			udelay(1);
#else
		int timeout = 60000; /* time out after 60000 * 50us == 3s */
		while ((cur->token & QTD_ACTIVE) && !(cur->token & QTD_HALTED)
				&& timeout--)
			udelay(50);
#endif
		if (timeout < 0) {
			ehci_error("Error: ehci: queue transfer "
				"processing timed out.\n");
			return -1;
		}
		if (cur->token & QTD_HALTED) {
			ehci_error("ERROR with packet\n");
			dump_td(virt_to_phys(cur));
			ehci_error("-----------------\n");
			return -1;
		}
		result += (cur->token & QTD_TOTAL_LEN_MASK)
				>> QTD_TOTAL_LEN_SHIFT;
		if (cur->next_qtd & 1) {
			break;
		}
		if (0) dump_td(virt_to_phys(cur));
		/* helps debugging the TD chain */
		if (0) ehci_debug("\nmoving from %x to %x\n", cur, phys_to_virt(cur->next_qtd));
#ifdef MS_USB
		cur = (qtd_t *)PA2VA((u32)cur->next_qtd);
#else
		cur = (qtd_t *)phys_to_virt(cur->next_qtd);
#endif
	}
	return result;
}

static int ehci_set_async_schedule(ehci_t *ehcic, int enable)
{
#ifdef MS_USB
	ehci_debug("[EHCI] %s ehci %d async scheduler\n",
		enable ? "enable" : "disable", ehcic->port_index);
	/* Memory barrier to ensure that all memory accesses before we set the
	 * async schedule are complete. It was observed especially in the case of
	 * arm64, that netboot and usb stuff resulted in lots of errors possibly
	 * due to CPU reordering. Hence, enforcing strict CPU ordering.
	 */

	/* Set async schedule status. */
	if (enable)
		ehci_writel(ehcic->ehc_base, EHCI_REG_USBCMD,
			ehci_readl(ehcic->ehc_base, EHCI_REG_USBCMD) | HC_OP_ASYNC_SCHED_EN);
	else
		ehci_writel(ehcic->ehc_base, EHCI_REG_USBCMD,
			ehci_readl(ehcic->ehc_base, EHCI_REG_USBCMD) & ~HC_OP_ASYNC_SCHED_EN);
	/* Wait for the controller to accept async schedule status.
	 * This shouldn't take too long, but we should timeout nevertheless.
	 */
	enable = enable ? HC_OP_ASYNC_SCHED_STAT : 0;
	int timeout = 100000; /* time out after 100ms */
	while (((ehci_readl(ehcic->ehc_base, EHCI_REG_USBSTS) & HC_OP_ASYNC_SCHED_STAT) != enable)
			&& timeout--)
		udelay(1);
	if (timeout < 0) {
		ehci_error("ehci async schedule status change timed out.\n");
		return 1;
	}
	return 0;
#else
	/* Memory barrier to ensure that all memory accesses before we set the
	 * async schedule are complete. It was observed especially in the case of
	 * arm64, that netboot and usb stuff resulted in lots of errors possibly
	 * due to CPU reordering. Hence, enforcing strict CPU ordering.
	 */
	mb();

	/* Set async schedule status. */
	if (enable)
		ehcic->operation->usbcmd |= HC_OP_ASYNC_SCHED_EN;
	else
		ehcic->operation->usbcmd &= ~HC_OP_ASYNC_SCHED_EN;
	/* Wait for the controller to accept async schedule status.
	 * This shouldn't take too long, but we should timeout nevertheless.
	 */
	enable = enable ? HC_OP_ASYNC_SCHED_STAT : 0;
	int timeout = 100000; /* time out after 100ms */
	while (((ehcic->operation->usbsts & HC_OP_ASYNC_SCHED_STAT) != enable)
			&& timeout--)
		udelay(1);
	if (timeout < 0) {
		usb_debug("ehci async schedule status change timed out.\n");
		return 1;
	}
	return 0;
#endif
}

static int ehci_process_async_schedule(
		ehci_t *ehcic, ehci_qh_t *qhead, qtd_t *head)
{
	int result;

	/* make sure async schedule is disabled */
	if (ehci_set_async_schedule(ehcic, 0)) return -1;

	/* hook up QH */
#ifdef MS_USB
	ehci_writel(ehcic->ehc_base, EHCI_REG_ASYNCLISTADDR, VA2PA((u32)qhead));
#else
	ehcic->operation->asynclistaddr = virt_to_phys(qhead);
#endif

#ifdef MS_USB
	Chip_Flush_Memory();
#endif

	/* start async schedule */
	if (ehci_set_async_schedule(ehcic, 1)) return -1;

	/* wait for result */
	result = wait_for_tds(head);

	/* disable async schedule */
	ehci_set_async_schedule(ehcic, 0);

	return result;
}

static int ehci_bulk (endpoint_t *ep, int size, u8 *src, int finalize)
{
	int result = 0;
	u8 *end = src + size;
	int remaining = size;
	int endp = ep->endpoint & 0xf;
	int pid = (ep->direction == IN)?EHCI_IN:EHCI_OUT;

	int hubaddr = 0, hubport = 0;
	if (ep->dev->speed < 2) {
		/* we need a split transaction */
		if (closest_usb2_hub(ep->dev, &hubaddr, &hubport))
			return -1;
	}

#ifndef MS_USB
	if (!dma_coherent(src))
	{
		end = EHCI_INST(ep->dev->controller)->dma_buffer + size;
		if (size > DMA_SIZE) {
			ehci_error("EHCI bulk transfer too large for DMA buffer: %d\n", size);
			return -1;
		}
		if (pid == EHCI_OUT)
			memcpy(end - size, src, size);
	}
#endif
#ifdef MS_USB
	flush_cache(end - remaining, size);
#endif

#ifdef MS_USB
	ehci_qh_t *qh = (ehci_qh_t *) ehci_qh_alloc();
	qtd_t *head = (qtd_t *)ehci_qtd_alloc();
#else
	ehci_qh_t *qh = (ehci_qh_t *)dma_memalign(64, sizeof(ehci_qh_t));
	qtd_t *head = (qtd_t *)dma_memalign(64, sizeof(qtd_t));
#endif
	qtd_t *cur = head;
	if (!qh || !head)
		goto oom;
	while (1) {
#ifndef MS_USB
		memset((void *)cur, 0, sizeof(qtd_t));
#endif
		cur->token = QTD_ACTIVE |
			(pid << QTD_PID_SHIFT) |
			(0 << QTD_CERR_SHIFT);
		remaining -= fill_td(cur, end - remaining, remaining);

		cur->alt_next_qtd = QTD_TERMINATE;
		if (remaining <= 0) {
#ifdef MS_USB
			cur->next_qtd = 0 | QTD_TERMINATE;
#else
			cur->next_qtd = virt_to_phys(0) | QTD_TERMINATE;
#endif
			break;
		} else {
#ifdef MS_USB
			qtd_t *next = (qtd_t *)ehci_qtd_alloc();
#else
			qtd_t *next = (qtd_t *)dma_memalign(64, sizeof(qtd_t));
#endif
			if (!next)
				goto oom;
#ifdef MS_USB
			cur->next_qtd = VA2PA((u32)next);
#else
			cur->next_qtd = virt_to_phys(next);
#endif
			cur = next;
		}
	}

	/* create QH */
#ifndef MS_USB
	memset((void *)qh, 0, sizeof(ehci_qh_t));
#endif
#ifdef MS_USB
	qh->horiz_link_ptr = VA2PA((u32)qh) | QH_QH;
#else
	qh->horiz_link_ptr = virt_to_phys(qh) | QH_QH;
#endif
	qh->epchar = ep->dev->address |
		(endp << QH_EP_SHIFT) |
		(ep->dev->speed << QH_EPS_SHIFT) |
		(0 << QH_DTC_SHIFT) |
		(1 << QH_RECLAIM_HEAD_SHIFT) |
		(ep->maxpacketsize << QH_MPS_SHIFT) |
		(0 << QH_NAK_CNT_SHIFT);
	qh->epcaps = (3 << QH_PIPE_MULTIPLIER_SHIFT) |
		(hubport << QH_PORT_NUMBER_SHIFT) |
		(hubaddr << QH_HUB_ADDRESS_SHIFT);

#ifdef MS_USB
	qh->td.next_qtd = VA2PA((u32)head);
#else
	qh->td.next_qtd = virt_to_phys(head);
#endif
	qh->td.token |= (ep->toggle?QTD_TOGGLE_DATA1:0);
	head->token |= (ep->toggle?QTD_TOGGLE_DATA1:0);

	result = ehci_process_async_schedule(
			EHCI_INST(ep->dev->controller), qh, head);
	if (result >= 0) {
		result = size - result;
		if (pid == EHCI_IN && end != src + size)
			memcpy(src, end - size, result);
	}

	ep->toggle = (cur->token & QTD_TOGGLE_MASK) >> QTD_TOGGLE_SHIFT;

	free_qh_and_tds(qh, head);

	return result;

oom:
	ehci_error("Not enough DMA memory for EHCI control structures!\n");
	free_qh_and_tds(qh, head);
	return -1;
}


/* FIXME: Handle control transfers as 3 QHs, so the 2nd stage can be >0x4000 bytes */
static int ehci_control (usbdev_t *dev, direction_t dir, int drlen, void *setup,
			 int dalen, u8 *src)
{
	u8 *data = src;
	u8 *devreq = setup;
	int endp = 0; // this is control. always 0 (for now)
	u32 toggle = QTD_TOGGLE_DATA0;
	int mlen = dev->endpoints[0].maxpacketsize;
	int result = 0;

	int hubaddr = 0, hubport = 0, non_hs_ctrl_ep = 0;
	if (dev->speed < 2) {
		/* we need a split transaction */
		if (closest_usb2_hub(dev, &hubaddr, &hubport))
			return -1;
		non_hs_ctrl_ep = 1;
	}

#ifndef MS_USB
	if (!dma_coherent(setup))
#endif
	{
		devreq = EHCI_INST(dev->controller)->dma_buffer;
		memcpy(devreq, setup, drlen);
	}
#ifdef MS_USB
	if (dalen)
#else
	if (dalen > 0 && !dma_coherent(src))
#endif
	{
		data = EHCI_INST(dev->controller)->dma_buffer + drlen;
		if (drlen + dalen > DMA_SIZE) {
			ehci_error("EHCI control transfer too large for DMA buffer: %d\n", drlen + dalen);
			return -1;
		}
		if (dir == OUT)
			memcpy(data, src, dalen);
	}
#ifdef MS_USB
	flush_cache((unsigned long) EHCI_INST(dev->controller)->dma_buffer, drlen+dalen);
#endif

	/* create qTDs */
#ifdef MS_USB
	qtd_t *head = (qtd_t *)ehci_qtd_alloc();
	ehci_qh_t *qh = (ehci_qh_t *)ehci_qh_alloc();
#else
	qtd_t *head = (qtd_t *)dma_memalign(64, sizeof(qtd_t));
	ehci_qh_t *qh = (ehci_qh_t *)dma_memalign(64, sizeof(ehci_qh_t));
#endif
	qtd_t *cur = head;
#ifdef MS_USB
	if (!qh || !head) {
		if (head)
			ehci_qtd_free((void*)head);

		if (qh)
			ehci_qh_free((void*)qh);

		ehci_error("Not enough memory for EHCI qh/qtd!\n");
		return -1;
	}
#else
	if (!qh || !head)
		goto oom;
#endif
	memset((void *)cur, 0, sizeof(qtd_t));
	cur->token = QTD_ACTIVE |
		toggle |
		(EHCI_SETUP << QTD_PID_SHIFT) |
		(3 << QTD_CERR_SHIFT);
	if (fill_td(cur, devreq, drlen) != drlen) {
		usb_debug("ERROR: couldn't send the entire device request\n");
	}
#ifdef MS_USB
	qtd_t *next = (qtd_t *)ehci_qtd_alloc();
#else
	qtd_t *next = (qtd_t *)dma_memalign(64, sizeof(qtd_t));
#endif
#ifdef MS_USB
	cur->next_qtd = VA2PA((u32)next);
#else
	cur->next_qtd = virt_to_phys(next);
#endif
	cur->alt_next_qtd = QTD_TERMINATE;
	if (!next)
		goto oom;

	/* FIXME: We're limited to 16-20K (depending on alignment) for payload for now.
	 * Figure out, how toggle can be set sensibly in this scenario */
	if (dalen > 0) {
		toggle ^= QTD_TOGGLE_DATA1;
		cur = next;
		memset((void *)cur, 0, sizeof(qtd_t));
		cur->token = QTD_ACTIVE |
			toggle |
			(((dir == OUT)?EHCI_OUT:EHCI_IN) << QTD_PID_SHIFT) |
			(3 << QTD_CERR_SHIFT);
		if (fill_td(cur, data, dalen) != dalen) {
			ehci_error("ERROR: couldn't send the entire control payload\n");
		}
#ifdef MS_USB
		next = (qtd_t *)ehci_qtd_alloc();
#else
		next = (qtd_t *)dma_memalign(64, sizeof(qtd_t));
#endif
		if (!next)
			goto oom;
#ifdef MS_USB
		cur->next_qtd = VA2PA((u32)next);
#else
		cur->next_qtd = virt_to_phys(next);
#endif
		cur->alt_next_qtd = QTD_TERMINATE;
	}

	toggle = QTD_TOGGLE_DATA1;
	cur = next;
	memset((void *)cur, 0, sizeof(qtd_t));
	cur->token = QTD_ACTIVE |
		toggle |
		((dir == OUT)?EHCI_IN:EHCI_OUT) << QTD_PID_SHIFT |
		(0 << QTD_CERR_SHIFT);
	fill_td(cur, NULL, 0);
#ifdef MS_USB
	cur->next_qtd = 0 | QTD_TERMINATE;
#else
	cur->next_qtd = virt_to_phys(0) | QTD_TERMINATE;
#endif
	cur->alt_next_qtd = QTD_TERMINATE;

	/* create QH */
	memset((void *)qh, 0, sizeof(ehci_qh_t));
#ifdef MS_USB
	qh->horiz_link_ptr = VA2PA((u32)qh) | QH_QH;
#else
	qh->horiz_link_ptr = virt_to_phys(qh) | QH_QH;
#endif
	qh->epchar = dev->address |
		(endp << QH_EP_SHIFT) |
		(dev->speed << QH_EPS_SHIFT) |
		(1 << QH_DTC_SHIFT) | /* ctrl transfers are special: take toggle bit from TD */
		(1 << QH_RECLAIM_HEAD_SHIFT) |
		(mlen << QH_MPS_SHIFT) |
		(non_hs_ctrl_ep << QH_NON_HS_CTRL_EP_SHIFT) |
		(0 << QH_NAK_CNT_SHIFT);
	qh->epcaps = (3 << QH_PIPE_MULTIPLIER_SHIFT) |
		(hubport << QH_PORT_NUMBER_SHIFT) |
		(hubaddr << QH_HUB_ADDRESS_SHIFT);
#ifdef MS_USB
	qh->td.next_qtd = VA2PA((u32)head);
#else
	qh->td.next_qtd = virt_to_phys(head);
#endif

	result = ehci_process_async_schedule(
			EHCI_INST(dev->controller), qh, head);
	if (result >= 0) {
		result = dalen - result;
		if (dir == IN && data != src)
			memcpy(src, data, result);
	}

	free_qh_and_tds(qh, head);
	return result;

oom:
	ehci_error("Not enough DMA memory for EHCI control structures!\n");
	free_qh_and_tds(qh, head);
	return -1;
}

#ifndef MS_USB
typedef struct _intr_qtd_t intr_qtd_t;

struct _intr_qtd_t {
	volatile qtd_t	td;
	u8		*data;
	intr_qtd_t	*next;
};

typedef struct {
	volatile ehci_qh_t	qh;
	intr_qtd_t		*head;
	intr_qtd_t		*tail;
	intr_qtd_t		*spare;
	u8			*data;
	endpoint_t		*endp;
	int			reqsize;
} intr_queue_t;

static void fill_intr_queue_td(
		intr_queue_t *const intrq,
		intr_qtd_t *const intr_qtd,
		u8 *const data)
{
	const int pid = (intrq->endp->direction == IN) ? EHCI_IN
		: (intrq->endp->direction == OUT) ? EHCI_OUT
		: EHCI_SETUP;
	const int cerr = (intrq->endp->dev->speed < 2) ? 1 : 0;

	memset(intr_qtd, 0, sizeof(*intr_qtd));
	intr_qtd->td.next_qtd = QTD_TERMINATE;
	intr_qtd->td.alt_next_qtd = QTD_TERMINATE;
	intr_qtd->td.token = QTD_ACTIVE |
		(pid << QTD_PID_SHIFT) |
		(cerr << QTD_CERR_SHIFT) |
		((intrq->endp->toggle & 1) << QTD_TOGGLE_SHIFT);
	fill_td(&intr_qtd->td, data, intrq->reqsize);
	intr_qtd->data = data;
	intr_qtd->next = NULL;

	intrq->endp->toggle ^= 1;
}

static void ehci_destroy_intr_queue(endpoint_t *const, void *const);

static void *ehci_create_intr_queue(
		endpoint_t *const ep,
		const int reqsize,
		int reqcount,
		const int reqtiming)
{
	int i;

	if ((reqsize > (4 * 4096 + 1)) || /* the maximum for arbitrary aligned
					     data in five 4096 byte pages */
			(reqtiming > 1024))
		return NULL;
	if (reqcount < 2) /* we need at least 2:
			     one for processing, one for the hc to advance to */
		reqcount = 2;

	int hubaddr = 0, hubport = 0;
	if (ep->dev->speed < 2) {
		/* we need a split transaction */
		if (closest_usb2_hub(ep->dev, &hubaddr, &hubport))
			return NULL;
	}

	intr_queue_t *const intrq = (intr_queue_t *)dma_memalign(64,
		sizeof(intr_queue_t));
	/*
	 * reqcount data chunks
	 * plus one more spare, which we'll leave out of queue
	 */
	u8 *data = (u8 *)dma_malloc(reqsize * (reqcount + 1));
	if (!intrq || !data)
		fatal("Not enough memory to create USB interrupt queue.\n");
	intrq->data = data;
	intrq->endp = ep;
	intrq->reqsize = reqsize;

	/* create #reqcount transfer descriptors (qTDs) */
	intrq->head = (intr_qtd_t *)dma_memalign(64, sizeof(intr_qtd_t));
	intr_qtd_t *cur_td = intrq->head;
	for (i = 0; i < reqcount; ++i) {
		fill_intr_queue_td(intrq, cur_td, data);
		data += reqsize;
		if (i < reqcount - 1) {
			/* create one more qTD */
			intr_qtd_t *const next_td =
				(intr_qtd_t *)dma_memalign(64, sizeof(intr_qtd_t));
			cur_td->td.next_qtd = virt_to_phys(&next_td->td);
			cur_td->next = next_td;
			cur_td = next_td;
		}
	}
	intrq->tail = cur_td;

	/* create spare qTD */
	intrq->spare = (intr_qtd_t *)dma_memalign(64, sizeof(intr_qtd_t));
	intrq->spare->data = data;

	/* initialize QH */
	const int endp = ep->endpoint & 0xf;
	memset((void *)&intrq->qh, 0, sizeof(intrq->qh));
	intrq->qh.horiz_link_ptr = PS_TERMINATE;
	intrq->qh.epchar = ep->dev->address |
		(endp << QH_EP_SHIFT) |
		(ep->dev->speed << QH_EPS_SHIFT) |
		(1 << QH_DTC_SHIFT) |
		(0 << QH_RECLAIM_HEAD_SHIFT) |
		(ep->maxpacketsize << QH_MPS_SHIFT) |
		(0 << QH_NAK_CNT_SHIFT);
	intrq->qh.epcaps = (1 << QH_PIPE_MULTIPLIER_SHIFT) |
		(hubport << QH_PORT_NUMBER_SHIFT) |
		(hubaddr << QH_HUB_ADDRESS_SHIFT) |
		(0xfe << QH_UFRAME_CMASK_SHIFT) |
		1 /* uFrame S-mask */;
	intrq->qh.td.next_qtd = virt_to_phys(&intrq->head->td);

	/* insert QH into periodic schedule */
	int nothing_placed = 1;
	u32 *const ps = (u32 *)phys_to_virt(EHCI_INST(ep->dev->controller)
						->operation->periodiclistbase);
	const u32 dummy_ptr = virt_to_phys(EHCI_INST(
				ep->dev->controller)->dummy_qh) | PS_TYPE_QH;
	for (i = 0; i < 1024; i += reqtiming) {
		/* advance to the next free position */
		while ((i < 1024) && (ps[i] != dummy_ptr)) ++i;
		if (i < 1024) {
			ps[i] =	virt_to_phys(&intrq->qh) | PS_TYPE_QH;
			nothing_placed = 0;
		}
	}
	if (nothing_placed) {
		usb_debug("Error: Failed to place ehci interrupt queue head "
				"into periodic schedule: no space left\n");
		ehci_destroy_intr_queue(ep, intrq);
		return NULL;
	}

	return intrq;
}

static void ehci_destroy_intr_queue(endpoint_t *const ep, void *const queue)
{
	intr_queue_t *const intrq = (intr_queue_t *)queue;

	/* remove QH from periodic schedule */
	int i;
	u32 *const ps = (u32 *)phys_to_virt(EHCI_INST(
			ep->dev->controller)->operation->periodiclistbase);
	const u32 dummy_ptr = virt_to_phys(EHCI_INST(
				ep->dev->controller)->dummy_qh) | PS_TYPE_QH;
	for (i = 0; i < 1024; ++i) {
		if ((ps[i] & PS_PTR_MASK) == virt_to_phys(&intrq->qh))
			ps[i] = dummy_ptr;
	}

	/* wait 1ms for frame to end */
	mdelay(1);

	while (intrq->head) {
		/* disable qTD and destroy list */
		intrq->head->td.next_qtd = QTD_TERMINATE;
		intrq->head->td.token &= ~QTD_ACTIVE;

		/* save and advance head ptr */
		intr_qtd_t *const to_free = intrq->head;
		intrq->head = intrq->head->next;

		/* free current interrupt qTD */
		free(to_free);
	}
	free(intrq->spare);
	free(intrq->data);
	free(intrq);
}

static u8 *ehci_poll_intr_queue(void *const queue)
{
	intr_queue_t *const intrq = (intr_queue_t *)queue;

	u8 *ret = NULL;

	/* process if head qTD is inactive AND QH has been moved forward */
	if (!(intrq->head->td.token & QTD_ACTIVE)) {
		if (!(intrq->head->td.token & QTD_STATUS_MASK))
			ret = intrq->head->data;
		else
			usb_debug("ehci_poll_intr_queue: transfer failed, "
				"status == 0x%02x\n",
				intrq->head->td.token & QTD_STATUS_MASK);

		/* insert spare qTD at the end and advance our tail ptr */
		fill_intr_queue_td(intrq, intrq->spare, intrq->spare->data);
		intrq->tail->td.next_qtd = virt_to_phys(&intrq->spare->td);
		intrq->tail->next = intrq->spare;
		intrq->tail = intrq->tail->next;

		/* reuse executed qTD as spare one and advance our head ptr */
		intrq->spare = intrq->head;
		intrq->head = intrq->head->next;
	}
	/* reset queue if we fully processed it after underrun */
	else if ((intrq->qh.td.next_qtd & QTD_TERMINATE) &&
			/* to prevent race conditions:
			   not our head and not active */
			(intrq->qh.current_td_ptr !=
			 virt_to_phys(&intrq->head->td)) &&
			!(intrq->qh.td.token & QTD_ACTIVE)) {
		usb_debug("resetting underrun ehci interrupt queue.\n");
		intrq->qh.current_td_ptr = 0;
		memset((void *)&intrq->qh.td, 0, sizeof(intrq->qh.td));
		intrq->qh.td.next_qtd = virt_to_phys(&intrq->head->td);
	}
	return ret;
}
#endif

hci_t *
ehci_hcd_init (int ehci_index)
{
	int i;

	ehci_info("[EHCI] ehci %d init++\n", ehci_index);

	hci_t *controller = new_controller ();
	controller->instance = (void*)x_mem_calloc(1, sizeof (ehci_t));
	controller->type = EHCI;
	controller->start = ehci_start;
	controller->stop = ehci_stop;
	controller->reset = ehci_reset;
	controller->init = ehci_reinit;
	controller->shutdown = ehci_shutdown;
	controller->bulk = ehci_bulk;
	controller->control = ehci_control;
	controller->set_address = generic_set_address;
	controller->finish_device_config = NULL;
	controller->destroy_device = NULL;
#ifdef MS_USB
	controller->create_intr_queue = NULL;
	controller->destroy_intr_queue = NULL;
	controller->poll_intr_queue = NULL;
#else
	controller->create_intr_queue = ehci_create_intr_queue;
	controller->destroy_intr_queue = ehci_destroy_intr_queue;
	controller->poll_intr_queue = ehci_poll_intr_queue;
#endif
	init_device_entry (controller, 0);

#ifdef MS_USB
	ehci_info("[EHCI] controller: 0x%x\n", (u32) controller);
	ehci_hw_init(&ehci_hcds[ehci_index]);
#endif

#ifdef MS_USB
	EHCI_INST(controller)->port_index = ehci_index;
	EHCI_INST(controller)->ehc_base = ehci_hcds[ehci_index].ehc_base;
	EHCI_INST(controller)->utmi_base = ehci_hcds[ehci_index].utmi_base;
	EHCI_INST(controller)->usbc_base = ehci_hcds[ehci_index].usbc_base;
#else
	EHCI_INST(controller)->capabilities = (hc_cap_t*)phys_to_virt(physical_bar);
	EHCI_INST(controller)->operation = (hc_op_t *)(phys_to_virt(physical_bar) + EHCI_INST(controller)->capabilities->caplength);
#endif

#ifndef MS_USB
	/* Set the high address word (aka segment) if controller is 64-bit */
	if (EHCI_INST(controller)->capabilities->hccparams & 1)
		EHCI_INST(controller)->operation->ctrldssegment = 0;
#endif

#ifdef MS_USB
	controller->reset(controller);
#endif
	/* Enable operation of controller */
	controller->start(controller);

#ifndef MS_USB
	/* take over all ports. USB1 should be blind now */
	EHCI_INST(controller)->operation->configflag = 1;
#endif

	/* Initialize periodic frame list */
	/* 1024 32-bit pointers, 4kb aligned */
#ifdef MS_USB
	u32 *const periodic_list = period_list;
#else
	u32 *const periodic_list = (u32 *)dma_memalign(4096, 1024 * sizeof(u32));
	if (!periodic_list)
		ehci_error("[EHCI] Not enough memory creating EHCI periodic frame list.\n");
#endif

#ifdef MS_USB
	EHCI_INST(controller)->dma_buffer = (void*) x_mem_alloc(DMA_SIZE);
	ehci_debug("[EHCI] dma_buffer: 0x%x\n", (u32) EHCI_INST(controller)->dma_buffer);
	if (!EHCI_INST(controller)->dma_buffer)
		ehci_error("[EHCI] Not enough DMA memory for EHCI bounce buffer.\n");
#else
	if (dma_initialized()) {
		EHCI_INST(controller)->dma_buffer = (void*)dma_memalign(4096, DMA_SIZE);
		if (!EHCI_INST(controller)->dma_buffer)
			ehci_error("Not enough DMA memory for EHCI bounce buffer.\n");
	}
#endif
	/*
	 * Insert dummy QH in periodic frame list
	 * This helps with broken host controllers
	 * and doesn't violate the standard.
	 */
#ifdef MS_USB
	EHCI_INST(controller)->dummy_qh = (ehci_qh_t *)ehci_qh_alloc();
#else
	EHCI_INST(controller)->dummy_qh = (ehci_qh_t *)dma_memalign(64, sizeof(ehci_qh_t));
#endif
	memset((void *)EHCI_INST(controller)->dummy_qh, 0,
		sizeof(*EHCI_INST(controller)->dummy_qh));
	EHCI_INST(controller)->dummy_qh->horiz_link_ptr = QH_TERMINATE;
	EHCI_INST(controller)->dummy_qh->td.next_qtd = QH_TERMINATE;
	EHCI_INST(controller)->dummy_qh->td.alt_next_qtd = QH_TERMINATE;
#ifdef MS_USB
	for (i = 0; i < 1024; ++i)
		periodic_list[i] = VA2PA((u32)(EHCI_INST(controller)->dummy_qh))
				   | PS_TYPE_QH;
#else
	for (i = 0; i < 1024; ++i)
		periodic_list[i] = virt_to_phys(EHCI_INST(controller)->dummy_qh)
				   | PS_TYPE_QH;
#endif

	/* Make sure periodic schedule is disabled */
	ehci_set_periodic_schedule(EHCI_INST(controller), 0);
#ifdef MS_USB
	/* Set periodic frame list pointer */
	ehci_writel(EHCI_INST(controller)->ehc_base, EHCI_REG_PERIODICLISTBASE,
		VA2PA((u32)periodic_list));
#else
	/* Set periodic frame list pointer */
	EHCI_INST(controller)->operation->periodiclistbase =
		virt_to_phys(periodic_list);
#endif
	/* Enable use of periodic schedule */
	ehci_set_periodic_schedule(EHCI_INST(controller), 1);

	/* TODO lots of stuff missing */

	controller->devices[0]->controller = controller;
	controller->devices[0]->init = ehci_rh_init;
	controller->devices[0]->init (controller->devices[0]);

	ehci_info("[EHCI] ehci %d init--\n", ehci_index);
	return controller;
}

void ehci_init(void)
{
	ehci_info("[EHCI] ehci init++\n");

	miu0_bus_base_addr = MsOS_VA2PA(MIU0_BUS_BASE_ADDR);

#if defined(MIU1_BUS_BASE_ADDR)
	miu1_bus_base_addr = MsOS_VA2PA(MIU1_BUS_BASE_ADDR);
#endif

#if defined(MIU2_BUS_BASE_ADDR)
	miu2_bus_base_addr = MsOS_VA2PA(MIU2_BUS_BASE_ADDR);
#endif

	ehci_info("[EHCI] bus base miu0: 0x%x, miu1: 0x%x\n", miu0_bus_base_addr, miu1_bus_base_addr);

	ehci_qh_buf_init();
	ehci_qtd_buf_init();

#ifdef ENABLE_EHCI_0
	ehci_hcd_init(0);
#endif
#ifdef ENABLE_EHCI_1
	ehci_hcd_init(1);
#endif
#ifdef ENABLE_EHCI_2
	ehci_hcd_init(2);
#endif
#ifdef ENABLE_EHCI_3
	ehci_hcd_init(3);
#endif
#ifdef ENABLE_EHCI_4
	ehci_hcd_init(4);
#endif

	ehci_info("[EHCI] ehci init--\n");
}

#ifndef MS_USB
#if IS_ENABLED(CONFIG_LP_USB_PCI)
hci_t *
ehci_pci_init (pcidev_t addr)
{
	hci_t *controller;
	u32 reg_base;

	u32 pci_command = pci_read_config32(addr, PCI_COMMAND);
	pci_command = (pci_command | PCI_COMMAND_MEMORY) & ~PCI_COMMAND_IO ;
	pci_write_config32(addr, PCI_COMMAND, pci_command);

	reg_base = pci_read_config32 (addr, USBBASE);

	/* default value for frame length adjust */
	pci_write_config8(addr, FLADJ, FLADJ_framelength(60000));

	controller = ehci_init((unsigned long)reg_base);

	return controller;
}
#endif
#endif

