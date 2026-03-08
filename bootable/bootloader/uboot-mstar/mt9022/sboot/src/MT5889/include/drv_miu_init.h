/* SPDX-License-Identifier: (GPL-2.0-only OR BSD-3-Clause) */
/*
 * Copyright (c) 2020 MediaTek Inc.
 */

#ifndef _DRV_MIU_INIT_H_
#define _DRV_MIU_INIT_H_

#ifndef _BOARD_H_
#include "Board.h"
#endif

#ifndef _C_RIUBASE_H_
#include "c_riubase.h"
#endif

#define MIU_VER                         'M','I','U','_','M','7','3','2','2',' ','V','e','r',':','1','_','0','_','0'
#define REG_ADDR_BASE                   0x1f000000

#ifndef __ASSEMBLER__

#ifndef __DRV_RIU_H__
#include "drvRIU.h"
#endif

#if !defined(CONFIG_ENABLE_MIU_SCRIPT_AUTOGEN)
#if (ENABLE_MSTAR_TITANIA_BD_FPGA == 1) && defined(CONFIG_MSTAR_HAPS)
#ifndef _MIU_FPGA_MT5889_H_
#include "miu_inc.h"
#include "MIU_FPGA_MT5889.h"
#endif
#endif
#else
#include "drvRIU_c.h"
#include "miu_inc.h"
#include "MIU_MT5889.h"
#include "MIU_MT5889_SrcList.h"
#endif

#endif /* !__ASSEMBLER__ */

#endif /* _DRV_MIU_INIT_H_ */
