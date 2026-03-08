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
#include "Board.h"

//-------------------------------------------------------------------------------------------------
//  Define
//-------------------------------------------------------------------------------------------------
#define MIU_RIU_REG_BASE                   0x1F000000

#define CH0_RIU_DTOP                      0x1012
#define CH1_RIU_DTOP                      0x1006
#define CH2_RIU_DTOP                      0x1620
#define CH0_RIU_ARB                       0x1615
#define CH1_RIU_ARB                       0x1622
#define CH2_RIU_ARB                       0x1623
#define CH0_RIU_ARBB                      0x1520
#define CH1_RIU_ARBB                      0x1521
#define CH2_RIU_ARBB                      0x1522
#define CH0_RIU_ATOP                      0x110d
#define CH1_RIU_ATOP                      0x1616
#define CH2_RIU_ATOP                      0x1621
#define CH0_RIU_DTOP_E                    0x152b
#define CH1_RIU_DTOP_E                    0x152c
#define CH2_RIU_DTOP_E                    0x152d
#define CH0_RIU_ARB_F                     0x3106
#define CH1_RIU_ARB_F                     0x3107
#define CH2_RIU_ARB_F                     0x3108
#define CH0_RIU_ARB_E                     0x3102
#define CH1_RIU_ARB_E                     0x3103
#define CH2_RIU_ARB_E                     0x3104
#define CH0_RIU_ATOP_E                    0x1515
#define CH1_RIU_ATOP_E                    0x1516
#define CH2_RIU_ATOP_E                    0x1517

#define EFUSE_RIU_BANK                     0x0020
#define REG_ATOP_REGION                    0x2F
//#define DEBUG

#if defined(CONFIG_MTK_PACKAGE)
#define DQSM_TRAINING_EN
#define VREF_DQ_EN
#define MIU_ENABLE_AUTO_WRITE_PHASE
#define MIU_ENABLE_AUTO_READ_PHASE
//#define MIU_ENABLE_AUTO_READ_PHASE_WITH_MPR
#else
//#define DQSM_TRAINING_EN
#define VREF_DQ_EN
#define MIU_ENABLE_AUTO_WRITE_PHASE
#define MIU_ENABLE_AUTO_READ_PHASE
//#define MIU_ENABLE_AUTO_READ_PHASE_WITH_MPR
#endif

#define MIU_DQS_INFO_DQSM_ENABLE            (0x1 << 0)
#define MIU_DQS_INFO_VREF_ENABLE            (0x1 << 1)
#define MIU_DQS_INFO_WRITE_PHASE_ENABLE     (0x1 << 2)
#define MIU_DQS_INFO_READ_PHASE_ENABLE      (0x1 << 3)
#define MIU_DQS_INFO_READ_PHASE_MPR_ENABLE  (0x1 << 4)



typedef unsigned char   u8;
typedef unsigned int   u16;
typedef unsigned long  u32;

#define MHal_MIU_ReadReg16(u32bank, u32reg ) *( ( volatile u16* ) (MIU_RIU_REG_BASE + (u32bank)*0x100*2 + ((u32reg) << 1)) )
#define MHal_MIU_WritReg16(u32bank, u32reg, u16val ) *( ( volatile u16* ) (MIU_RIU_REG_BASE + (u32bank)*0x100*2 + ((u32reg) << 1))  ) = (u16val)

#define MHal_EFUSE_ReadReg16(u32reg) *(( volatile u16* ) (MIU_RIU_REG_BASE + EFUSE_RIU_BANK*0x100*2 + ((u32reg) << 1)))
#define MHal_EFUSE_WritReg16(u32reg, u16val) *(( volatile u16* ) (MIU_RIU_REG_BASE + EFUSE_RIU_BANK*0x100*2 + ((u32reg) << 1))) = (u16val)



//-------------------------------------------------------------------------------------------------
//  Prototypes
//-------------------------------------------------------------------------------------------------
void putn_ddr( u8 n );
void putk_ddr( char c );
void delayus_ddr(u32 us);
void BootRom_MiuDdr3Dqs(u8 u8MiuDev);
void single_cmd(u16 u16RegMiuDtop, u16 mrx, u8 CmdVal);
u16 VrefDQ_train_loop(u16 sub0_u16RegMiuDtop,
                      u16 sub1_u16RegMiuDtop,
                      u16 sub0_u16RegMiuDtopE,
                      u16 sub1_u16RegMiuDtopE,
                      u16 sub0_u16RegMiuArb,
                      u16 sub1_u16RegMiuArb,
                      u8 Indx,
                      u8 step,
                      u8 max);
void BootRom_MiuDdrTrim(void);
u8 CalculateDrvStength(u8 DrvStength, u8 DefDrv);
void MHal_MIU_WritReg16_sub01(u32 sub0_u32bank, u32 sub1_u32bank, u32 u32reg, u16 u16val);
void RX_DQ_ph_update(u16 u16RegMiuAtop, u16 u16RegMiuAtop_E);
void RX_DQ_ph_update_swap(u16 u16RegMiuAtop, u16 u16RegMiuAtop_E);
void RX_DQ_ph_update_DDR4(u16 u16RegMiuAtop, u16 u16RegMiuAtop_E);
void RX_DQ_ph_update_swap_DDR4(u16 u16RegMiuAtop, u16 u16RegMiuAtop_E);
void RX_DQSM_ph_update(u16 u16RegMiuDtop, u16 u16RegMiuDtopE, u16 u16RegMiuAtop, u16 u16RegMiuAtop_E, u16 sub0_u16RegMiuArb, u16 sub1_u16RegMiuArb);
void RX_DQSM_ph_update_swap(u16 u16RegMiuDtop, u16 u16RegMiuDtopE, u16 u16RegMiuAtop, u16 u16RegMiuAtop_E, u16 sub0_u16RegMiuArb, u16 sub1_u16RegMiuArb);
void RX_DQSM_ph_update_DDR4(u16 u16RegMiuDtop, u16 u16RegMiuDtopE, u16 u16RegMiuAtop, u16 u16RegMiuAtop_E, u16 sub0_u16RegMiuArb, u16 sub1_u16RegMiuArb);
void RX_DQSM_ph_update_DDR4_swap(u16 u16RegMiuDtop, u16 u16RegMiuDtopE, u16 u16RegMiuAtop, u16 u16RegMiuAtop_E, u16 sub0_u16RegMiuArb, u16 sub1_u16RegMiuArb);
void MIU_Phase_test_TX_DQ_ph_store(u16 *u16MIU_TX_DQSM_PHASE_CH, u16 u16RegMiuAtop_E, u8 u8MaxIdx, u16 u16Offset);
void MIU_Phase_test_TX_DQ_ph_check(u16 *u16MIU_TX_DQSM_PHASE_CH, u16 u16RegMiuAtop_E, u8 u8MaxIdx, u16 u16Offset);
void BootRom_MiuSetDqsInfo(u16 mode);
//-------------------------------------------------------------------------------------------------
//  Local variables
//-------------------------------------------------------------------------------------------------
const u32 VREF_VAL[10] = {0x04, 0x08, 0x0c, 0x10, 0x14,
                          0x18, 0x1c, 0x20, 0x24, 0x28};

//-------------------------------------------------------------------------------------------------
//  Functions
//-------------------------------------------------------------------------------------------------
//-------------------------------------------------------------------------------------------------
void putn_ddr(u8 n)
{
    char c = '0' + n;

    *(volatile unsigned int*)(0x1F201300) = c;
}
//-------------------------------------------------------------------------------------------------
void putk_ddr(char c)
{
   *(volatile unsigned int*)(0x1F201300) = c;
}

void MHal_MIU_WritReg16_sub01(u32 sub0_u32bank, u32 sub1_u32bank, u32 u32reg, u16 u16val)
{
	MHal_MIU_WritReg16(sub0_u32bank, u32reg, u16val);
	MHal_MIU_WritReg16(sub1_u32bank, u32reg, u16val);
}
//
void MHal_MIU_WritReg16_tx_dq_offset_patch(u32 u32bank, u32 u32reg, u16 DQ0_sub_value, u16 DQ1_sub_value)
{

	/// For DQ - n function (20180302 by yung.chang)
  u16 R_TX_DQ_ph     = 0;
  u16 R_TX_DQ_ph_L   = 0;
  u16 R_TX_DQ_ph_H   = 0;
  u16 R_TX_DQ_ph_DQ0 = 0;
  u16 R_TX_DQ_ph_DQ1 = 0;
  u16 R_TX_DQ_ph_new = 0;

	R_TX_DQ_ph = MHal_MIU_ReadReg16(u32bank, u32reg);

	R_TX_DQ_ph_DQ0 =  R_TX_DQ_ph & 0x003f;
	R_TX_DQ_ph_DQ1 = (R_TX_DQ_ph & 0x3f00) >> 8 ;

	//For bit [7:0]
	if(((R_TX_DQ_ph_DQ0) & 0x1f) >= DQ0_sub_value) {
    R_TX_DQ_ph_L = R_TX_DQ_ph_DQ0 - DQ0_sub_value;
  }
 	else  {
    R_TX_DQ_ph_L = (R_TX_DQ_ph_DQ0 + 17) - DQ0_sub_value - 0x20;
  }

  //For bit [15:8]
	if(((R_TX_DQ_ph_DQ1) & 0x1f) >= DQ1_sub_value) {
    R_TX_DQ_ph_H = R_TX_DQ_ph_DQ1 - DQ1_sub_value;
  }
 	else  {
    R_TX_DQ_ph_H = (R_TX_DQ_ph_DQ1 + 17) - DQ1_sub_value - 0x20;
  }

  R_TX_DQ_ph_new = (R_TX_DQ_ph_H << 8) + R_TX_DQ_ph_L;

  MHal_MIU_WritReg16(u32bank, u32reg, R_TX_DQ_ph_new);

}

//-------------------------------------------------------------------------------------------------
void single_cmd(u16 u16RegMiuDtop_E, u16 mrx, u8 CmdVal)
{
	// For Fast Command Mode
    MHal_MIU_WritReg16(u16RegMiuDtop_E, 0x1c, mrx);
    MHal_MIU_WritReg16(u16RegMiuDtop_E, 0x1e, (CmdVal & 0x000f));   //[3:0] : reg_single_cmd
}

//####################################################################################
//
//Store MIU TX DQ phase procedure
//
//####################################################################################
void MIU_Phase_test_TX_DQ_ph_store(u16 *u16MIU_TX_DQSM_PHASE_CH, u16 u16RegMiuAtop_E, u8 u8MaxIdx, u16 u16Offset) {

    u16 u16Temp = 0;

    for(u8 u8Idx=0; u8Idx<u8MaxIdx;u8Idx++){
        u16MIU_TX_DQSM_PHASE_CH[u8Idx] = MHal_MIU_ReadReg16(u16RegMiuAtop_E, u16Offset+u8Idx*2);
    }
}

//####################################################################################
//
//Check MIU TX DQ phase procedure
//
//####################################################################################
void MIU_Phase_test_TX_DQ_ph_check(u16 *u16MIU_TX_DQSM_PHASE_CH, u16 u16RegMiuAtop_E, u8 u8MaxIdx, u16 u16Offset) {

    u16 u16MaxDiffValue = 0;
    u16 u16CurDiffValue = 0;
    u16 u16StoreTemp = 0;
    u16 u16RegTemp = 0;

    u16MaxDiffValue = MHal_MIU_ReadReg16(CH0_RIU_ATOP, 0xF4);

    for(u8 u8Idx=0; u8Idx<u8MaxIdx;u8Idx++){

        //Check Low byte (ex: 0x20, 0x22...0x3E)
        u16RegTemp   = MHal_MIU_ReadReg16(u16RegMiuAtop_E, u16Offset+u8Idx*2) & 0xFF;
        u16StoreTemp = u16MIU_TX_DQSM_PHASE_CH[u8Idx] & 0xFF;

        if(u16StoreTemp != 0x1F) // default = 0x1F bypass check
        {
            if(u16RegTemp > u16StoreTemp)
                u16CurDiffValue = u16RegTemp - u16StoreTemp;
            else
                u16CurDiffValue = u16StoreTemp - u16RegTemp;

            if(u16CurDiffValue > u16MaxDiffValue){
                u16MaxDiffValue = u16CurDiffValue;
            }
        }

        //Check High byte (ex: 0x21, 0x23...0x3F)
        u16RegTemp   = (MHal_MIU_ReadReg16(u16RegMiuAtop_E, u16Offset+u8Idx*2) & 0xFF00) >> 8;
        u16StoreTemp = (u16MIU_TX_DQSM_PHASE_CH[u8Idx] & 0xFF00) >> 8;

        if(u16StoreTemp != 0x1F)  // default = 0x1F bypass check
        {
            if(u16RegTemp > u16StoreTemp)
                u16CurDiffValue = u16RegTemp - u16StoreTemp;
            else
                u16CurDiffValue = u16StoreTemp - u16RegTemp;

            if(u16CurDiffValue > u16MaxDiffValue){
                u16MaxDiffValue = u16CurDiffValue;
            }
        }
    }

    // 0x110D_0x7A = max dif value
    MHal_MIU_WritReg16(CH0_RIU_ATOP, 0xF4, u16MaxDiffValue);
}

//-------------------------------------------------------------------------------------------------
//####################################################################################
//
//VrefDQ training loop procedure
//
//####################################################################################
u16 VrefDQ_train_loop(u16 sub0_u16RegMiuDtop,
                      u16 sub1_u16RegMiuDtop,
                      u16 sub0_u16RegMiuDtopE,
                      u16 sub1_u16RegMiuDtopE,
                      u16 sub0_u16RegMiuArb,
                      u16 sub1_u16RegMiuArb,
                      u8 Indx,
                      u8 step,
                      u8 max) {
    u16 loop;

    u16 sub0_u16temp1=0;
    u16 sub0_u16temp2=0;
    u16 sub0_u16data[3]={0,0,0};

    u16 sub1_u16temp1=0;
    u16 sub1_u16temp2=0;
    u16 sub1_u16data[3]={0,0,0};

    u8  sub0_u8temp=0;
    u8  sub0_u8temp1=0;
    u8  sub0_u8temp2=0;

    u8  sub1_u8temp=0;
    u8  sub1_u8temp1=0;
    u8  sub1_u8temp2=0;

    u16 return_value = 0;

    u8 loop_cnt=0;

    MHal_MIU_WritReg16_sub01(sub0_u16RegMiuArb, sub1_u16RegMiuArb, 0x7c, 0xf004); //SWITCH dpat deb_out = min. margin * 64 + all dq pass windows


    for (loop=Indx; loop<((max*step)+Indx); loop=loop+step)
    {
        if (loop >= 10)
        {
            break;
        }
        MHal_MIU_WritReg16_sub01(CH0_RIU_DTOP_E,CH1_RIU_DTOP_E, 0x14, 0x0001);       //[0] : reg_auto_ref_off = 1

        //Enable & Change DQ Vref


        //Set MRx[6:0] = Choose VrefDQ value & Range
          single_cmd(CH1_RIU_DTOP_E,(MHal_MIU_ReadReg16(sub1_u16RegMiuDtopE, 0x6c) & ~0x00ff) | VREF_VAL[loop] | 0x80, 0x00); // (Enable VrefDQ training)
          delayus_ddr(1); //wait 150ns for tVREFDQE
        //Set MRx[6:0] = Choose VrefDQ value & Range
          single_cmd(CH0_RIU_DTOP_E,(MHal_MIU_ReadReg16(sub0_u16RegMiuDtopE, 0x6c) & ~0x00ff) | VREF_VAL[loop] | 0x80, 0x00); // (Enable VrefDQ training)
          delayus_ddr(1); //wait 150ns for tVREFDQE

          single_cmd(CH1_RIU_DTOP_E,(MHal_MIU_ReadReg16(sub1_u16RegMiuDtopE, 0x6c) & ~0x00ff) | VREF_VAL[loop] | 0x80, 0x00); // (Enable VrefDQ training)
          single_cmd(CH0_RIU_DTOP_E,(MHal_MIU_ReadReg16(sub0_u16RegMiuDtopE, 0x6c) & ~0x00ff) | VREF_VAL[loop] | 0x80, 0x00); // (Enable VrefDQ training)
          delayus_ddr(1); //wait 150ns for tVREFDQE

        //Enter DQ Vref training Mode.
        MHal_MIU_WritReg16_sub01(CH0_RIU_DTOP_E, CH1_RIU_DTOP_E, 0x14, 0x0000);       //[0] : reg_auto_ref_off = 0

        MHal_MIU_WritReg16_sub01(sub0_u16RegMiuArb  , sub1_u16RegMiuArb  , 0x78, 0x0004);
        MHal_MIU_WritReg16_sub01(sub0_u16RegMiuArb  , sub1_u16RegMiuArb  , 0x78, 0x0000);                                                //dpat_rst

        // Enable TX DQ deskew scan (by DPAT engine)
        MHal_MIU_WritReg16_sub01(sub0_u16RegMiuArb  , sub1_u16RegMiuArb  , 0x76, 0x0002);
        MHal_MIU_WritReg16_sub01(sub0_u16RegMiuArb  , sub1_u16RegMiuArb  , 0x78, 0x0013);

        delayus_ddr(1);
        while((MHal_MIU_ReadReg16(sub0_u16RegMiuArb, 0x78) & 0x8000) == 0x0);

       //#if !defined(CONFIG_UMA) && !defined(CONFIG_MIU1_DRAM_NONE)
       // while((MHal_MIU_ReadReg16(sub1_u16RegMiuArb, 0x78) & 0x8000) == 0x0);
       //#endif

        //MHal_MIU_WritReg16(MIU0_RIU_ARB, 0x7c, 0xf004); //SWITCH dpat deb_out = min. margin * 64 + all dq pass windows
        delayus_ddr(1);

        //---- For sub0 Min. Margin normaize ------------------------------------------
        sub0_u16data[2]=sub0_u16data[1];
        sub0_u16data[1]=sub0_u16data[0];
        sub0_u16data[0]=MHal_MIU_ReadReg16(sub0_u16RegMiuArb, 0x7e);
        sub0_u16temp1 = sub0_u16data[0] + (sub0_u16data[1] << 2) + sub0_u16data[2];
        if (sub0_u16temp1 >= sub0_u16temp2) {
            sub0_u16temp2=sub0_u16temp1;
            sub0_u8temp1=loop-1;
        }
        #ifdef DEBUG
          MHal_MIU_WritReg16(sub0_u16RegMiuDtop, (0x60 + (loop_cnt<<1) ), (sub0_u16data[0]) );
        #endif

        //-----------------------------------------------------------------------------

       //#if !defined(CONFIG_MIU1_DRAM_NONE)
        //---- For sub0 Min. Margin normaize ------------------------------------------
        sub1_u16data[2]=sub1_u16data[1];
        sub1_u16data[1]=sub1_u16data[0];
        sub1_u16data[0]=MHal_MIU_ReadReg16(sub1_u16RegMiuArb, 0x7e);
        sub1_u16temp1 = sub1_u16data[0] + (sub1_u16data[1] << 2) + sub1_u16data[2];
        if (sub1_u16temp1 >= sub1_u16temp2) {
            sub1_u16temp2=sub1_u16temp1;
            sub1_u8temp1=loop-1;
        }
        #ifdef DEBUG
          MHal_MIU_WritReg16(sub1_u16RegMiuDtop, (0x60 + (loop_cnt<<1) ), (sub1_u16data[0]) );
        #endif

        //-----------------------------------------------------------------------------
       //#endif

       loop_cnt++;
    }
    //u8temp = ((u8temp1 + u8temp2 + 1) >> 1);
    return_value = sub0_u8temp1 + ((sub1_u8temp1 << 8) & 0xff00) ;
    return return_value;
}

//####################################################################################
//
//TX DQ phase update
//
//####################################################################################
void TX_DQ_ph_update (u16 u16RegMiuDtop, u16 u16RegMiuDtopE, u16 u16RegMiuAtop, u16 u16RegMiuAtop_E) {

    u16 u16RegVal0,u16RegVal1,u16RegVal2;


	// wriu -w 0x110dc0  0x0004
    MHal_MIU_WritReg16(u16RegMiuAtop, 0xc0, 0x0004);
    delayus_ddr(1);


	// rriu -c 0x110dc2 2 //reg_rdata
    u16RegVal0 = MHal_MIU_ReadReg16(u16RegMiuAtop, 0xc2);
	// wriu -w 0x151520  0xreg_rdata
    MHal_MIU_WritReg16(u16RegMiuAtop_E, 0x20, u16RegVal0);
	// rriu -c 0x110dc4 2 //reg_rdata
    u16RegVal0 = MHal_MIU_ReadReg16(u16RegMiuAtop, 0xc4);
	// wriu -w 0x151522  0xreg_rdata
    MHal_MIU_WritReg16(u16RegMiuAtop_E, 0x22, u16RegVal0);
	// rriu -c 0x110dc6 2 //reg_rdata
    u16RegVal0 = MHal_MIU_ReadReg16(u16RegMiuAtop, 0xc6);
	// wriu -w 0x151524  0xreg_rdata
    MHal_MIU_WritReg16(u16RegMiuAtop_E, 0x24, u16RegVal0);
	// rriu -c 0x110dc8 2 //reg_rdata
    u16RegVal0 = MHal_MIU_ReadReg16(u16RegMiuAtop, 0xc8);
	// wriu -w 0x151526  0xreg_rdata
    MHal_MIU_WritReg16(u16RegMiuAtop_E, 0x26, u16RegVal0);



	u16RegVal1 = MHal_MIU_ReadReg16(CH0_RIU_DTOP_E, 0x20) & 0x0003;
	u16RegVal2 = MHal_MIU_ReadReg16(CH1_RIU_DTOP_E, 0x20) & 0x0003;

	// wriu -w 0x110dc0  0x0005
    MHal_MIU_WritReg16(u16RegMiuAtop, 0xc0, 0x0005);
    delayus_ddr(1);

	// rriu -c 0x110dc2 2 //reg_rdata
    u16RegVal0 = MHal_MIU_ReadReg16(u16RegMiuAtop, 0xc2);
	// wriu -w 0x151528  0xreg_rdata
	if(u16RegVal1 == 0x0003  &&  u16RegVal2== 0x0003 )
		MHal_MIU_WritReg16(u16RegMiuAtop_E, 0x28, u16RegVal0-0x0101);		//leo test for miu1 LWHB
	else
		MHal_MIU_WritReg16(u16RegMiuAtop_E, 0x28, u16RegVal0);		//leo test for miu1 LWHB
	// rriu -c 0x110dc4 2 //reg_rdata
    u16RegVal0 = MHal_MIU_ReadReg16(u16RegMiuAtop, 0xc4);
	// wriu -w 0x15152a  0xreg_rdata
	if(u16RegVal1 == 0x0003  &&  u16RegVal2== 0x0003 )
		MHal_MIU_WritReg16(u16RegMiuAtop_E, 0x2a, u16RegVal0-0x0101);		//leo test for miu1 LWHB
	else
		MHal_MIU_WritReg16(u16RegMiuAtop_E, 0x2a, u16RegVal0);		//leo test for miu1 LWHB
	// rriu -c 0x110dc6 2 //reg_rdata
    u16RegVal0 = MHal_MIU_ReadReg16(u16RegMiuAtop, 0xc6);
	// wriu -w 0x15152c  0xreg_rdata
	if(u16RegVal1 == 0x0003  &&  u16RegVal2== 0x0003 )
		MHal_MIU_WritReg16(u16RegMiuAtop_E, 0x2c, u16RegVal0-0x0101);		//leo test for miu1 LWHB
	else
		MHal_MIU_WritReg16(u16RegMiuAtop_E, 0x2c, u16RegVal0);		//leo test for miu1 LWHB
	// rriu -c 0x110dc8 2 //reg_rdata
    u16RegVal0 = MHal_MIU_ReadReg16(u16RegMiuAtop, 0xc8);
	// wriu -w 0x15152e  0xreg_rdata
	if(u16RegVal1 == 0x0003  &&  u16RegVal2== 0x0003 )
		MHal_MIU_WritReg16(u16RegMiuAtop_E, 0x2e, u16RegVal0-0x0101);		//leo test for miu1 LWHB
	else
		MHal_MIU_WritReg16(u16RegMiuAtop_E, 0x2e, u16RegVal0);		//leo test for miu1 LWHB

if( ! ((MHal_MIU_ReadReg16(u16RegMiuDtopE, 0x20) & 0x030f) == 0x0004)  ) //if not DDR4 & only 1 word
{
	// wriu -w 0x110dc0  0x0006
    MHal_MIU_WritReg16(u16RegMiuAtop, 0xc0, 0x0006);
    delayus_ddr(1);
	// rriu -c 0x110dc2 2 //reg_rdata
    u16RegVal0 = MHal_MIU_ReadReg16(u16RegMiuAtop, 0xc2);
	// wriu -w 0x151530  0xreg_rdata
    MHal_MIU_WritReg16(u16RegMiuAtop_E, 0x30, u16RegVal0);
	// rriu -c 0x110dc4 2 //reg_rdata
    u16RegVal0 = MHal_MIU_ReadReg16(u16RegMiuAtop, 0xc4);
	// wriu -w 0x151532  0xreg_rdata
    MHal_MIU_WritReg16(u16RegMiuAtop_E, 0x32, u16RegVal0);
	// rriu -c 0x110dc6 2 //reg_rdata
    u16RegVal0 = MHal_MIU_ReadReg16(u16RegMiuAtop, 0xc6);
	// wriu -w 0x151534  0xreg_rdata
    MHal_MIU_WritReg16(u16RegMiuAtop_E, 0x34, u16RegVal0);
	// rriu -c 0x110dc8 2 //reg_rdata
    u16RegVal0 = MHal_MIU_ReadReg16(u16RegMiuAtop, 0xc8);
	// wriu -w 0x151536  0xreg_rdata
    MHal_MIU_WritReg16(u16RegMiuAtop_E, 0x36, u16RegVal0);

	// wriu -w 0x110dc0  0x0007
    MHal_MIU_WritReg16(u16RegMiuAtop, 0xc0, 0x0007);
    delayus_ddr(1);
	// rriu -c 0x110dc2 2 //reg_rdata
    u16RegVal0 = MHal_MIU_ReadReg16(u16RegMiuAtop, 0xc2);
	// wriu -w 0x151538  0xreg_rdata
    MHal_MIU_WritReg16(u16RegMiuAtop_E, 0x38, u16RegVal0);
	// rriu -c 0x110dc4 2 //reg_rdata
    u16RegVal0 = MHal_MIU_ReadReg16(u16RegMiuAtop, 0xc4);
	// wriu -w 0x15153a  0xreg_rdata
    MHal_MIU_WritReg16(u16RegMiuAtop_E, 0x3a, u16RegVal0);
	// rriu -c 0x110dc6 2 //reg_rdata
    u16RegVal0 = MHal_MIU_ReadReg16(u16RegMiuAtop, 0xc6);
	// wriu -w 0x15153c  0xreg_rdata
    MHal_MIU_WritReg16(u16RegMiuAtop_E, 0x3c, u16RegVal0);
	// rriu -c 0x110dc8 2 //reg_rdata
    u16RegVal0 = MHal_MIU_ReadReg16(u16RegMiuAtop, 0xc8);
	// wriu -w 0x15153e  0xreg_rdata
    MHal_MIU_WritReg16(u16RegMiuAtop_E, 0x3e, u16RegVal0);
}
}

void TX_DQ_ph_update_for_CHN (u16 u16RegMiuDtop, u16 u16RegMiuDtopE, u16 u16RegMiuAtop, u16 u16RegMiuAtop_E) {

    u16 u16RegVal0,u16RegVal1,u16RegVal2;
		u16 CLKPH_DQ0;
		u16 CLKPH_DQ1;
		u16 CLKPH_DQ2;
		u16 CLKPH_DQ3;
		u16 CLKPH_DQ4;
		u16 CLKPH_DQ5;
		u16 CLKPH_DQ6;
		u16 CLKPH_DQ7;
		u16 CLKPH_DQ8;
		u16 CLKPH_DQ9;
		u16 CLKPH_DQ10;
		u16 CLKPH_DQ11;
		u16 CLKPH_DQ12;
		u16 CLKPH_DQ13;
		u16 CLKPH_DQ14;
		u16 CLKPH_DQ15;		

	// wriu -w 0x110dc0  0x0004
    MHal_MIU_WritReg16(u16RegMiuAtop, 0xc0, 0x0004);
    delayus_ddr(1);


	// rriu -c 0x110dc2 2 //reg_rdata
    u16RegVal0 = MHal_MIU_ReadReg16(u16RegMiuAtop, 0xc2);
	// wriu -w 0x151520  0xreg_rdata
		CLKPH_DQ0 = u16RegVal0 & 0x00ff;
		CLKPH_DQ1 = (u16RegVal0 & 0xff00) >> 8;

	// rriu -c 0x110dc4 2 //reg_rdata
    u16RegVal0 = MHal_MIU_ReadReg16(u16RegMiuAtop, 0xc4);
	// wriu -w 0x151522  0xreg_rdata
		CLKPH_DQ2 = u16RegVal0 & 0x00ff;
		CLKPH_DQ3 = (u16RegVal0 & 0xff00) >> 8;

	// rriu -c 0x110dc6 2 //reg_rdata
    u16RegVal0 = MHal_MIU_ReadReg16(u16RegMiuAtop, 0xc6);
	// wriu -w 0x151524  0xreg_rdata
		CLKPH_DQ4 = u16RegVal0 & 0x00ff;
		CLKPH_DQ5 = (u16RegVal0 & 0xff00) >> 8;

	// rriu -c 0x110dc8 2 //reg_rdata
    u16RegVal0 = MHal_MIU_ReadReg16(u16RegMiuAtop, 0xc8);
	// wriu -w 0x151526  0xreg_rdata
		CLKPH_DQ6 = u16RegVal0 & 0x00ff;
		CLKPH_DQ7 = (u16RegVal0 & 0xff00) >> 8;

		if (CLKPH_DQ0 == 0x11) CLKPH_DQ0 = 0x20;
 		else                   CLKPH_DQ0 = CLKPH_DQ0 + 0x01;
 		
 		if (CLKPH_DQ1 == 0x11) CLKPH_DQ1 = 0x20;
 		else                   CLKPH_DQ1 = CLKPH_DQ1 + 0x01;
 			
 		if (CLKPH_DQ2 == 0x11) CLKPH_DQ2 = 0x20;
 		else                   CLKPH_DQ2 = CLKPH_DQ2 + 0x01;
 		
 		if (CLKPH_DQ3 == 0x11) CLKPH_DQ3 = 0x20;
 		else                   CLKPH_DQ3 = CLKPH_DQ3 + 0x01;
 			
		if (CLKPH_DQ4 == 0x11) CLKPH_DQ4 = 0x20;
 		else                   CLKPH_DQ4 = CLKPH_DQ4 + 0x01;
 		
 		if (CLKPH_DQ5 == 0x11) CLKPH_DQ5 = 0x20;
 		else                   CLKPH_DQ5 = CLKPH_DQ5 + 0x01;
 			
 		if (CLKPH_DQ6 == 0x11) CLKPH_DQ6 = 0x20;
 		else                   CLKPH_DQ6 = CLKPH_DQ6 + 0x01;
 		
 		if (CLKPH_DQ7 == 0x11) CLKPH_DQ7 = 0x20;
 		else                   CLKPH_DQ7 = CLKPH_DQ7 + 0x01; 			

    MHal_MIU_WritReg16(u16RegMiuAtop_E, 0x20, (CLKPH_DQ1 << 8 ) | CLKPH_DQ0);
    MHal_MIU_WritReg16(u16RegMiuAtop_E, 0x22, (CLKPH_DQ3 << 8 ) | CLKPH_DQ2);
    MHal_MIU_WritReg16(u16RegMiuAtop_E, 0x24, (CLKPH_DQ5 << 8 ) | CLKPH_DQ4);
    MHal_MIU_WritReg16(u16RegMiuAtop_E, 0x26, (CLKPH_DQ7 << 8 ) | CLKPH_DQ6);

	// wriu -w 0x110dc0  0x0005
    MHal_MIU_WritReg16(u16RegMiuAtop, 0xc0, 0x0005);
    delayus_ddr(1);

	// rriu -c 0x110dc2 2 //reg_rdata
    u16RegVal0 = MHal_MIU_ReadReg16(u16RegMiuAtop, 0xc2);
		CLKPH_DQ8 = u16RegVal0 & 0x00ff;        
		CLKPH_DQ9 = (u16RegVal0 & 0xff00) >> 8; 
	
	// rriu -c 0x110dc4 2 //reg_rdata
    u16RegVal0 = MHal_MIU_ReadReg16(u16RegMiuAtop, 0xc4);
	// wriu -w 0x15152a  0xreg_rdata
		CLKPH_DQ10 = u16RegVal0 & 0x00ff;        
		CLKPH_DQ11 = (u16RegVal0 & 0xff00) >> 8; 
	
	// rriu -c 0x110dc6 2 //reg_rdata
    u16RegVal0 = MHal_MIU_ReadReg16(u16RegMiuAtop, 0xc6);
	// wriu -w 0x15152c  0xreg_rdata
		CLKPH_DQ12 = u16RegVal0 & 0x00ff;        
		CLKPH_DQ13 = (u16RegVal0 & 0xff00) >> 8; 
	
	
	// rriu -c 0x110dc8 2 //reg_rdata
    u16RegVal0 = MHal_MIU_ReadReg16(u16RegMiuAtop, 0xc8);
	// wriu -w 0x15152e  0xreg_rdata
		CLKPH_DQ14 = u16RegVal0 & 0x00ff;        
		CLKPH_DQ15 = (u16RegVal0 & 0xff00) >> 8; 
	

		if (CLKPH_DQ8 == 0x11) CLKPH_DQ8 = 0x20;
 		else                   CLKPH_DQ8 = CLKPH_DQ8 + 0x01;

		if (CLKPH_DQ9 == 0x11) CLKPH_DQ9 = 0x20;
 		else                   CLKPH_DQ9 = CLKPH_DQ9 + 0x01;

		if (CLKPH_DQ10 == 0x11) CLKPH_DQ10 = 0x20;
 		else                   CLKPH_DQ10 = CLKPH_DQ10 + 0x01;

		if (CLKPH_DQ11 == 0x11) CLKPH_DQ11 = 0x20;
 		else                   CLKPH_DQ11 = CLKPH_DQ11 + 0x01;

		if (CLKPH_DQ0 == 0x11) CLKPH_DQ0 = 0x20;
 		else                   CLKPH_DQ0 = CLKPH_DQ0 + 0x01;

		if (CLKPH_DQ13 == 0x11) CLKPH_DQ13 = 0x20;
 		else                   CLKPH_DQ13 = CLKPH_DQ13 + 0x01;

		if (CLKPH_DQ14 == 0x11) CLKPH_DQ14 = 0x20;
 		else                   CLKPH_DQ14 = CLKPH_DQ14 + 0x01;

		if (CLKPH_DQ15 == 0x11) CLKPH_DQ15 = 0x20;
 		else                   CLKPH_DQ15 = CLKPH_DQ15 + 0x01;
 				 				 				 				 				 				 				

    MHal_MIU_WritReg16(u16RegMiuAtop_E, 0x28, (CLKPH_DQ9 << 8 ) | CLKPH_DQ8);
    MHal_MIU_WritReg16(u16RegMiuAtop_E, 0x2a, (CLKPH_DQ11 << 8 ) | CLKPH_DQ10);
    MHal_MIU_WritReg16(u16RegMiuAtop_E, 0x2c, (CLKPH_DQ13 << 8 ) | CLKPH_DQ12);
    MHal_MIU_WritReg16(u16RegMiuAtop_E, 0x2e, (CLKPH_DQ15 << 8 ) | CLKPH_DQ14);
		


	// wriu -w 0x110dc0  0x0006
    MHal_MIU_WritReg16(u16RegMiuAtop, 0xc0, 0x0006);
    delayus_ddr(1);
	// rriu -c 0x110dc2 2 //reg_rdata
    u16RegVal0 = MHal_MIU_ReadReg16(u16RegMiuAtop, 0xc2);
	// wriu -w 0x151530  0xreg_rdata
    MHal_MIU_WritReg16(u16RegMiuAtop_E, 0x30, u16RegVal0);
	// rriu -c 0x110dc4 2 //reg_rdata
    u16RegVal0 = MHal_MIU_ReadReg16(u16RegMiuAtop, 0xc4);
	// wriu -w 0x151532  0xreg_rdata
    MHal_MIU_WritReg16(u16RegMiuAtop_E, 0x32, u16RegVal0);
	// rriu -c 0x110dc6 2 //reg_rdata
    u16RegVal0 = MHal_MIU_ReadReg16(u16RegMiuAtop, 0xc6);
	// wriu -w 0x151534  0xreg_rdata
    MHal_MIU_WritReg16(u16RegMiuAtop_E, 0x34, u16RegVal0);
	// rriu -c 0x110dc8 2 //reg_rdata
    u16RegVal0 = MHal_MIU_ReadReg16(u16RegMiuAtop, 0xc8);
	// wriu -w 0x151536  0xreg_rdata
    MHal_MIU_WritReg16(u16RegMiuAtop_E, 0x36, u16RegVal0);

	// wriu -w 0x110dc0  0x0007
    MHal_MIU_WritReg16(u16RegMiuAtop, 0xc0, 0x0007);
    delayus_ddr(1);
	// rriu -c 0x110dc2 2 //reg_rdata
    u16RegVal0 = MHal_MIU_ReadReg16(u16RegMiuAtop, 0xc2);
	// wriu -w 0x151538  0xreg_rdata
    MHal_MIU_WritReg16(u16RegMiuAtop_E, 0x38, u16RegVal0);
	// rriu -c 0x110dc4 2 //reg_rdata
    u16RegVal0 = MHal_MIU_ReadReg16(u16RegMiuAtop, 0xc4);
	// wriu -w 0x15153a  0xreg_rdata
    MHal_MIU_WritReg16(u16RegMiuAtop_E, 0x3a, u16RegVal0);
	// rriu -c 0x110dc6 2 //reg_rdata
    u16RegVal0 = MHal_MIU_ReadReg16(u16RegMiuAtop, 0xc6);
	// wriu -w 0x15153c  0xreg_rdata
    MHal_MIU_WritReg16(u16RegMiuAtop_E, 0x3c, u16RegVal0);
	// rriu -c 0x110dc8 2 //reg_rdata
    u16RegVal0 = MHal_MIU_ReadReg16(u16RegMiuAtop, 0xc8);
	// wriu -w 0x15153e  0xreg_rdata
    MHal_MIU_WritReg16(u16RegMiuAtop_E, 0x3e, u16RegVal0);

}

void TX_DQ_ph_update_swap (u16 u16RegMiuDtop, u16 u16RegMiuDtopE, u16 u16RegMiuAtop, u16 u16RegMiuAtop_E) {

    u16 u16RegVal0;

	// wriu -w 0x110dc0  0x0004
    MHal_MIU_WritReg16(u16RegMiuAtop, 0xc0, 0x0004);
    delayus_ddr(1);


	// rriu -c 0x110dc2 2 //reg_rdata
    u16RegVal0 = MHal_MIU_ReadReg16(u16RegMiuAtop, 0xc2);
	// wriu -w 0x151520  0xreg_rdata
    MHal_MIU_WritReg16(u16RegMiuAtop_E, 0x30, u16RegVal0);
	// rriu -c 0x110dc4 2 //reg_rdata
    u16RegVal0 = MHal_MIU_ReadReg16(u16RegMiuAtop, 0xc4);
	// wriu -w 0x151522  0xreg_rdata
    MHal_MIU_WritReg16(u16RegMiuAtop_E, 0x32, u16RegVal0);
	// rriu -c 0x110dc6 2 //reg_rdata
    u16RegVal0 = MHal_MIU_ReadReg16(u16RegMiuAtop, 0xc6);
	// wriu -w 0x151524  0xreg_rdata
    MHal_MIU_WritReg16(u16RegMiuAtop_E, 0x34, u16RegVal0);
	// rriu -c 0x110dc8 2 //reg_rdata
    u16RegVal0 = MHal_MIU_ReadReg16(u16RegMiuAtop, 0xc8);
	// wriu -w 0x151526  0xreg_rdata
    MHal_MIU_WritReg16(u16RegMiuAtop_E, 0x36, u16RegVal0);


	// wriu -w 0x110dc0  0x0005
    MHal_MIU_WritReg16(u16RegMiuAtop, 0xc0, 0x0005);
    delayus_ddr(1);

	// rriu -c 0x110dc2 2 //reg_rdata
    u16RegVal0 = MHal_MIU_ReadReg16(u16RegMiuAtop, 0xc2);
	// wriu -w 0x151528  0xreg_rdata
    MHal_MIU_WritReg16(u16RegMiuAtop_E, 0x38, u16RegVal0);
	// rriu -c 0x110dc4 2 //reg_rdata
    u16RegVal0 = MHal_MIU_ReadReg16(u16RegMiuAtop, 0xc4);
	// wriu -w 0x15152a  0xreg_rdata
    MHal_MIU_WritReg16(u16RegMiuAtop_E, 0x3a, u16RegVal0);
	// rriu -c 0x110dc6 2 //reg_rdata
    u16RegVal0 = MHal_MIU_ReadReg16(u16RegMiuAtop, 0xc6);
	// wriu -w 0x15152c  0xreg_rdata
    MHal_MIU_WritReg16(u16RegMiuAtop_E, 0x3c, u16RegVal0);
	// rriu -c 0x110dc8 2 //reg_rdata
    u16RegVal0 = MHal_MIU_ReadReg16(u16RegMiuAtop, 0xc8);
	// wriu -w 0x15152e  0xreg_rdata
    MHal_MIU_WritReg16(u16RegMiuAtop_E, 0x3e, u16RegVal0);

if( ! ((MHal_MIU_ReadReg16(u16RegMiuDtopE, 0x20) & 0x030f) == 0x0004)  ) //if not DDR4 & only 1 word
{
	// wriu -w 0x110dc0  0x0006
    MHal_MIU_WritReg16(u16RegMiuAtop, 0xc0, 0x0006);
    delayus_ddr(1);
	// rriu -c 0x110dc2 2 //reg_rdata
    u16RegVal0 = MHal_MIU_ReadReg16(u16RegMiuAtop, 0xc2);
	// wriu -w 0x151530  0xreg_rdata
    MHal_MIU_WritReg16(u16RegMiuAtop_E, 0x20, u16RegVal0);
	// rriu -c 0x110dc4 2 //reg_rdata
    u16RegVal0 = MHal_MIU_ReadReg16(u16RegMiuAtop, 0xc4);
	// wriu -w 0x151532  0xreg_rdata
    MHal_MIU_WritReg16(u16RegMiuAtop_E, 0x22, u16RegVal0);
	// rriu -c 0x110dc6 2 //reg_rdata
    u16RegVal0 = MHal_MIU_ReadReg16(u16RegMiuAtop, 0xc6);
	// wriu -w 0x151534  0xreg_rdata
    MHal_MIU_WritReg16(u16RegMiuAtop_E, 0x24, u16RegVal0);
	// rriu -c 0x110dc8 2 //reg_rdata
    u16RegVal0 = MHal_MIU_ReadReg16(u16RegMiuAtop, 0xc8);
	// wriu -w 0x151536  0xreg_rdata
    MHal_MIU_WritReg16(u16RegMiuAtop_E, 0x26, u16RegVal0);

	// wriu -w 0x110dc0  0x0007
    MHal_MIU_WritReg16(u16RegMiuAtop, 0xc0, 0x0007);
    delayus_ddr(1);
	// rriu -c 0x110dc2 2 //reg_rdata
    u16RegVal0 = MHal_MIU_ReadReg16(u16RegMiuAtop, 0xc2);
	// wriu -w 0x151538  0xreg_rdata
    MHal_MIU_WritReg16(u16RegMiuAtop_E, 0x28, u16RegVal0);
	// rriu -c 0x110dc4 2 //reg_rdata
    u16RegVal0 = MHal_MIU_ReadReg16(u16RegMiuAtop, 0xc4);
	// wriu -w 0x15153a  0xreg_rdata
    MHal_MIU_WritReg16(u16RegMiuAtop_E, 0x2a, u16RegVal0);
	// rriu -c 0x110dc6 2 //reg_rdata
    u16RegVal0 = MHal_MIU_ReadReg16(u16RegMiuAtop, 0xc6);
	// wriu -w 0x15153c  0xreg_rdata
    MHal_MIU_WritReg16(u16RegMiuAtop_E, 0x2c, u16RegVal0);
	// rriu -c 0x110dc8 2 //reg_rdata
    u16RegVal0 = MHal_MIU_ReadReg16(u16RegMiuAtop, 0xc8);
	// wriu -w 0x15153e  0xreg_rdata
    MHal_MIU_WritReg16(u16RegMiuAtop_E, 0x2e, u16RegVal0);
}    
}

//-------------------------------------------------------------------------------------------------

//####################################################################################
//
//RX DQ/DQS phase update
//
//####################################################################################
void RX_DQ_ph_update (u16 u16RegMiuAtop, u16 u16RegMiuAtop_E)
{
    u16 u16RegVal0;
	// wriu -w 0x110dc0  0x0000
    MHal_MIU_WritReg16(u16RegMiuAtop, 0xc0, 0x0000);		//dpat_sel-> DQ[7:0]
    delayus_ddr(1);

	// rriu -c 0x110dc2 2 //reg_rdata
    u16RegVal0 = MHal_MIU_ReadReg16(u16RegMiuAtop, 0xc2);
	// wriu -w 0x151580  0xreg_rdata
    MHal_MIU_WritReg16(u16RegMiuAtop_E, 0x80, u16RegVal0);	//dll_deskew1,0
	// rriu -c 0x110dc4 2 //reg_rdata
    u16RegVal0 = MHal_MIU_ReadReg16(u16RegMiuAtop, 0xc4);
	// wriu -w 0x151582  0xreg_rdata
    MHal_MIU_WritReg16(u16RegMiuAtop_E, 0x82, u16RegVal0);	//dll_deskew3,2
	// rriu -c 0x110dc6 2 //reg_rdata
    u16RegVal0 = MHal_MIU_ReadReg16(u16RegMiuAtop, 0xc6);
	// wriu -w 0x151584  0xreg_rdata
    MHal_MIU_WritReg16(u16RegMiuAtop_E, 0x84, u16RegVal0);	//dll_deskew5,4
	// rriu -c 0x110dc8 2 //reg_rdata
    u16RegVal0 = MHal_MIU_ReadReg16(u16RegMiuAtop, 0xc8);
	// wriu -w 0x151586  0xreg_rdata
    MHal_MIU_WritReg16(u16RegMiuAtop_E, 0x86, u16RegVal0);	//dll_deskew7,6

	// wriu -w 0x110dc0  0x0001
    MHal_MIU_WritReg16(u16RegMiuAtop, 0xc0, 0x0001);		//dpat_sel-> DQ[15:8]
    delayus_ddr(1);

	// rriu -c 0x110dc2 2 //reg_rdata
    u16RegVal0 = MHal_MIU_ReadReg16(u16RegMiuAtop, 0xc2);
	// wriu -w 0x151588  0xreg_rdata
    MHal_MIU_WritReg16(u16RegMiuAtop_E, 0x88, u16RegVal0);
	// rriu -c 0x110dc4 2 //reg_rdata
    u16RegVal0 = MHal_MIU_ReadReg16(u16RegMiuAtop, 0xc4);
	// wriu -w 0x15158a  0xreg_rdata
    MHal_MIU_WritReg16(u16RegMiuAtop_E, 0x8a, u16RegVal0);
	// rriu -c 0x110dc6 2 //reg_rdata
    u16RegVal0 = MHal_MIU_ReadReg16(u16RegMiuAtop, 0xc6);
	// wriu -w 0x15158c  0xreg_rdata
    MHal_MIU_WritReg16(u16RegMiuAtop_E, 0x8c, u16RegVal0);
	// rriu -c 0x110dc8 2 //reg_rdata
    u16RegVal0 = MHal_MIU_ReadReg16(u16RegMiuAtop, 0xc8);
	// wriu -w 0x15158e  0xreg_rdata
    MHal_MIU_WritReg16(u16RegMiuAtop_E, 0x8e, u16RegVal0);


	// wriu -w 0x110dc0  0x0002
    MHal_MIU_WritReg16(u16RegMiuAtop, 0xc0, 0x0002);		//dpat_sel-> DQ[23:16]
    delayus_ddr(1);
	// rriu -c 0x110dc2 2 //reg_rdata
    u16RegVal0 = MHal_MIU_ReadReg16(u16RegMiuAtop, 0xc2);
	// wriu -w 0x151590  0xreg_rdata
    MHal_MIU_WritReg16(u16RegMiuAtop_E, 0x90, u16RegVal0);
	// rriu -c 0x110dc4 2 //reg_rdata
    u16RegVal0 = MHal_MIU_ReadReg16(u16RegMiuAtop, 0xc4);
	// wriu -w 0x151592  0xreg_rdata
    MHal_MIU_WritReg16(u16RegMiuAtop_E, 0x92, u16RegVal0);
	// rriu -c 0x110dc6 2 //reg_rdata
    u16RegVal0 = MHal_MIU_ReadReg16(u16RegMiuAtop, 0xc6);
	// wriu -w 0x151594  0xreg_rdata
    MHal_MIU_WritReg16(u16RegMiuAtop_E, 0x94, u16RegVal0);
	// rriu -c 0x110dc8 2 //reg_rdata
    u16RegVal0 = MHal_MIU_ReadReg16(u16RegMiuAtop, 0xc8);
	// wriu -w 0x151596  0xreg_rdata
    MHal_MIU_WritReg16(u16RegMiuAtop_E, 0x96, u16RegVal0);

	// wriu -w 0x110dc0  0x0003
    MHal_MIU_WritReg16(u16RegMiuAtop, 0xc0, 0x0003);		//dpat_sel-> DQ[31:24]
    delayus_ddr(1);
	// rriu -c 0x110dc2 2 //reg_rdata
    u16RegVal0 = MHal_MIU_ReadReg16(u16RegMiuAtop, 0xc2);
	// wriu -w 0x151598  0xreg_rdata
    MHal_MIU_WritReg16(u16RegMiuAtop_E, 0x98, u16RegVal0);
	// rriu -c 0x110dc4 2 //reg_rdata
    u16RegVal0 = MHal_MIU_ReadReg16(u16RegMiuAtop, 0xc4);
	// wriu -w 0x15159a  0xreg_rdata0000
    MHal_MIU_WritReg16(u16RegMiuAtop_E, 0x9a, u16RegVal0);
	// rriu -c 0x110dc6 2 //reg_rdata
    u16RegVal0 = MHal_MIU_ReadReg16(u16RegMiuAtop, 0xc6);
	// wriu -w 0x15159c  0xreg_rdata
    MHal_MIU_WritReg16(u16RegMiuAtop_E, 0x9c, u16RegVal0);
	// rriu -c 0x110dc8 2 //reg_rdata
    u16RegVal0 = MHal_MIU_ReadReg16(u16RegMiuAtop, 0xc8);
	// wriu -w 0x15159e  0xreg_rdata
    MHal_MIU_WritReg16(u16RegMiuAtop_E, 0x9e, u16RegVal0);

	//wriu -w 0x110dc0  0x0011
    MHal_MIU_WritReg16(u16RegMiuAtop, 0xc0, 0x0011);		//hw_kcode_offset
    delayus_ddr(1);
	//rriu -c 0x110dc2 2 //reg_rdata
    u16RegVal0 = MHal_MIU_ReadReg16(u16RegMiuAtop, 0xc2);
	//wriu -w 0x110d94  0xreg_rdata
    MHal_MIU_WritReg16(u16RegMiuAtop, 0x94, u16RegVal0);
	//rriu -c 0x110dc4 2 //reg_rdata
    u16RegVal0 = MHal_MIU_ReadReg16(u16RegMiuAtop, 0xc4);
	//wriu -w 0x110d96  0xreg_rdata
    MHal_MIU_WritReg16(u16RegMiuAtop, 0x96, u16RegVal0);

	// wriu -w 0x110dc0  0x0013
    MHal_MIU_WritReg16(u16RegMiuAtop, 0xc0, 0x0013);		//hw_kcode_offset_2nd
    delayus_ddr(1);
	// rriu -c 0x110dc2 2 //reg_rdata
    u16RegVal0 = MHal_MIU_ReadReg16(u16RegMiuAtop, 0xc2);
	// wriu -w 0x110da4  0xreg_rdata
    MHal_MIU_WritReg16(u16RegMiuAtop, 0xa4, u16RegVal0);
	// rriu -c 0x110dc4 2 //reg_rdata
    u16RegVal0 = MHal_MIU_ReadReg16(u16RegMiuAtop, 0xc4);
	// wriu -w 0x110da6  0xreg_rdata
    MHal_MIU_WritReg16(u16RegMiuAtop, 0xa6, u16RegVal0);

}
//####################################################################################
//
//RX DQ/DQS phase update for High/Low Word swap
//
//####################################################################################
void RX_DQ_ph_update_swap (u16 u16RegMiuAtop, u16 u16RegMiuAtop_E)
{
    u16 u16RegVal0;
	// wriu -w 0x110dc0  0x0000
    MHal_MIU_WritReg16(u16RegMiuAtop, 0xc0, 0x0000);		//dpat_sel-> DQ[7:0]
    delayus_ddr(1);

	// rriu -c 0x110dc2 2 //reg_rdata
    u16RegVal0 = MHal_MIU_ReadReg16(u16RegMiuAtop, 0xc2);
	// wriu -w 0x151580  0xreg_rdata
    MHal_MIU_WritReg16(u16RegMiuAtop_E, 0x90, u16RegVal0);	//dll_deskew1,0
	// rriu -c 0x110dc4 2 //reg_rdata
    u16RegVal0 = MHal_MIU_ReadReg16(u16RegMiuAtop, 0xc4);
	// wriu -w 0x151582  0xreg_rdata
    MHal_MIU_WritReg16(u16RegMiuAtop_E, 0x92, u16RegVal0);	//dll_deskew3,2
	// rriu -c 0x110dc6 2 //reg_rdata
    u16RegVal0 = MHal_MIU_ReadReg16(u16RegMiuAtop, 0xc6);
	// wriu -w 0x151584  0xreg_rdata
    MHal_MIU_WritReg16(u16RegMiuAtop_E, 0x94, u16RegVal0);	//dll_deskew5,4
	// rriu -c 0x110dc8 2 //reg_rdata
    u16RegVal0 = MHal_MIU_ReadReg16(u16RegMiuAtop, 0xc8);
	// wriu -w 0x151586  0xreg_rdata
    MHal_MIU_WritReg16(u16RegMiuAtop_E, 0x96, u16RegVal0);	//dll_deskew7,6

	// wriu -w 0x110dc0  0x0001
    MHal_MIU_WritReg16(u16RegMiuAtop, 0xc0, 0x0001);		//dpat_sel-> DQ[15:8]
    delayus_ddr(1);

	// rriu -c 0x110dc2 2 //reg_rdata
    u16RegVal0 = MHal_MIU_ReadReg16(u16RegMiuAtop, 0xc2);
	// wriu -w 0x151588  0xreg_rdata
    MHal_MIU_WritReg16(u16RegMiuAtop_E, 0x98, u16RegVal0);
	// rriu -c 0x110dc4 2 //reg_rdata
    u16RegVal0 = MHal_MIU_ReadReg16(u16RegMiuAtop, 0xc4);
	// wriu -w 0x15158a  0xreg_rdata
    MHal_MIU_WritReg16(u16RegMiuAtop_E, 0x9a, u16RegVal0);
	// rriu -c 0x110dc6 2 //reg_rdata
    u16RegVal0 = MHal_MIU_ReadReg16(u16RegMiuAtop, 0xc6);
	// wriu -w 0x15158c  0xreg_rdata
    MHal_MIU_WritReg16(u16RegMiuAtop_E, 0x9c, u16RegVal0);
	// rriu -c 0x110dc8 2 //reg_rdata
    u16RegVal0 = MHal_MIU_ReadReg16(u16RegMiuAtop, 0xc8);
	// wriu -w 0x15158e  0xreg_rdata
    MHal_MIU_WritReg16(u16RegMiuAtop_E, 0x9e, u16RegVal0);


	// wriu -w 0x110dc0  0x0002
    MHal_MIU_WritReg16(u16RegMiuAtop, 0xc0, 0x0002);		//dpat_sel-> DQ[23:16]
    delayus_ddr(1);
	// rriu -c 0x110dc2 2 //reg_rdata
    u16RegVal0 = MHal_MIU_ReadReg16(u16RegMiuAtop, 0xc2);
	// wriu -w 0x151590  0xreg_rdata
    MHal_MIU_WritReg16(u16RegMiuAtop_E, 0x80, u16RegVal0);
	// rriu -c 0x110dc4 2 //reg_rdata
    u16RegVal0 = MHal_MIU_ReadReg16(u16RegMiuAtop, 0xc4);
	// wriu -w 0x151592  0xreg_rdata
    MHal_MIU_WritReg16(u16RegMiuAtop_E, 0x82, u16RegVal0);
	// rriu -c 0x110dc6 2 //reg_rdata
    u16RegVal0 = MHal_MIU_ReadReg16(u16RegMiuAtop, 0xc6);
	// wriu -w 0x151594  0xreg_rdata
    MHal_MIU_WritReg16(u16RegMiuAtop_E, 0x84, u16RegVal0);
	// rriu -c 0x110dc8 2 //reg_rdata
    u16RegVal0 = MHal_MIU_ReadReg16(u16RegMiuAtop, 0xc8);
	// wriu -w 0x151596  0xreg_rdata
    MHal_MIU_WritReg16(u16RegMiuAtop_E, 0x86, u16RegVal0);

	// wriu -w 0x110dc0  0x0003
    MHal_MIU_WritReg16(u16RegMiuAtop, 0xc0, 0x0003);		//dpat_sel-> DQ[31:24]
    delayus_ddr(1);
	// rriu -c 0x110dc2 2 //reg_rdata
    u16RegVal0 = MHal_MIU_ReadReg16(u16RegMiuAtop, 0xc2);
	// wriu -w 0x151598  0xreg_rdata
    MHal_MIU_WritReg16(u16RegMiuAtop_E, 0x88, u16RegVal0);
	// rriu -c 0x110dc4 2 //reg_rdata
    u16RegVal0 = MHal_MIU_ReadReg16(u16RegMiuAtop, 0xc4);
	// wriu -w 0x15159a  0xreg_rdata0000
    MHal_MIU_WritReg16(u16RegMiuAtop_E, 0x8a, u16RegVal0);
	// rriu -c 0x110dc6 2 //reg_rdata
    u16RegVal0 = MHal_MIU_ReadReg16(u16RegMiuAtop, 0xc6);
	// wriu -w 0x15159c  0xreg_rdata
    MHal_MIU_WritReg16(u16RegMiuAtop_E, 0x8c, u16RegVal0);
	// rriu -c 0x110dc8 2 //reg_rdata
    u16RegVal0 = MHal_MIU_ReadReg16(u16RegMiuAtop, 0xc8);
	// wriu -w 0x15159e  0xreg_rdata
    MHal_MIU_WritReg16(u16RegMiuAtop_E, 0x8e, u16RegVal0);

	//wriu -w 0x110dc0  0x0011
    MHal_MIU_WritReg16(u16RegMiuAtop, 0xc0, 0x0011);		//hw_kcode_offset
    delayus_ddr(1);
	//rriu -c 0x110dc2 2 //reg_rdata
    u16RegVal0 = MHal_MIU_ReadReg16(u16RegMiuAtop, 0xc2);
	//wriu -w 0x110d94  0xreg_rdata
    MHal_MIU_WritReg16(u16RegMiuAtop, 0x96, u16RegVal0);
	//rriu -c 0x110dc4 2 //reg_rdata
    u16RegVal0 = MHal_MIU_ReadReg16(u16RegMiuAtop, 0xc4);
	//wriu -w 0x110d96  0xreg_rdata
    MHal_MIU_WritReg16(u16RegMiuAtop, 0x94, u16RegVal0);

	// wriu -w 0x110dc0  0x0013
    MHal_MIU_WritReg16(u16RegMiuAtop, 0xc0, 0x0013);		//hw_kcode_offset_2nd
    delayus_ddr(1);
	// rriu -c 0x110dc2 2 //reg_rdata
    u16RegVal0 = MHal_MIU_ReadReg16(u16RegMiuAtop, 0xc2);
	// wriu -w 0x110da4  0xreg_rdata
    MHal_MIU_WritReg16(u16RegMiuAtop, 0xa6, u16RegVal0);
	// rriu -c 0x110dc4 2 //reg_rdata
    u16RegVal0 = MHal_MIU_ReadReg16(u16RegMiuAtop, 0xc4);
	// wriu -w 0x110da6  0xreg_rdata
    MHal_MIU_WritReg16(u16RegMiuAtop, 0xa4, u16RegVal0);

}
//####################################################################################
//
//RX DQ/DQS phase update
//
//####################################################################################
void RX_DQ_ph_update_DDR4 (u16 u16RegMiuAtop, u16 u16RegMiuAtop_E)
{
    u16 u16RegVal0;
    u16 u16dqs0_offset_pos;
    u16 u16dqs1_offset_pos;
    u16 u16dqs2_offset_pos;
    u16 u16dqs3_offset_pos;
    u16 u16dqs0_offset_neg;
    u16 u16dqs1_offset_neg;
    u16 u16dqs2_offset_neg;
    u16 u16dqs3_offset_neg;

	// wriu -w 0x110dc0  0x0000
    MHal_MIU_WritReg16(u16RegMiuAtop, 0xc0, 0x0000);		//dpat_sel-> DQ[7:0]
    delayus_ddr(1);

	// rriu -c 0x110dc2 2 //reg_rdata
    u16RegVal0 = MHal_MIU_ReadReg16(u16RegMiuAtop, 0xc2);
	// wriu -w 0x151580  0xreg_rdata
    MHal_MIU_WritReg16(u16RegMiuAtop_E, 0x80, u16RegVal0);	//dll_deskew1,0
	// rriu -c 0x110dc4 2 //reg_rdata
    u16RegVal0 = MHal_MIU_ReadReg16(u16RegMiuAtop, 0xc4);
	// wriu -w 0x151582  0xreg_rdata
    MHal_MIU_WritReg16(u16RegMiuAtop_E, 0x82, u16RegVal0);	//dll_deskew3,2
	// rriu -c 0x110dc6 2 //reg_rdata
    u16RegVal0 = MHal_MIU_ReadReg16(u16RegMiuAtop, 0xc6);
	// wriu -w 0x151584  0xreg_rdata
    MHal_MIU_WritReg16(u16RegMiuAtop_E, 0x84, u16RegVal0);	//dll_deskew5,4
	// rriu -c 0x110dc8 2 //reg_rdata
    u16RegVal0 = MHal_MIU_ReadReg16(u16RegMiuAtop, 0xc8);
	// wriu -w 0x151586  0xreg_rdata
    MHal_MIU_WritReg16(u16RegMiuAtop_E, 0x86, u16RegVal0);	//dll_deskew7,6

	// wriu -w 0x110dc0  0x0001
    MHal_MIU_WritReg16(u16RegMiuAtop, 0xc0, 0x0001);		//dpat_sel-> DQ[15:8]
    delayus_ddr(1);

	// rriu -c 0x110dc2 2 //reg_rdata
    u16RegVal0 = MHal_MIU_ReadReg16(u16RegMiuAtop, 0xc2);
	// wriu -w 0x151588  0xreg_rdata
    MHal_MIU_WritReg16(u16RegMiuAtop_E, 0x88, u16RegVal0);
	// rriu -c 0x110dc4 2 //reg_rdata
    u16RegVal0 = MHal_MIU_ReadReg16(u16RegMiuAtop, 0xc4);
	// wriu -w 0x15158a  0xreg_rdata
    MHal_MIU_WritReg16(u16RegMiuAtop_E, 0x8a, u16RegVal0);
	// rriu -c 0x110dc6 2 //reg_rdata
    u16RegVal0 = MHal_MIU_ReadReg16(u16RegMiuAtop, 0xc6);
	// wriu -w 0x15158c  0xreg_rdata
    MHal_MIU_WritReg16(u16RegMiuAtop_E, 0x8c, u16RegVal0);
	// rriu -c 0x110dc8 2 //reg_rdata
    u16RegVal0 = MHal_MIU_ReadReg16(u16RegMiuAtop, 0xc8);
	// wriu -w 0x15158e  0xreg_rdata
    MHal_MIU_WritReg16(u16RegMiuAtop_E, 0x8e, u16RegVal0);


	// wriu -w 0x110dc0  0x0002
    MHal_MIU_WritReg16(u16RegMiuAtop, 0xc0, 0x0002);		//dpat_sel-> DQ[23:16]
    delayus_ddr(1);
	// rriu -c 0x110dc2 2 //reg_rdata
    u16RegVal0 = MHal_MIU_ReadReg16(u16RegMiuAtop, 0xc2);
	// wriu -w 0x151590  0xreg_rdata
    MHal_MIU_WritReg16(u16RegMiuAtop_E, 0x90, u16RegVal0);
	// rriu -c 0x110dc4 2 //reg_rdata
    u16RegVal0 = MHal_MIU_ReadReg16(u16RegMiuAtop, 0xc4);
	// wriu -w 0x151592  0xreg_rdata
    MHal_MIU_WritReg16(u16RegMiuAtop_E, 0x92, u16RegVal0);
	// rriu -c 0x110dc6 2 //reg_rdata
    u16RegVal0 = MHal_MIU_ReadReg16(u16RegMiuAtop, 0xc6);
	// wriu -w 0x151594  0xreg_rdata
    MHal_MIU_WritReg16(u16RegMiuAtop_E, 0x94, u16RegVal0);
	// rriu -c 0x110dc8 2 //reg_rdata
    u16RegVal0 = MHal_MIU_ReadReg16(u16RegMiuAtop, 0xc8);
	// wriu -w 0x151596  0xreg_rdata
    MHal_MIU_WritReg16(u16RegMiuAtop_E, 0x96, u16RegVal0);

	// wriu -w 0x110dc0  0x0003
    MHal_MIU_WritReg16(u16RegMiuAtop, 0xc0, 0x0003);		//dpat_sel-> DQ[31:24]
    delayus_ddr(1);
	// rriu -c 0x110dc2 2 //reg_rdata
    u16RegVal0 = MHal_MIU_ReadReg16(u16RegMiuAtop, 0xc2);
	// wriu -w 0x151598  0xreg_rdata
    MHal_MIU_WritReg16(u16RegMiuAtop_E, 0x98, u16RegVal0);
	// rriu -c 0x110dc4 2 //reg_rdata
    u16RegVal0 = MHal_MIU_ReadReg16(u16RegMiuAtop, 0xc4);
	// wriu -w 0x15159a  0xreg_rdata0000
    MHal_MIU_WritReg16(u16RegMiuAtop_E, 0x9a, u16RegVal0);
	// rriu -c 0x110dc6 2 //reg_rdata
    u16RegVal0 = MHal_MIU_ReadReg16(u16RegMiuAtop, 0xc6);
	// wriu -w 0x15159c  0xreg_rdata
    MHal_MIU_WritReg16(u16RegMiuAtop_E, 0x9c, u16RegVal0);
	// rriu -c 0x110dc8 2 //reg_rdata
    u16RegVal0 = MHal_MIU_ReadReg16(u16RegMiuAtop, 0xc8);
	// wriu -w 0x15159e  0xreg_rdata
    MHal_MIU_WritReg16(u16RegMiuAtop_E, 0x9e, u16RegVal0);

	//wriu -w 0x110dc0  0x0011
    MHal_MIU_WritReg16(u16RegMiuAtop, 0xc0, 0x0011);		//hw_kcode_offset
    delayus_ddr(1);
	//rriu -c 0x110dc2 2 //reg_rdata
    u16RegVal0 = MHal_MIU_ReadReg16(u16RegMiuAtop, 0xc2);
    u16dqs0_offset_pos = u16RegVal0 & 0x00ff;
    u16dqs1_offset_pos = (u16RegVal0 & 0xff00) >> 8;
    if    ((u16dqs0_offset_pos >= 0x2) & ((u16dqs0_offset_pos & 0x0020) == 0x0000))    u16dqs0_offset_pos = u16dqs0_offset_pos-2;
    else if(u16dqs0_offset_pos == 0x1)                                                 u16dqs0_offset_pos = 0x21;
    else if(u16dqs0_offset_pos == 0x0)                                                 u16dqs0_offset_pos = 0x22;
    else                                                                               u16dqs0_offset_pos = u16dqs0_offset_pos+2;

    if    ((u16dqs1_offset_pos >= 0x3) & ((u16dqs1_offset_pos & 0x0020) == 0x0000))    u16dqs1_offset_pos = u16dqs1_offset_pos-3;
    else if(u16dqs1_offset_pos == 0x2)                                                 u16dqs1_offset_pos = 0x21;
    else if(u16dqs1_offset_pos == 0x1)                                                 u16dqs1_offset_pos = 0x22;
    else if(u16dqs1_offset_pos == 0x0)                                                 u16dqs1_offset_pos = 0x23;
    else                                                                               u16dqs1_offset_pos = u16dqs1_offset_pos+3;


  //wriu -w 0x110d94  0xreg_rdata
  //MHal_MIU_WritReg16(u16RegMiuAtop, 0x94, u16RegVal0);
    MHal_MIU_WritReg16(u16RegMiuAtop, 0x94, (u16dqs1_offset_pos<<8) | u16dqs0_offset_pos);


	//rriu -c 0x110dc4 2 //reg_rdata
    u16RegVal0 = MHal_MIU_ReadReg16(u16RegMiuAtop, 0xc4);
    u16dqs2_offset_pos = u16RegVal0 & 0x00ff;
    u16dqs3_offset_pos = (u16RegVal0 & 0xff00) >> 8;
    if    ((u16dqs2_offset_pos >= 0x2) & ((u16dqs2_offset_pos & 0x0020) == 0x0000))    u16dqs2_offset_pos = u16dqs2_offset_pos-2;
    else if(u16dqs2_offset_pos == 0x1)                                                 u16dqs2_offset_pos = 0x21;
    else if(u16dqs2_offset_pos == 0x0)                                                 u16dqs2_offset_pos = 0x22;
    else                                                                               u16dqs2_offset_pos = u16dqs2_offset_pos+2;

    if    ((u16dqs3_offset_pos >= 0x3) & ((u16dqs3_offset_pos & 0x0020) == 0x0000))    u16dqs3_offset_pos = u16dqs3_offset_pos-3;
    else if(u16dqs3_offset_pos == 0x2)                                                 u16dqs3_offset_pos = 0x21;
    else if(u16dqs3_offset_pos == 0x1)                                                 u16dqs3_offset_pos = 0x22;
    else if(u16dqs3_offset_pos == 0x0)                                                 u16dqs3_offset_pos = 0x23;
    else                                                                               u16dqs3_offset_pos = u16dqs3_offset_pos+3;


  //wriu -w 0x110d94  0xreg_rdata
  //MHal_MIU_WritReg16(u16RegMiuAtop, 0x94, u16RegVal0);
    MHal_MIU_WritReg16(u16RegMiuAtop, 0x96, (u16dqs3_offset_pos<<8) | u16dqs2_offset_pos);

	// wriu -w 0x110dc0  0x0013
    MHal_MIU_WritReg16(u16RegMiuAtop, 0xc0, 0x0013);		//hw_kcode_offset_2nd
    delayus_ddr(1);
	// rriu -c 0x110dc2 2 //reg_rdata
    u16RegVal0 = MHal_MIU_ReadReg16(u16RegMiuAtop, 0xc2);
    u16dqs0_offset_neg = u16RegVal0 & 0x00ff;
    u16dqs1_offset_neg = (u16RegVal0 & 0xff00) >> 8;
    if    ((u16dqs0_offset_neg >= 0x2) & ((u16dqs0_offset_neg & 0x0020) == 0x0000))    u16dqs0_offset_neg = u16dqs0_offset_neg-2;
    else if(u16dqs0_offset_neg == 0x1)                                                 u16dqs0_offset_neg = 0x21;
    else if(u16dqs0_offset_neg == 0x0)                                                 u16dqs0_offset_neg = 0x22;
    else                                                                               u16dqs0_offset_neg = u16dqs0_offset_neg+2;

    if    ((u16dqs1_offset_neg >= 0x3) & ((u16dqs1_offset_neg & 0x0020) == 0x0000))    u16dqs1_offset_neg = u16dqs1_offset_neg-3;
    else if(u16dqs1_offset_neg == 0x2)                                                 u16dqs1_offset_neg = 0x21;
    else if(u16dqs1_offset_neg == 0x1)                                                 u16dqs1_offset_neg = 0x22;
    else if(u16dqs1_offset_neg == 0x0)                                                 u16dqs1_offset_neg = 0x23;
    else                                                                               u16dqs1_offset_neg = u16dqs1_offset_neg+3;


  //wriu -w 0x110d94  0xreg_rdata
  //MHal_MIU_WritReg16(u16RegMiuAtop, 0xa4, u16RegVal0);
    MHal_MIU_WritReg16(u16RegMiuAtop, 0xa4, (u16dqs1_offset_neg<<8) | u16dqs0_offset_neg);


	// rriu -c 0x110dc4 2 //reg_rdata
    u16RegVal0 = MHal_MIU_ReadReg16(u16RegMiuAtop, 0xc4);
    u16dqs2_offset_neg = u16RegVal0 & 0x00ff;
    u16dqs3_offset_neg = (u16RegVal0 & 0xff00) >> 8;
    if    ((u16dqs2_offset_neg >= 0x2) & ((u16dqs2_offset_neg & 0x0020) == 0x0000))    u16dqs2_offset_neg = u16dqs2_offset_neg-2;
    else if(u16dqs2_offset_neg == 0x1)                                                 u16dqs2_offset_neg = 0x21;
    else if(u16dqs2_offset_neg == 0x0)                                                 u16dqs2_offset_neg = 0x22;
    else                                                                               u16dqs2_offset_neg = u16dqs2_offset_neg+2;

    if    ((u16dqs3_offset_neg >= 0x3) & ((u16dqs3_offset_neg & 0x0020) == 0x0000))    u16dqs3_offset_neg = u16dqs3_offset_neg-3;
    else if(u16dqs3_offset_neg == 0x2)                                                 u16dqs3_offset_neg = 0x21;
    else if(u16dqs3_offset_neg == 0x1)                                                 u16dqs3_offset_neg = 0x22;
    else if(u16dqs3_offset_neg == 0x0)                                                 u16dqs3_offset_neg = 0x23;
    else                                                                               u16dqs3_offset_neg = u16dqs3_offset_neg+3;


  //wriu -w 0x110d94  0xreg_rdata
  //MHal_MIU_WritReg16(u16RegMiuAtop, 0xa6, u16RegVal0);
    MHal_MIU_WritReg16(u16RegMiuAtop, 0xa6, (u16dqs3_offset_neg<<8) | u16dqs2_offset_neg);

}
//####################################################################################
//
//RX DQ/DQS phase update for High/Low Word swap
//
//####################################################################################
void RX_DQ_ph_update_swap_DDR4 (u16 u16RegMiuAtop, u16 u16RegMiuAtop_E)
{
    u16 u16RegVal0;
    u16 u16dqs0_offset_pos;
    u16 u16dqs1_offset_pos;
    u16 u16dqs2_offset_pos;
    u16 u16dqs3_offset_pos;
    u16 u16dqs0_offset_neg;
    u16 u16dqs1_offset_neg;
    u16 u16dqs2_offset_neg;
    u16 u16dqs3_offset_neg;

	// wriu -w 0x110dc0  0x0000
    MHal_MIU_WritReg16(u16RegMiuAtop, 0xc0, 0x0000);		//dpat_sel-> DQ[7:0]
    delayus_ddr(1);

	// rriu -c 0x110dc2 2 //reg_rdata
    u16RegVal0 = MHal_MIU_ReadReg16(u16RegMiuAtop, 0xc2);
	// wriu -w 0x151580  0xreg_rdata
    MHal_MIU_WritReg16(u16RegMiuAtop_E, 0x90, u16RegVal0);	//dll_deskew1,0
	// rriu -c 0x110dc4 2 //reg_rdata
    u16RegVal0 = MHal_MIU_ReadReg16(u16RegMiuAtop, 0xc4);
	// wriu -w 0x151582  0xreg_rdata
    MHal_MIU_WritReg16(u16RegMiuAtop_E, 0x92, u16RegVal0);	//dll_deskew3,2
	// rriu -c 0x110dc6 2 //reg_rdata
    u16RegVal0 = MHal_MIU_ReadReg16(u16RegMiuAtop, 0xc6);
	// wriu -w 0x151584  0xreg_rdata
    MHal_MIU_WritReg16(u16RegMiuAtop_E, 0x94, u16RegVal0);	//dll_deskew5,4
	// rriu -c 0x110dc8 2 //reg_rdata
    u16RegVal0 = MHal_MIU_ReadReg16(u16RegMiuAtop, 0xc8);
	// wriu -w 0x151586  0xreg_rdata
    MHal_MIU_WritReg16(u16RegMiuAtop_E, 0x96, u16RegVal0);	//dll_deskew7,6

	// wriu -w 0x110dc0  0x0001
    MHal_MIU_WritReg16(u16RegMiuAtop, 0xc0, 0x0001);		//dpat_sel-> DQ[15:8]
    delayus_ddr(1);

	// rriu -c 0x110dc2 2 //reg_rdata
    u16RegVal0 = MHal_MIU_ReadReg16(u16RegMiuAtop, 0xc2);
	// wriu -w 0x151588  0xreg_rdata
    MHal_MIU_WritReg16(u16RegMiuAtop_E, 0x98, u16RegVal0);
	// rriu -c 0x110dc4 2 //reg_rdata
    u16RegVal0 = MHal_MIU_ReadReg16(u16RegMiuAtop, 0xc4);
	// wriu -w 0x15158a  0xreg_rdata
    MHal_MIU_WritReg16(u16RegMiuAtop_E, 0x9a, u16RegVal0);
	// rriu -c 0x110dc6 2 //reg_rdata
    u16RegVal0 = MHal_MIU_ReadReg16(u16RegMiuAtop, 0xc6);
	// wriu -w 0x15158c  0xreg_rdata
    MHal_MIU_WritReg16(u16RegMiuAtop_E, 0x9c, u16RegVal0);
	// rriu -c 0x110dc8 2 //reg_rdata
    u16RegVal0 = MHal_MIU_ReadReg16(u16RegMiuAtop, 0xc8);
	// wriu -w 0x15158e  0xreg_rdata
    MHal_MIU_WritReg16(u16RegMiuAtop_E, 0x9e, u16RegVal0);


	// wriu -w 0x110dc0  0x0002
    MHal_MIU_WritReg16(u16RegMiuAtop, 0xc0, 0x0002);		//dpat_sel-> DQ[23:16]
    delayus_ddr(1);
	// rriu -c 0x110dc2 2 //reg_rdata
    u16RegVal0 = MHal_MIU_ReadReg16(u16RegMiuAtop, 0xc2);
	// wriu -w 0x151590  0xreg_rdata
    MHal_MIU_WritReg16(u16RegMiuAtop_E, 0x80, u16RegVal0);
	// rriu -c 0x110dc4 2 //reg_rdata
    u16RegVal0 = MHal_MIU_ReadReg16(u16RegMiuAtop, 0xc4);
	// wriu -w 0x151592  0xreg_rdata
    MHal_MIU_WritReg16(u16RegMiuAtop_E, 0x82, u16RegVal0);
	// rriu -c 0x110dc6 2 //reg_rdata
    u16RegVal0 = MHal_MIU_ReadReg16(u16RegMiuAtop, 0xc6);
	// wriu -w 0x151594  0xreg_rdata
    MHal_MIU_WritReg16(u16RegMiuAtop_E, 0x84, u16RegVal0);
	// rriu -c 0x110dc8 2 //reg_rdata
    u16RegVal0 = MHal_MIU_ReadReg16(u16RegMiuAtop, 0xc8);
	// wriu -w 0x151596  0xreg_rdata
    MHal_MIU_WritReg16(u16RegMiuAtop_E, 0x86, u16RegVal0);

	// wriu -w 0x110dc0  0x0003
    MHal_MIU_WritReg16(u16RegMiuAtop, 0xc0, 0x0003);		//dpat_sel-> DQ[31:24]
    delayus_ddr(1);
	// rriu -c 0x110dc2 2 //reg_rdata
    u16RegVal0 = MHal_MIU_ReadReg16(u16RegMiuAtop, 0xc2);
	// wriu -w 0x151598  0xreg_rdata
    MHal_MIU_WritReg16(u16RegMiuAtop_E, 0x88, u16RegVal0);
	// rriu -c 0x110dc4 2 //reg_rdata
    u16RegVal0 = MHal_MIU_ReadReg16(u16RegMiuAtop, 0xc4);
	// wriu -w 0x15159a  0xreg_rdata0000
    MHal_MIU_WritReg16(u16RegMiuAtop_E, 0x8a, u16RegVal0);
	// rriu -c 0x110dc6 2 //reg_rdata
    u16RegVal0 = MHal_MIU_ReadReg16(u16RegMiuAtop, 0xc6);
	// wriu -w 0x15159c  0xreg_rdata
    MHal_MIU_WritReg16(u16RegMiuAtop_E, 0x8c, u16RegVal0);
	// rriu -c 0x110dc8 2 //reg_rdata
    u16RegVal0 = MHal_MIU_ReadReg16(u16RegMiuAtop, 0xc8);
	// wriu -w 0x15159e  0xreg_rdata
    MHal_MIU_WritReg16(u16RegMiuAtop_E, 0x8e, u16RegVal0);

	//wriu -w 0x110dc0  0x0011
    MHal_MIU_WritReg16(u16RegMiuAtop, 0xc0, 0x0011);		//hw_kcode_offset
    delayus_ddr(1);
	//rriu -c 0x110dc2 2 //reg_rdata
    u16RegVal0 = MHal_MIU_ReadReg16(u16RegMiuAtop, 0xc2);
    u16dqs0_offset_pos = u16RegVal0 & 0x00ff;
    u16dqs1_offset_pos = (u16RegVal0 & 0xff00) >> 8;
    if    ((u16dqs0_offset_pos >= 0x2) & ((u16dqs0_offset_pos & 0x0020) == 0x0000))    u16dqs0_offset_pos = u16dqs0_offset_pos-2;
    else if(u16dqs0_offset_pos == 0x1)                                                 u16dqs0_offset_pos = 0x21;
    else if(u16dqs0_offset_pos == 0x0)                                                 u16dqs0_offset_pos = 0x22;
    else                                                                               u16dqs0_offset_pos = u16dqs0_offset_pos+2;

    if    ((u16dqs1_offset_pos >= 0x3) & ((u16dqs1_offset_pos & 0x0020) == 0x0000))    u16dqs1_offset_pos = u16dqs1_offset_pos-3;
    else if(u16dqs1_offset_pos == 0x2)                                                 u16dqs1_offset_pos = 0x21;
    else if(u16dqs1_offset_pos == 0x1)                                                 u16dqs1_offset_pos = 0x22;
    else if(u16dqs1_offset_pos == 0x0)                                                 u16dqs1_offset_pos = 0x23;
    else                                                                               u16dqs1_offset_pos = u16dqs1_offset_pos+3;


  //wriu -w 0x110d94  0xreg_rdata
  //MHal_MIU_WritReg16(u16RegMiuAtop, 0x96, u16RegVal0);
    MHal_MIU_WritReg16(u16RegMiuAtop, 0x96, (u16dqs1_offset_pos<<8) | u16dqs0_offset_pos);


	//rriu -c 0x110dc4 2 //reg_rdata
    u16RegVal0 = MHal_MIU_ReadReg16(u16RegMiuAtop, 0xc4);
    u16dqs2_offset_pos = u16RegVal0 & 0x00ff;
    u16dqs3_offset_pos = (u16RegVal0 & 0xff00) >> 8;
    if    ((u16dqs2_offset_pos >= 0x2) & ((u16dqs2_offset_pos & 0x0020) == 0x0000))    u16dqs2_offset_pos = u16dqs2_offset_pos-2;
    else if(u16dqs2_offset_pos == 0x1)                                                 u16dqs2_offset_pos = 0x21;
    else if(u16dqs2_offset_pos == 0x0)                                                 u16dqs2_offset_pos = 0x22;
    else                                                                               u16dqs2_offset_pos = u16dqs2_offset_pos+2;

    if    ((u16dqs3_offset_pos >= 0x3) & ((u16dqs3_offset_pos & 0x0020) == 0x0000))    u16dqs3_offset_pos = u16dqs3_offset_pos-3;
    else if(u16dqs3_offset_pos == 0x2)                                                 u16dqs3_offset_pos = 0x21;
    else if(u16dqs3_offset_pos == 0x1)                                                 u16dqs3_offset_pos = 0x22;
    else if(u16dqs3_offset_pos == 0x0)                                                 u16dqs3_offset_pos = 0x23;
    else                                                                               u16dqs3_offset_pos = u16dqs3_offset_pos+3;


  //wriu -w 0x110d94  0xreg_rdata
  //MHal_MIU_WritReg16(u16RegMiuAtop, 0x94, u16RegVal0);
    MHal_MIU_WritReg16(u16RegMiuAtop, 0x94, (u16dqs3_offset_pos<<8) | u16dqs2_offset_pos);

	// wriu -w 0x110dc0  0x0013
    MHal_MIU_WritReg16(u16RegMiuAtop, 0xc0, 0x0013);		//hw_kcode_offset_2nd
    delayus_ddr(1);
	// rriu -c 0x110dc2 2 //reg_rdata
    u16RegVal0 = MHal_MIU_ReadReg16(u16RegMiuAtop, 0xc2);
    u16dqs0_offset_neg = u16RegVal0 & 0x00ff;
    u16dqs1_offset_neg = (u16RegVal0 & 0xff00) >> 8;
    if    ((u16dqs0_offset_neg >= 0x2) & ((u16dqs0_offset_neg & 0x0020) == 0x0000))    u16dqs0_offset_neg = u16dqs0_offset_neg-2;
    else if(u16dqs0_offset_neg == 0x1)                                                 u16dqs0_offset_neg = 0x21;
    else if(u16dqs0_offset_neg == 0x0)                                                 u16dqs0_offset_neg = 0x22;
    else                                                                               u16dqs0_offset_neg = u16dqs0_offset_neg+2;

    if    ((u16dqs1_offset_neg >= 0x3) & ((u16dqs1_offset_neg & 0x0020) == 0x0000))    u16dqs1_offset_neg = u16dqs1_offset_neg-3;
    else if(u16dqs1_offset_neg == 0x2)                                                 u16dqs1_offset_neg = 0x21;
    else if(u16dqs1_offset_neg == 0x1)                                                 u16dqs1_offset_neg = 0x22;
    else if(u16dqs1_offset_neg == 0x0)                                                 u16dqs1_offset_neg = 0x23;
    else                                                                               u16dqs1_offset_neg = u16dqs1_offset_neg+3;


  //wriu -w 0x110d94  0xreg_rdata
  //MHal_MIU_WritReg16(u16RegMiuAtop, 0xa6, u16RegVal0);
    MHal_MIU_WritReg16(u16RegMiuAtop, 0xa6, (u16dqs1_offset_neg<<8) | u16dqs0_offset_neg);


	// rriu -c 0x110dc4 2 //reg_rdata
    u16RegVal0 = MHal_MIU_ReadReg16(u16RegMiuAtop, 0xc4);
    u16dqs2_offset_neg = u16RegVal0 & 0x00ff;
    u16dqs3_offset_neg = (u16RegVal0 & 0xff00) >> 8;
    if    ((u16dqs2_offset_neg >= 0x2) & ((u16dqs2_offset_neg & 0x0020) == 0x0000))    u16dqs2_offset_neg = u16dqs2_offset_neg-2;
    else if(u16dqs2_offset_neg == 0x1)                                                 u16dqs2_offset_neg = 0x21;
    else if(u16dqs2_offset_neg == 0x0)                                                 u16dqs2_offset_neg = 0x22;
    else                                                                               u16dqs2_offset_neg = u16dqs2_offset_neg+2;

    if    ((u16dqs3_offset_neg >= 0x3) & ((u16dqs3_offset_neg & 0x0020) == 0x0000))    u16dqs3_offset_neg = u16dqs3_offset_neg-3;
    else if(u16dqs3_offset_neg == 0x2)                                                 u16dqs3_offset_neg = 0x21;
    else if(u16dqs3_offset_neg == 0x1)                                                 u16dqs3_offset_neg = 0x22;
    else if(u16dqs3_offset_neg == 0x0)                                                 u16dqs3_offset_neg = 0x23;
    else                                                                               u16dqs3_offset_neg = u16dqs3_offset_neg+3;


  //wriu -w 0x110d94  0xreg_rdata
  //MHal_MIU_WritReg16(u16RegMiuAtop, 0xa4, u16RegVal0);
    MHal_MIU_WritReg16(u16RegMiuAtop, 0xa4, (u16dqs3_offset_neg<<8) | u16dqs2_offset_neg);


}
void RX_DQSM_ph_update(u16 u16RegMiuDtop, u16 u16RegMiuDtopE, u16 u16RegMiuAtop, u16 u16RegMiuAtop_E, u16 sub0_u16RegMiuArb, u16 sub1_u16RegMiuArb)
{
	  u16 u16RegVal0;

    //-----------------------------------------------------------
    //Read DQSM phase result (low bound + offset) & write to REGs
    //-----------------------------------------------------------
    u16 u16Dqsm0_rlt;
    u16 u16Dqsm1_rlt;
    u16 u16Dqsm2_rlt;
    u16 u16Dqsm3_rlt;

    u16RegVal0 = MHal_MIU_ReadReg16(sub0_u16RegMiuArb, 0x78);

    MHal_MIU_WritReg16(sub0_u16RegMiuArb, 0x7C, 0x9008);
    delayus_ddr(1);
    u16Dqsm0_rlt = MHal_MIU_ReadReg16(sub1_u16RegMiuArb, 0x7E);  //reg_rdata = dqsm0_result

    MHal_MIU_WritReg16(sub0_u16RegMiuArb, 0x7C, 0x9009);
    delayus_ddr(1);
    u16Dqsm1_rlt = MHal_MIU_ReadReg16(sub1_u16RegMiuArb, 0x7E);  //reg_rdata = dqsm1_result

    MHal_MIU_WritReg16(sub0_u16RegMiuArb, 0x7C, 0x900A);
    delayus_ddr(1);
    u16Dqsm2_rlt = MHal_MIU_ReadReg16(sub1_u16RegMiuArb, 0x7E);  //reg_rdata = dqsm2_result

    MHal_MIU_WritReg16(sub0_u16RegMiuArb, 0x7C, 0x900B);
    delayus_ddr(1);
    u16Dqsm3_rlt = MHal_MIU_ReadReg16(sub1_u16RegMiuArb, 0x7E);  //reg_rdata = dqsm3_result

    //---------------
    //Set DQSM phase
    //---------------
    MHal_MIU_WritReg16(u16RegMiuAtop_E, 0x60, ((MHal_MIU_ReadReg16(u16RegMiuAtop_E, 0x60) & 0xFFF0) | ((u16Dqsm0_rlt & 0x000F))));   //[3:0]   = dqsm0_result[3:0]
    MHal_MIU_WritReg16(u16RegMiuAtop_E, 0x60, ((MHal_MIU_ReadReg16(u16RegMiuAtop_E, 0x60) & 0xF0FF) | ((u16Dqsm1_rlt & 0x000F)<<8)));  //[11:8]  = dqsm1_result[3:0]
if( ! ((MHal_MIU_ReadReg16(u16RegMiuDtopE, 0x20) & 0x030f) == 0x0004)  ) //if not DDR4 & only 1 word
{    
    MHal_MIU_WritReg16(u16RegMiuAtop_E, 0x62, ((MHal_MIU_ReadReg16(u16RegMiuAtop_E, 0x62) & 0xFFF0) | ((u16Dqsm2_rlt & 0x000F))));   //[3:0]   = dqsm2_result[3:0]
    MHal_MIU_WritReg16(u16RegMiuAtop_E, 0x62, ((MHal_MIU_ReadReg16(u16RegMiuAtop_E, 0x62) & 0xF0FF) | ((u16Dqsm3_rlt & 0x000F)<<8)));  //[11:8]  = dqsm3_result[3:0]
}
    //--------------
    //Set DQSM skew offset
    //--------------
    MHal_MIU_WritReg16(u16RegMiuAtop_E, 0xF0, 0x0000); //dqsm offset = 0x0000


    //--------------
    //Set DQSM skew
    //--------------
    MHal_MIU_WritReg16(u16RegMiuAtop, 0xF0, ((MHal_MIU_ReadReg16(u16RegMiuAtop, 0xF0) & 0xFFF0) | ((u16Dqsm0_rlt & 0x00F0)>>4)));  //[3:0]   = dqsm0_result[7:4]
    MHal_MIU_WritReg16(u16RegMiuAtop, 0xF0, ((MHal_MIU_ReadReg16(u16RegMiuAtop, 0xF0) & 0xFF0F) | (u16Dqsm1_rlt & 0x00F0)));       //[7:4]   = dqsm1_result[7:4]
    MHal_MIU_WritReg16(u16RegMiuAtop, 0xF0, ((MHal_MIU_ReadReg16(u16RegMiuAtop, 0xF0) & 0xF0FF) | ((u16Dqsm2_rlt & 0x00F0)<<4)));  //[11:8]  = dqsm2_result[7:4]
    MHal_MIU_WritReg16(u16RegMiuAtop, 0xF0, ((MHal_MIU_ReadReg16(u16RegMiuAtop, 0xF0) & 0x0FFF) | ((u16Dqsm3_rlt & 0x00F0)<<8)));  //[15:12] = dqsm3_result[7:4]

    //--------------
    //Set DQSM dly
    //--------------
    MHal_MIU_WritReg16(u16RegMiuAtop, 0x0E, ((MHal_MIU_ReadReg16(u16RegMiuAtop, 0x0E) & 0xFFC1) | ((u16Dqsm0_rlt & 0x1F00)>>7)));   //[5:1]   = dqsm0_result[12:8]

}

void RX_DQSM_ph_update_swap(u16 u16RegMiuDtop, u16 u16RegMiuDtopE, u16 u16RegMiuAtop, u16 u16RegMiuAtop_E, u16 sub0_u16RegMiuArb, u16 sub1_u16RegMiuArb)
{
	  u16 u16RegVal0;

    //-----------------------------------------------------------
    //Read DQSM phase result (low bound + offset) & write to REGs
    //-----------------------------------------------------------
    u16 u16Dqsm0_rlt;
    u16 u16Dqsm1_rlt;
    u16 u16Dqsm2_rlt;
    u16 u16Dqsm3_rlt;

    u16RegVal0 = MHal_MIU_ReadReg16(sub0_u16RegMiuArb, 0x78);

    MHal_MIU_WritReg16(sub0_u16RegMiuArb, 0x7C, 0x9008);
    delayus_ddr(1);
    u16Dqsm0_rlt = MHal_MIU_ReadReg16(sub1_u16RegMiuArb, 0x7E);  //reg_rdata = dqsm0_result

    MHal_MIU_WritReg16(sub0_u16RegMiuArb, 0x7C, 0x9009);
    delayus_ddr(1);
    u16Dqsm1_rlt = MHal_MIU_ReadReg16(sub1_u16RegMiuArb, 0x7E);  //reg_rdata = dqsm1_result

    MHal_MIU_WritReg16(sub0_u16RegMiuArb, 0x7C, 0x900A);
    delayus_ddr(1);
    u16Dqsm2_rlt = MHal_MIU_ReadReg16(sub1_u16RegMiuArb, 0x7E);  //reg_rdata = dqsm2_result

    MHal_MIU_WritReg16(sub0_u16RegMiuArb, 0x7C, 0x900B);
    delayus_ddr(1);
    u16Dqsm3_rlt = MHal_MIU_ReadReg16(sub1_u16RegMiuArb, 0x7E);  //reg_rdata = dqsm3_result

    //---------------
    //Set DQSM phase
    //---------------
    MHal_MIU_WritReg16(u16RegMiuAtop_E, 0x62, ((MHal_MIU_ReadReg16(u16RegMiuAtop_E, 0x60) & 0xFFF0) | ((u16Dqsm0_rlt & 0x000F))));   //[3:0]   = dqsm0_result[3:0]
    MHal_MIU_WritReg16(u16RegMiuAtop_E, 0x62, ((MHal_MIU_ReadReg16(u16RegMiuAtop_E, 0x60) & 0xF0FF) | ((u16Dqsm1_rlt & 0x000F)<<8)));  //[11:8]  = dqsm1_result[3:0]
if( ! ((MHal_MIU_ReadReg16(u16RegMiuDtopE, 0x20) & 0x030f) == 0x0004)  ) //if not DDR4 & only 1 word
{ 
    MHal_MIU_WritReg16(u16RegMiuAtop_E, 0x60, ((MHal_MIU_ReadReg16(u16RegMiuAtop_E, 0x62) & 0xFFF0) | ((u16Dqsm2_rlt & 0x000F))));   //[3:0]   = dqsm2_result[3:0]
    MHal_MIU_WritReg16(u16RegMiuAtop_E, 0x60, ((MHal_MIU_ReadReg16(u16RegMiuAtop_E, 0x62) & 0xF0FF) | ((u16Dqsm3_rlt & 0x000F)<<8)));  //[11:8]  = dqsm3_result[3:0]
}
    //--------------
    //Set DQSM skew offset
    //--------------
    MHal_MIU_WritReg16(u16RegMiuAtop_E, 0xF0, 0x0000); //dqsm offset = 0x0000


    //--------------
    //Set DQSM skew
    //--------------
    MHal_MIU_WritReg16(u16RegMiuAtop, 0xF0, ((MHal_MIU_ReadReg16(u16RegMiuAtop, 0xF0) & 0xFFF0) | ((u16Dqsm2_rlt & 0x00F0)>>4)));  //[3:0]   = dqsm0_result[7:4]
    MHal_MIU_WritReg16(u16RegMiuAtop, 0xF0, ((MHal_MIU_ReadReg16(u16RegMiuAtop, 0xF0) & 0xFF0F) | (u16Dqsm3_rlt & 0x00F0)));       //[7:4]   = dqsm1_result[7:4]
    MHal_MIU_WritReg16(u16RegMiuAtop, 0xF0, ((MHal_MIU_ReadReg16(u16RegMiuAtop, 0xF0) & 0xF0FF) | ((u16Dqsm0_rlt & 0x00F0)<<4)));  //[11:8]  = dqsm2_result[7:4]
    MHal_MIU_WritReg16(u16RegMiuAtop, 0xF0, ((MHal_MIU_ReadReg16(u16RegMiuAtop, 0xF0) & 0x0FFF) | ((u16Dqsm1_rlt & 0x00F0)<<8)));  //[15:12] = dqsm3_result[7:4]

    //--------------
    //Set DQSM dly
    //--------------
    MHal_MIU_WritReg16(u16RegMiuAtop, 0x0E, ((MHal_MIU_ReadReg16(u16RegMiuAtop, 0x0E) & 0xFFC1) | ((u16Dqsm0_rlt & 0x1F00)>>7)));   //[5:1]   = dqsm0_result[12:8]

}

void RX_DQSM_ph_update_DDR4(u16 u16RegMiuDtop, u16 u16RegMiuDtopE, u16 u16RegMiuAtop, u16 u16RegMiuAtop_E, u16 sub0_u16RegMiuArb, u16 sub1_u16RegMiuArb)
{
	  u16 u16RegVal0;

    //-----------------------------------------------------------
    //Read DQSM phase result (low bound + offset) & write to REGs
    //-----------------------------------------------------------
    u16 u16Dqsm0_h_bound;
    u16 u16Dqsm1_h_bound;
    u16 u16Dqsm2_h_bound;
    u16 u16Dqsm3_h_bound;
    u16 u16Dqsm0_rlt_Weighted;
    u16 u16Dqsm1_rlt_Weighted;
    u16 u16Dqsm2_rlt_Weighted;
    u16 u16Dqsm3_rlt_Weighted; 
	
	u16 min_rlt_Weighted; 
	
	u16 u16Dqsm0_rlt_Weighted_trunc;
	u16 u16Dqsm1_rlt_Weighted_trunc;
    u16 u16Dqsm2_rlt_Weighted_trunc;
    u16 u16Dqsm3_rlt_Weighted_trunc;	
	
    u16 u16Dqsm0_rlt;
    u16 u16Dqsm1_rlt;
    u16 u16Dqsm2_rlt;
    u16 u16Dqsm3_rlt;

    u16RegVal0 = MHal_MIU_ReadReg16(sub0_u16RegMiuArb, 0x78);

    MHal_MIU_WritReg16(sub0_u16RegMiuArb, 0x7C, 0x9004);
    delayus_ddr(1);
    u16Dqsm0_h_bound = MHal_MIU_ReadReg16(sub1_u16RegMiuArb, 0x7E);  //reg_rdata = dqsm0_result

    MHal_MIU_WritReg16(sub0_u16RegMiuArb, 0x7C, 0x9005);
    delayus_ddr(1);
    u16Dqsm1_h_bound = MHal_MIU_ReadReg16(sub1_u16RegMiuArb, 0x7E);  //reg_rdata = dqsm1_result

    MHal_MIU_WritReg16(sub0_u16RegMiuArb, 0x7C, 0x9006);
    delayus_ddr(1);
    u16Dqsm2_h_bound = MHal_MIU_ReadReg16(sub1_u16RegMiuArb, 0x7E);  //reg_rdata = dqsm2_result

    MHal_MIU_WritReg16(sub0_u16RegMiuArb, 0x7C, 0x9007);
    delayus_ddr(1);
    u16Dqsm3_h_bound = MHal_MIU_ReadReg16(sub1_u16RegMiuArb, 0x7E);  //reg_rdata = dqsm3_result

		u16Dqsm0_rlt_Weighted = (((u16Dqsm0_h_bound & 0x1f00) >> 8) * 20) + (((u16Dqsm0_h_bound & 0x00f0) >> 4) * 10) + (u16Dqsm0_h_bound & 0x000f) - 20;
		u16Dqsm1_rlt_Weighted = (((u16Dqsm1_h_bound & 0x1f00) >> 8) * 20) + (((u16Dqsm1_h_bound & 0x00f0) >> 4) * 10) + (u16Dqsm1_h_bound & 0x000f) - 20;
		u16Dqsm2_rlt_Weighted = (((u16Dqsm2_h_bound & 0x1f00) >> 8) * 20) + (((u16Dqsm2_h_bound & 0x00f0) >> 4) * 10) + (u16Dqsm2_h_bound & 0x000f) - 20;
		u16Dqsm3_rlt_Weighted = (((u16Dqsm3_h_bound & 0x1f00) >> 8) * 20) + (((u16Dqsm3_h_bound & 0x00f0) >> 4) * 10) + (u16Dqsm3_h_bound & 0x000f) - 20;

		min_rlt_Weighted = u16Dqsm0_rlt_Weighted;
		if      (u16Dqsm1_rlt_Weighted < min_rlt_Weighted ) min_rlt_Weighted = u16Dqsm1_rlt_Weighted;
		else if (u16Dqsm2_rlt_Weighted < min_rlt_Weighted ) min_rlt_Weighted = u16Dqsm2_rlt_Weighted;
		else if (u16Dqsm3_rlt_Weighted < min_rlt_Weighted ) min_rlt_Weighted = u16Dqsm3_rlt_Weighted;
		else                                                min_rlt_Weighted = min_rlt_Weighted;
		
		u16Dqsm0_rlt_Weighted_trunc = u16Dqsm0_rlt_Weighted - ((min_rlt_Weighted / 20) * 20);
		u16Dqsm1_rlt_Weighted_trunc = u16Dqsm1_rlt_Weighted - ((min_rlt_Weighted / 20) * 20);
		u16Dqsm2_rlt_Weighted_trunc = u16Dqsm2_rlt_Weighted - ((min_rlt_Weighted / 20) * 20);
		u16Dqsm3_rlt_Weighted_trunc = u16Dqsm3_rlt_Weighted - ((min_rlt_Weighted / 20) * 20);
		
		u16Dqsm0_rlt = ((min_rlt_Weighted / 20) << 8) | ((u16Dqsm0_rlt_Weighted_trunc / 10) << 4) | (u16Dqsm0_rlt_Weighted_trunc % 10) ;
		u16Dqsm1_rlt = ((min_rlt_Weighted / 20) << 8) | ((u16Dqsm1_rlt_Weighted_trunc / 10) << 4) | (u16Dqsm1_rlt_Weighted_trunc % 10) ;
		u16Dqsm2_rlt = ((min_rlt_Weighted / 20) << 8) | ((u16Dqsm2_rlt_Weighted_trunc / 10) << 4) | (u16Dqsm2_rlt_Weighted_trunc % 10) ;
		u16Dqsm3_rlt = ((min_rlt_Weighted / 20) << 8) | ((u16Dqsm3_rlt_Weighted_trunc / 10) << 4) | (u16Dqsm3_rlt_Weighted_trunc % 10) ;


    //---------------
    //Set DQSM phase
    //---------------
    MHal_MIU_WritReg16(u16RegMiuAtop_E, 0x60, ((MHal_MIU_ReadReg16(u16RegMiuAtop_E, 0x60) & 0xFFF0) | ((u16Dqsm0_rlt & 0x000F))));   //[3:0]   = dqsm0_result[3:0]
    MHal_MIU_WritReg16(u16RegMiuAtop_E, 0x60, ((MHal_MIU_ReadReg16(u16RegMiuAtop_E, 0x60) & 0xF0FF) | ((u16Dqsm1_rlt & 0x000F)<<8)));  //[11:8]  = dqsm1_result[3:0]
if( ! ((MHal_MIU_ReadReg16(u16RegMiuDtopE, 0x20) & 0x030f) == 0x0004)  ) //if not DDR4 & only 1 word
{    
    MHal_MIU_WritReg16(u16RegMiuAtop_E, 0x62, ((MHal_MIU_ReadReg16(u16RegMiuAtop_E, 0x62) & 0xFFF0) | ((u16Dqsm2_rlt & 0x000F))));   //[3:0]   = dqsm2_result[3:0]
    MHal_MIU_WritReg16(u16RegMiuAtop_E, 0x62, ((MHal_MIU_ReadReg16(u16RegMiuAtop_E, 0x62) & 0xF0FF) | ((u16Dqsm3_rlt & 0x000F)<<8)));  //[11:8]  = dqsm3_result[3:0]
}
    //--------------
    //Set DQSM skew offset
    //--------------
    MHal_MIU_WritReg16(u16RegMiuAtop_E, 0xF0, 0x0000); //dqsm offset = 0x0000


    //--------------
    //Set DQSM skew
    //--------------
    MHal_MIU_WritReg16(u16RegMiuAtop, 0xF0, ((MHal_MIU_ReadReg16(u16RegMiuAtop, 0xF0) & 0xFFF0) | ((u16Dqsm0_rlt & 0x00F0)>>4)));  //[3:0]   = dqsm0_result[7:4]
    MHal_MIU_WritReg16(u16RegMiuAtop, 0xF0, ((MHal_MIU_ReadReg16(u16RegMiuAtop, 0xF0) & 0xFF0F) | (u16Dqsm1_rlt & 0x00F0)));       //[7:4]   = dqsm1_result[7:4]
    MHal_MIU_WritReg16(u16RegMiuAtop, 0xF0, ((MHal_MIU_ReadReg16(u16RegMiuAtop, 0xF0) & 0xF0FF) | ((u16Dqsm2_rlt & 0x00F0)<<4)));  //[11:8]  = dqsm2_result[7:4]
    MHal_MIU_WritReg16(u16RegMiuAtop, 0xF0, ((MHal_MIU_ReadReg16(u16RegMiuAtop, 0xF0) & 0x0FFF) | ((u16Dqsm3_rlt & 0x00F0)<<8)));  //[15:12] = dqsm3_result[7:4]

    //--------------
    //Set DQSM dly
    //--------------
    MHal_MIU_WritReg16(u16RegMiuAtop, 0x0E, ((MHal_MIU_ReadReg16(u16RegMiuAtop, 0x0E) & 0xFFC1) | ((u16Dqsm0_rlt & 0x1F00)>>7)));   //[5:1]   = dqsm0_result[12:8]

}

void RX_DQSM_ph_update_DDR4_swap(u16 u16RegMiuDtop, u16 u16RegMiuDtopE, u16 u16RegMiuAtop, u16 u16RegMiuAtop_E, u16 sub0_u16RegMiuArb, u16 sub1_u16RegMiuArb)
{
	  u16 u16RegVal0;

    //-----------------------------------------------------------
    //Read DQSM phase result (low bound + offset) & write to REGs
    //-----------------------------------------------------------
    u16 u16Dqsm0_h_bound;
    u16 u16Dqsm1_h_bound;
    u16 u16Dqsm2_h_bound;
    u16 u16Dqsm3_h_bound;
    u16 u16Dqsm0_rlt_Weighted;
    u16 u16Dqsm1_rlt_Weighted;
    u16 u16Dqsm2_rlt_Weighted;
    u16 u16Dqsm3_rlt_Weighted;    
	
	u16 min_rlt_Weighted; 
		
	u16 u16Dqsm0_rlt_Weighted_trunc;
	u16 u16Dqsm1_rlt_Weighted_trunc;
    u16 u16Dqsm2_rlt_Weighted_trunc;
    u16 u16Dqsm3_rlt_Weighted_trunc;	
		
    u16 u16Dqsm0_rlt;
    u16 u16Dqsm1_rlt;
    u16 u16Dqsm2_rlt;
    u16 u16Dqsm3_rlt;

    u16RegVal0 = MHal_MIU_ReadReg16(sub0_u16RegMiuArb, 0x78);

    MHal_MIU_WritReg16(sub0_u16RegMiuArb, 0x7C, 0x9004);
    delayus_ddr(1);
    u16Dqsm0_h_bound = MHal_MIU_ReadReg16(sub1_u16RegMiuArb, 0x7E);  //reg_rdata = dqsm0_result

    MHal_MIU_WritReg16(sub0_u16RegMiuArb, 0x7C, 0x9005);
    delayus_ddr(1);
    u16Dqsm1_h_bound = MHal_MIU_ReadReg16(sub1_u16RegMiuArb, 0x7E);  //reg_rdata = dqsm1_result

    MHal_MIU_WritReg16(sub0_u16RegMiuArb, 0x7C, 0x9006);
    delayus_ddr(1);
    u16Dqsm2_h_bound = MHal_MIU_ReadReg16(sub1_u16RegMiuArb, 0x7E);  //reg_rdata = dqsm2_result

    MHal_MIU_WritReg16(sub0_u16RegMiuArb, 0x7C, 0x9007);
    delayus_ddr(1);
    u16Dqsm3_h_bound = MHal_MIU_ReadReg16(sub1_u16RegMiuArb, 0x7E);  //reg_rdata = dqsm3_result

		u16Dqsm0_rlt_Weighted = (((u16Dqsm0_h_bound & 0x1f00) >> 8) * 20) + (((u16Dqsm0_h_bound & 0x00f0) >> 4) * 10) + (u16Dqsm0_h_bound & 0x000f) - 20;
		u16Dqsm1_rlt_Weighted = (((u16Dqsm1_h_bound & 0x1f00) >> 8) * 20) + (((u16Dqsm1_h_bound & 0x00f0) >> 4) * 10) + (u16Dqsm1_h_bound & 0x000f) - 20;
		u16Dqsm2_rlt_Weighted = (((u16Dqsm2_h_bound & 0x1f00) >> 8) * 20) + (((u16Dqsm2_h_bound & 0x00f0) >> 4) * 10) + (u16Dqsm2_h_bound & 0x000f) - 20;
		u16Dqsm3_rlt_Weighted = (((u16Dqsm3_h_bound & 0x1f00) >> 8) * 20) + (((u16Dqsm3_h_bound & 0x00f0) >> 4) * 10) + (u16Dqsm3_h_bound & 0x000f) - 20;

		min_rlt_Weighted = u16Dqsm0_rlt_Weighted;
		if      (u16Dqsm1_rlt_Weighted < min_rlt_Weighted ) min_rlt_Weighted = u16Dqsm1_rlt_Weighted;
		else if (u16Dqsm2_rlt_Weighted < min_rlt_Weighted ) min_rlt_Weighted = u16Dqsm2_rlt_Weighted;
		else if (u16Dqsm3_rlt_Weighted < min_rlt_Weighted ) min_rlt_Weighted = u16Dqsm3_rlt_Weighted;
		else                                                min_rlt_Weighted = min_rlt_Weighted;
		
		u16Dqsm0_rlt_Weighted_trunc = u16Dqsm0_rlt_Weighted - ((min_rlt_Weighted / 20) * 20);
		u16Dqsm1_rlt_Weighted_trunc = u16Dqsm1_rlt_Weighted - ((min_rlt_Weighted / 20) * 20);
		u16Dqsm2_rlt_Weighted_trunc = u16Dqsm2_rlt_Weighted - ((min_rlt_Weighted / 20) * 20);
		u16Dqsm3_rlt_Weighted_trunc = u16Dqsm3_rlt_Weighted - ((min_rlt_Weighted / 20) * 20);
		
		u16Dqsm0_rlt = ((min_rlt_Weighted / 20) << 8) | ((u16Dqsm0_rlt_Weighted_trunc / 10) << 4) | (u16Dqsm0_rlt_Weighted_trunc % 10) ;
		u16Dqsm1_rlt = ((min_rlt_Weighted / 20) << 8) | ((u16Dqsm1_rlt_Weighted_trunc / 10) << 4) | (u16Dqsm1_rlt_Weighted_trunc % 10) ;
		u16Dqsm2_rlt = ((min_rlt_Weighted / 20) << 8) | ((u16Dqsm2_rlt_Weighted_trunc / 10) << 4) | (u16Dqsm2_rlt_Weighted_trunc % 10) ;
		u16Dqsm3_rlt = ((min_rlt_Weighted / 20) << 8) | ((u16Dqsm3_rlt_Weighted_trunc / 10) << 4) | (u16Dqsm3_rlt_Weighted_trunc % 10) ;


    //---------------
    //Set DQSM phase
    //---------------
    MHal_MIU_WritReg16(u16RegMiuAtop_E, 0x62, ((MHal_MIU_ReadReg16(u16RegMiuAtop_E, 0x60) & 0xFFF0) | ((u16Dqsm0_rlt & 0x000F))));   //[3:0]   = dqsm0_result[3:0]
    MHal_MIU_WritReg16(u16RegMiuAtop_E, 0x62, ((MHal_MIU_ReadReg16(u16RegMiuAtop_E, 0x60) & 0xF0FF) | ((u16Dqsm1_rlt & 0x000F)<<8)));  //[11:8]  = dqsm1_result[3:0]
if( ! ((MHal_MIU_ReadReg16(u16RegMiuDtopE, 0x20) & 0x030f) == 0x0004)  ) //if not DDR4 & only 1 word
{ 
    MHal_MIU_WritReg16(u16RegMiuAtop_E, 0x60, ((MHal_MIU_ReadReg16(u16RegMiuAtop_E, 0x62) & 0xFFF0) | ((u16Dqsm2_rlt & 0x000F))));   //[3:0]   = dqsm2_result[3:0]
    MHal_MIU_WritReg16(u16RegMiuAtop_E, 0x60, ((MHal_MIU_ReadReg16(u16RegMiuAtop_E, 0x62) & 0xF0FF) | ((u16Dqsm3_rlt & 0x000F)<<8)));  //[11:8]  = dqsm3_result[3:0]
}
    //--------------
    //Set DQSM skew offset
    //--------------
    MHal_MIU_WritReg16(u16RegMiuAtop_E, 0xF0, 0x0000); //dqsm offset = 0x0000


    //--------------
    //Set DQSM skew
    //--------------
    MHal_MIU_WritReg16(u16RegMiuAtop, 0xF0, ((MHal_MIU_ReadReg16(u16RegMiuAtop, 0xF0) & 0xFFF0) | ((u16Dqsm2_rlt & 0x00F0)>>4)));  //[3:0]   = dqsm0_result[7:4]
    MHal_MIU_WritReg16(u16RegMiuAtop, 0xF0, ((MHal_MIU_ReadReg16(u16RegMiuAtop, 0xF0) & 0xFF0F) | (u16Dqsm3_rlt & 0x00F0)));       //[7:4]   = dqsm1_result[7:4]
    MHal_MIU_WritReg16(u16RegMiuAtop, 0xF0, ((MHal_MIU_ReadReg16(u16RegMiuAtop, 0xF0) & 0xF0FF) | ((u16Dqsm0_rlt & 0x00F0)<<4)));  //[11:8]  = dqsm2_result[7:4]
    MHal_MIU_WritReg16(u16RegMiuAtop, 0xF0, ((MHal_MIU_ReadReg16(u16RegMiuAtop, 0xF0) & 0x0FFF) | ((u16Dqsm1_rlt & 0x00F0)<<8)));  //[15:12] = dqsm3_result[7:4]

    //--------------
    //Set DQSM dly
    //--------------
    MHal_MIU_WritReg16(u16RegMiuAtop, 0x0E, ((MHal_MIU_ReadReg16(u16RegMiuAtop, 0x0E) & 0xFFC1) | ((u16Dqsm0_rlt & 0x1F00)>>7)));   //[5:1]   = dqsm0_result[12:8]

}


void delayus_ddr(u32 us)
{
    u16 u16RegVal0;

    u16RegVal0 = ((us* 12) & 0xffff);
    MHal_MIU_WritReg16(0x30, 0x24, u16RegVal0);

    u16RegVal0 = ((us* 12) >> 16);
    MHal_MIU_WritReg16(0x30, 0x26, u16RegVal0);

    u16RegVal0 = 0x0002;
    MHal_MIU_WritReg16(0x30, 0x20, u16RegVal0);

    do{
        u16RegVal0 = MHal_MIU_ReadReg16(0x30, 0x22);
    }while((u16RegVal0 & 0x0001) == 0);
}

static void DQSM_train_MPR(u16 u16RegMiuAtop, u16 u16RegMiuAtop_E, u16 u16RegMiuDtop, u16 u16RegMiuDtop_E)
{
    u16 u16Org_dqsm_dly;
    u16 u16Org_dqsm_skew0;
    u16 u16Org_dqsm_skew1;
    u16 u16Org_dqsm_skew2;
    u16 u16Org_dqsm_skew3;
    u16 u16Org_dqsm_skew_offset0;
    u16 u16Org_dqsm_skew_offset1;
    u16 u16Org_dqsm_skew_offset2;
    u16 u16Org_dqsm_skew_offset3;
    u16 u16Org_dqsm_ph0;
    u16 u16Org_dqsm_ph1;
    u16 u16Org_dqsm_ph2;
    u16 u16Org_dqsm_ph3;
    u16 u16Org_dqsm_ph_all0;
    u16 u16Org_dqsm_ph_all1;
    u16 u16Org_dqsm_ph_all2;
    u16 u16Org_dqsm_ph_all3;
    u16 u16RegVal_min;
    u16 u16RegVal_max;
    u16 u16RegVal_pass_min0;
    u16 u16RegVal_pass_min1;
    u16 u16RegVal_pass_min2;
    u16 u16RegVal_pass_min3;
    u16 u16RegVal_pass_max0;
    u16 u16RegVal_pass_max1;
    u16 u16RegVal_pass_max2;
    u16 u16RegVal_pass_max3;
    u16 u16RegVal_pass_center0;
    u16 u16RegVal_pass_center1;
    u16 u16RegVal_pass_center2;
    u16 u16RegVal_pass_center3;
    u16 u16RegVal_min_determined0 = 0;
    u16 u16RegVal_min_determined1 = 0;
    u16 u16RegVal_min_determined2 = 0;
    u16 u16RegVal_min_determined3 = 0;
    u16 u16RegVal_pass_cont_cnt0 = 0;
    u16 u16RegVal_pass_cont_cnt1 = 0;
    u16 u16RegVal_pass_cont_cnt2 = 0;
    u16 u16RegVal_pass_cont_cnt3 = 0;
    u16 u16RegVal;
    u16 i = 0;
    u16 j = 0;

    u16 skew_num = 2;
    u16 ph_num = 10;
    //_PUTS("Traning DQSM\n");

    if((MHal_MIU_ReadReg16(u16RegMiuDtop, 0x02) & 0x0300) == 0x0200 ) // 4X mode
    {
        skew_num = 2;
        ph_num = 10;
    }
    else
    {
   	skew_num = 4;
        ph_num = 10;
    }

    u16Org_dqsm_dly = (MHal_MIU_ReadReg16(u16RegMiuAtop,0x0e)&0x003e)>>1;
    u16Org_dqsm_skew0 = (MHal_MIU_ReadReg16(u16RegMiuAtop,0xf0)&0x000f);
    u16Org_dqsm_skew1 = (MHal_MIU_ReadReg16(u16RegMiuAtop,0xf0)&0x00f0)>>4;
    u16Org_dqsm_skew2 = (MHal_MIU_ReadReg16(u16RegMiuAtop,0xf0)&0x0f00)>>8;
    u16Org_dqsm_skew3 = (MHal_MIU_ReadReg16(u16RegMiuAtop,0xf0)&0xf000)>>12;
    u16Org_dqsm_skew_offset0 = (MHal_MIU_ReadReg16(u16RegMiuAtop_E,0xf0)&0x000f);
    u16Org_dqsm_skew_offset1 = (MHal_MIU_ReadReg16(u16RegMiuAtop_E,0xf0)&0x00f0)>>4;
    u16Org_dqsm_skew_offset2 = (MHal_MIU_ReadReg16(u16RegMiuAtop_E,0xf0)&0x0f00)>>8;
    u16Org_dqsm_skew_offset3 = (MHal_MIU_ReadReg16(u16RegMiuAtop_E,0xf0)&0xf000)>>12;
    u16Org_dqsm_ph0 = (MHal_MIU_ReadReg16(u16RegMiuAtop_E,0x60)&0x000f);
    u16Org_dqsm_ph1 = (MHal_MIU_ReadReg16(u16RegMiuAtop_E,0x60)&0x0f00)>>8;
    u16Org_dqsm_ph2 = (MHal_MIU_ReadReg16(u16RegMiuAtop_E,0x62)&0x000f);
    u16Org_dqsm_ph3 = (MHal_MIU_ReadReg16(u16RegMiuAtop_E,0x62)&0x0f00)>>8;

    u16Org_dqsm_ph_all0 = (u16Org_dqsm_dly*skew_num + u16Org_dqsm_skew0 + u16Org_dqsm_skew_offset0)*ph_num + u16Org_dqsm_ph0;
    u16Org_dqsm_ph_all1	= (u16Org_dqsm_dly*skew_num + u16Org_dqsm_skew1 + u16Org_dqsm_skew_offset1)*ph_num + u16Org_dqsm_ph1;
    u16Org_dqsm_ph_all2	= (u16Org_dqsm_dly*skew_num + u16Org_dqsm_skew2 + u16Org_dqsm_skew_offset2)*ph_num + u16Org_dqsm_ph2;
    u16Org_dqsm_ph_all3	= (u16Org_dqsm_dly*skew_num + u16Org_dqsm_skew3 + u16Org_dqsm_skew_offset3)*ph_num + u16Org_dqsm_ph3;

    u16RegVal_min = u16Org_dqsm_ph_all0;
    u16RegVal_max = u16Org_dqsm_ph_all0;
    if(u16RegVal_min >= u16Org_dqsm_ph_all1){u16RegVal_min = u16Org_dqsm_ph_all1;}
    if(u16RegVal_min >= u16Org_dqsm_ph_all2){u16RegVal_min = u16Org_dqsm_ph_all2;}
    if(u16RegVal_min >= u16Org_dqsm_ph_all3){u16RegVal_min = u16Org_dqsm_ph_all3;}

    if(u16RegVal_max <= u16Org_dqsm_ph_all1){u16RegVal_max = u16Org_dqsm_ph_all1;}
    if(u16RegVal_max <= u16Org_dqsm_ph_all2){u16RegVal_max = u16Org_dqsm_ph_all2;}
    if(u16RegVal_max <= u16Org_dqsm_ph_all3){u16RegVal_max = u16Org_dqsm_ph_all3;}

    u16RegVal_min_determined0	= 0;
    u16RegVal_min_determined1	= 0;
    u16RegVal_min_determined2	= 0;
    u16RegVal_min_determined3	= 0;
    u16RegVal_pass_min0 = u16RegVal_min-2*ph_num;
    u16RegVal_pass_min1 = u16RegVal_min-2*ph_num;
    u16RegVal_pass_min2 = u16RegVal_min-2*ph_num;
    u16RegVal_pass_min3 = u16RegVal_min-2*ph_num;
    u16RegVal_pass_max0 = u16RegVal_min-2*ph_num;
    u16RegVal_pass_max1 = u16RegVal_min-2*ph_num;
    u16RegVal_pass_max2 = u16RegVal_min-2*ph_num;
    u16RegVal_pass_max3 = u16RegVal_min-2*ph_num;

    MHal_MIU_WritReg16(u16RegMiuAtop_E, 0xf0, 0x0000 ); //skew offset need to be 0

    MHal_MIU_WritReg16(u16RegMiuDtop_E, 0x14, (MHal_MIU_ReadReg16(u16RegMiuDtop_E, 0x14) | 0x0001)); //[00] : reg_auto_ref_off = 1
    MHal_MIU_WritReg16(u16RegMiuDtop  , 0x06, (MHal_MIU_ReadReg16(u16RegMiuDtop, 0x06) | 0x1000)); //[12] : reg_cke_always_on = 1



    single_cmd(u16RegMiuDtop_E, 0x0400, 0x04); //Pre-charge all command
    delayus_ddr(1); //wait 1ms

    single_cmd(u16RegMiuDtop_E, 0x7004, 0x00); //{3'b011,mpr_mode,11'h004}
    delayus_ddr(1); //wait 1ms

    MHal_MIU_WritReg16(u16RegMiuDtop, 0xd6, (MHal_MIU_ReadReg16(u16RegMiuDtop, 0xd6) | 0x0001) ); //[00] : enable MPR

    MHal_MIU_WritReg16(u16RegMiuDtop, 0xe0, 0x0100);
    MHal_MIU_WritReg16(u16RegMiuDtop, 0xe2, 0x0001);
    MHal_MIU_WritReg16(u16RegMiuDtop, 0xe4, 0x1001);

    for(j = u16RegVal_min-2*ph_num; j <= u16RegVal_max+2*ph_num; j++)
    {

        MHal_MIU_WritReg16(u16RegMiuDtop, 0xe0, 0x0100);
        MHal_MIU_WritReg16(u16RegMiuAtop, 0x0e, (((j/skew_num/ph_num)<<1 )& 0x003e) | (MHal_MIU_ReadReg16(u16RegMiuAtop, 0x0e) & 0xffc1) );   //set delay
        MHal_MIU_WritReg16(u16RegMiuAtop, 0xf0, ((((j%(skew_num*ph_num))/ph_num) )& 0x000f) | (MHal_MIU_ReadReg16(u16RegMiuAtop, 0xf0) & 0xfff0) );   //set skew0
        MHal_MIU_WritReg16(u16RegMiuAtop, 0xf0, ((((j%(skew_num*ph_num))/ph_num)<<4 )& 0x00f0) | (MHal_MIU_ReadReg16(u16RegMiuAtop, 0xf0) & 0xff0f) );   //set skew1
        MHal_MIU_WritReg16(u16RegMiuAtop, 0xf0, ((((j%(skew_num*ph_num))/ph_num)<<8 )& 0x0f00) | (MHal_MIU_ReadReg16(u16RegMiuAtop, 0xf0) & 0xf0ff) );   //set skew2
        MHal_MIU_WritReg16(u16RegMiuAtop, 0xf0, ((((j%(skew_num*ph_num))/ph_num)<<12)& 0xf000) | (MHal_MIU_ReadReg16(u16RegMiuAtop, 0xf0) & 0x0fff) );   //set skew3
        MHal_MIU_WritReg16(u16RegMiuAtop_E, 0x60, (((j%ph_num)    )& 0x000f) | (MHal_MIU_ReadReg16(u16RegMiuAtop_E, 0x60) & 0xfff0) );   //set ph0
        MHal_MIU_WritReg16(u16RegMiuAtop_E, 0x60, (((j%ph_num)<<8 )& 0x0f00) | (MHal_MIU_ReadReg16(u16RegMiuAtop_E, 0x60) & 0xf0ff) );   //set ph1
        MHal_MIU_WritReg16(u16RegMiuAtop_E, 0x62, (((j%ph_num)    )& 0x000f) | (MHal_MIU_ReadReg16(u16RegMiuAtop_E, 0x62) & 0xfff0) );   //set ph2
        MHal_MIU_WritReg16(u16RegMiuAtop_E, 0x62, (((j%ph_num)<<8 )& 0x0f00) | (MHal_MIU_ReadReg16(u16RegMiuAtop_E, 0x62) & 0xf0ff) );   //set ph3
        delayus_ddr(1);

        MHal_MIU_WritReg16(u16RegMiuAtop, 0x1c, (MHal_MIU_ReadReg16(u16RegMiuAtop, 0x1c) & 0xfffd)); //reset rx fifo
        MHal_MIU_WritReg16(u16RegMiuAtop, 0x1c, (MHal_MIU_ReadReg16(u16RegMiuAtop, 0x1c) | 0x0002)); //reset rx fifo
        MHal_MIU_WritReg16(u16RegMiuAtop, 0x1c, (MHal_MIU_ReadReg16(u16RegMiuAtop, 0x1c) & 0xfffd)); //reset rx fifo

        MHal_MIU_WritReg16(u16RegMiuAtop, 0x1e, 0x0005); //push butt
        MHal_MIU_WritReg16(u16RegMiuAtop, 0x1e, 0x000f); //push butt
        MHal_MIU_WritReg16(u16RegMiuAtop, 0x1e, 0x0005); //push butt
        delayus_ddr(1);

        MHal_MIU_WritReg16(u16RegMiuDtop, 0xe0, 0x0101); //enable BIST

        while ((MHal_MIU_ReadReg16(u16RegMiuDtop, 0xe0) & 0x8000) != 0x8000); // wait for BIST finish

        if ( (MHal_MIU_ReadReg16(u16RegMiuDtop, 0xa0) & 0x00ff) == 0x0000) //byte0 pass or not //pass
        {
            u16RegVal_pass_cont_cnt0 = u16RegVal_pass_cont_cnt0+1;
            if( (u16RegVal_pass_cont_cnt0 >=3) & (u16RegVal_min_determined0 ==0))
            {
	        u16RegVal_min_determined0 = 1;
	        u16RegVal_pass_min0 = j-2;
            }
        }
        else //fail
        {
            if(u16RegVal_pass_cont_cnt0 >=5)  // pass window must >= 5 phase
            {
                u16RegVal_pass_max0 = j-1;
            }
            u16RegVal_pass_cont_cnt0 = 0;
        }
        if ( (MHal_MIU_ReadReg16(u16RegMiuDtop, 0xa0) & 0xff00) == 0x0000) //byte1 pass or not //pass
        {
            u16RegVal_pass_cont_cnt1 = u16RegVal_pass_cont_cnt1+1;
            if( (u16RegVal_pass_cont_cnt1 >=3) & (u16RegVal_min_determined1 ==0))
            {
                u16RegVal_min_determined1 = 1;
                u16RegVal_pass_min1 = j-2;
            }
        }
        else //fail
        {
            if(u16RegVal_pass_cont_cnt1 >=5)  // pass window must >= 5 phase
            {
                u16RegVal_pass_max1 = j-1;
            }
            u16RegVal_pass_cont_cnt1 = 0;
        }

        if ( (MHal_MIU_ReadReg16(u16RegMiuDtop, 0xa2) & 0x00ff) == 0x0000) //byte2 pass or not //pass
        {
            u16RegVal_pass_cont_cnt2 = u16RegVal_pass_cont_cnt2+1;
            if( (u16RegVal_pass_cont_cnt2 >=3) & (u16RegVal_min_determined2 ==0))
            {
                u16RegVal_min_determined2 = 1;
                u16RegVal_pass_min2 = j-2;
            }
        }
        else //fail
        {
            if(u16RegVal_pass_cont_cnt2 >=5)  // pass window must >= 5 phase
            {
                u16RegVal_pass_max2 = j-1;
            }
            u16RegVal_pass_cont_cnt2 = 0;
        }
        if ( (MHal_MIU_ReadReg16(u16RegMiuDtop, 0xa2) & 0xff00) == 0x0000) //byte3 pass or not //pass
        {
            u16RegVal_pass_cont_cnt3 = u16RegVal_pass_cont_cnt3+1;
            if( (u16RegVal_pass_cont_cnt3 >=3) & (u16RegVal_min_determined3 ==0))
            {
                u16RegVal_min_determined3 = 1;
                u16RegVal_pass_min3 = j-2;
            }
        }
        else //fail
        {
            if(u16RegVal_pass_cont_cnt3 >=5)  // pass window must >= 5 phase
            {
                u16RegVal_pass_max3 = j-1;
            }
            u16RegVal_pass_cont_cnt3 = 0;
        }
    }

    single_cmd(u16RegMiuDtop_E, 0x6000, 0x00); //program MR3 by MRX (disable MPR)
    delayus_ddr(1); //wait 1ms

		MHal_MIU_WritReg16(u16RegMiuDtop, 0xd6, (MHal_MIU_ReadReg16(u16RegMiuDtop, 0xd6) & 0xfffe) ); //[00] : disable MPR

    MHal_MIU_WritReg16(u16RegMiuDtop, 0xe0, 0x0000); //disable BIST
    MHal_MIU_WritReg16(u16RegMiuAtop, 0x1c, (MHal_MIU_ReadReg16(u16RegMiuAtop, 0x1c) & 0xfffd)); //reset rx fifo
    MHal_MIU_WritReg16(u16RegMiuAtop, 0x1c, (MHal_MIU_ReadReg16(u16RegMiuAtop, 0x1c) | 0x0002)); //reset rx fifo
    MHal_MIU_WritReg16(u16RegMiuAtop, 0x1c, (MHal_MIU_ReadReg16(u16RegMiuAtop, 0x1c) & 0xfffd)); //reset rx fifo

    MHal_MIU_WritReg16(u16RegMiuAtop, 0x1e, 0x0005); //push butt
    MHal_MIU_WritReg16(u16RegMiuAtop, 0x1e, 0x000f); //push butt
    MHal_MIU_WritReg16(u16RegMiuAtop, 0x1e, 0x0005); //push butt
    delayus_ddr(1);

    u16RegVal_pass_center0 = (u16RegVal_pass_min0 + u16RegVal_pass_max0)/2;
    u16RegVal_pass_center1 = (u16RegVal_pass_min1 + u16RegVal_pass_max1)/2;
    u16RegVal_pass_center2 = (u16RegVal_pass_min2 + u16RegVal_pass_max2)/2;
    u16RegVal_pass_center3 = (u16RegVal_pass_min3 + u16RegVal_pass_max3)/2;

    u16RegVal_min = u16RegVal_pass_center0;
    if(u16RegVal_min >= u16RegVal_pass_center1){u16RegVal_min = u16RegVal_pass_center1;}
    if(u16RegVal_min >= u16RegVal_pass_center2){u16RegVal_min = u16RegVal_pass_center2;}
    if(u16RegVal_min >= u16RegVal_pass_center3){u16RegVal_min = u16RegVal_pass_center3;}

    u16RegVal = u16RegVal_min/skew_num/ph_num;
    MHal_MIU_WritReg16(u16RegMiuAtop, 0x0e, ((u16RegVal<<1)& 0x003e) | (MHal_MIU_ReadReg16(u16RegMiuAtop, 0x0e) & 0xffc1) );
    MHal_MIU_WritReg16(u16RegMiuAtop, 0xf0, ((((u16RegVal_pass_center0 - u16RegVal*skew_num*ph_num)/ph_num)     )& 0x000f) | (MHal_MIU_ReadReg16(u16RegMiuAtop, 0xf0) & 0xfff0) );
    MHal_MIU_WritReg16(u16RegMiuAtop, 0xf0, ((((u16RegVal_pass_center1 - u16RegVal*skew_num*ph_num)/ph_num)<< 4 )& 0x00f0) | (MHal_MIU_ReadReg16(u16RegMiuAtop, 0xf0) & 0xff0f) );
    MHal_MIU_WritReg16(u16RegMiuAtop, 0xf0, ((((u16RegVal_pass_center2 - u16RegVal*skew_num*ph_num)/ph_num)<< 8 )& 0x0f00) | (MHal_MIU_ReadReg16(u16RegMiuAtop, 0xf0) & 0xf0ff) );
    MHal_MIU_WritReg16(u16RegMiuAtop, 0xf0, ((((u16RegVal_pass_center3 - u16RegVal*skew_num*ph_num)/ph_num)<< 12)& 0xf000) | (MHal_MIU_ReadReg16(u16RegMiuAtop, 0xf0) & 0x0fff) );
    MHal_MIU_WritReg16(u16RegMiuAtop_E, 0x60, (((u16RegVal_pass_center0%ph_num)     )& 0x000f) | (MHal_MIU_ReadReg16(u16RegMiuAtop_E, 0x60) & 0xfff0) );
    MHal_MIU_WritReg16(u16RegMiuAtop_E, 0x60, (((u16RegVal_pass_center1%ph_num)<< 8 )& 0x0f00) | (MHal_MIU_ReadReg16(u16RegMiuAtop_E, 0x60) & 0xf0ff) );
    MHal_MIU_WritReg16(u16RegMiuAtop_E, 0x62, (((u16RegVal_pass_center2%ph_num)     )& 0x000f) | (MHal_MIU_ReadReg16(u16RegMiuAtop_E, 0x62) & 0xfff0) );
    MHal_MIU_WritReg16(u16RegMiuAtop_E, 0x62, (((u16RegVal_pass_center3%ph_num)<< 8 )& 0x0f00) | (MHal_MIU_ReadReg16(u16RegMiuAtop_E, 0x62) & 0xf0ff) );
}
static void DQSM_train_BIST(u16 u16RegMiuAtop, u16 u16RegMiuAtop_E, u16 u16RegMiuDtop, u16 u16RegMiuDtop_E)
{
    u16 u16Org_dqsm_dly;
    u16 u16Org_dqsm_skew0;
    u16 u16Org_dqsm_skew1;
    u16 u16Org_dqsm_skew2;
    u16 u16Org_dqsm_skew3;
    u16 u16Org_dqsm_skew_offset0;
    u16 u16Org_dqsm_skew_offset1;
    u16 u16Org_dqsm_skew_offset2;
    u16 u16Org_dqsm_skew_offset3;
    u16 u16Org_dqsm_ph0;
    u16 u16Org_dqsm_ph1;
    u16 u16Org_dqsm_ph2;
    u16 u16Org_dqsm_ph3;
    u16 u16Org_dqsm_ph_all0;
    u16 u16Org_dqsm_ph_all1;
    u16 u16Org_dqsm_ph_all2;
    u16 u16Org_dqsm_ph_all3;
    u16 u16RegVal_min;
    u16 u16RegVal_max;
    u16 u16RegVal_pass_min0;
    u16 u16RegVal_pass_min1;
    u16 u16RegVal_pass_min2;
    u16 u16RegVal_pass_min3;
    u16 u16RegVal_pass_max0;
    u16 u16RegVal_pass_max1;
    u16 u16RegVal_pass_max2;
    u16 u16RegVal_pass_max3;
    u16 u16RegVal_pass_center0;
    u16 u16RegVal_pass_center1;
    u16 u16RegVal_pass_center2;
    u16 u16RegVal_pass_center3;
    u16 u16RegVal_min_determined0 = 0;
    u16 u16RegVal_min_determined1 = 0;
    u16 u16RegVal_min_determined2 = 0;
    u16 u16RegVal_min_determined3 = 0;
    u16 u16RegVal_pass_cont_cnt0 = 0;
    u16 u16RegVal_pass_cont_cnt1 = 0;
    u16 u16RegVal_pass_cont_cnt2 = 0;
    u16 u16RegVal_pass_cont_cnt3 = 0;
    u16 u16RegVal;
    u16 i = 0;
    u16 j = 0;

    u16 skew_num = 2;
    u16 ph_num = 10;
    //_PUTS("Traning DQSM\n");

    if((MHal_MIU_ReadReg16(u16RegMiuDtop, 0x02) & 0x0300) == 0x0200 ) // 4X mode
    {
        skew_num = 2;
        ph_num = 10;
    }
    else
    {
   	skew_num = 4;
        ph_num = 10;
    }

    u16Org_dqsm_dly = (MHal_MIU_ReadReg16(u16RegMiuAtop,0x0e)&0x003e)>>1;
    u16Org_dqsm_skew0 = (MHal_MIU_ReadReg16(u16RegMiuAtop,0xf0)&0x000f);
    u16Org_dqsm_skew1 = (MHal_MIU_ReadReg16(u16RegMiuAtop,0xf0)&0x00f0)>>4;
    u16Org_dqsm_skew2 = (MHal_MIU_ReadReg16(u16RegMiuAtop,0xf0)&0x0f00)>>8;
    u16Org_dqsm_skew3 = (MHal_MIU_ReadReg16(u16RegMiuAtop,0xf0)&0xf000)>>12;
    u16Org_dqsm_skew_offset0 = (MHal_MIU_ReadReg16(u16RegMiuAtop_E,0xf0)&0x000f);
    u16Org_dqsm_skew_offset1 = (MHal_MIU_ReadReg16(u16RegMiuAtop_E,0xf0)&0x00f0)>>4;
    u16Org_dqsm_skew_offset2 = (MHal_MIU_ReadReg16(u16RegMiuAtop_E,0xf0)&0x0f00)>>8;
    u16Org_dqsm_skew_offset3 = (MHal_MIU_ReadReg16(u16RegMiuAtop_E,0xf0)&0xf000)>>12;
    u16Org_dqsm_ph0 = (MHal_MIU_ReadReg16(u16RegMiuAtop_E,0x60)&0x000f);
    u16Org_dqsm_ph1 = (MHal_MIU_ReadReg16(u16RegMiuAtop_E,0x60)&0x0f00)>>8;
    u16Org_dqsm_ph2 = (MHal_MIU_ReadReg16(u16RegMiuAtop_E,0x62)&0x000f);
    u16Org_dqsm_ph3 = (MHal_MIU_ReadReg16(u16RegMiuAtop_E,0x62)&0x0f00)>>8;

    u16Org_dqsm_ph_all0 = (u16Org_dqsm_dly*skew_num + u16Org_dqsm_skew0 + u16Org_dqsm_skew_offset0)*ph_num + u16Org_dqsm_ph0;
    u16Org_dqsm_ph_all1	= (u16Org_dqsm_dly*skew_num + u16Org_dqsm_skew1 + u16Org_dqsm_skew_offset1)*ph_num + u16Org_dqsm_ph1;
    u16Org_dqsm_ph_all2	= (u16Org_dqsm_dly*skew_num + u16Org_dqsm_skew2 + u16Org_dqsm_skew_offset2)*ph_num + u16Org_dqsm_ph2;
    u16Org_dqsm_ph_all3	= (u16Org_dqsm_dly*skew_num + u16Org_dqsm_skew3 + u16Org_dqsm_skew_offset3)*ph_num + u16Org_dqsm_ph3;

    u16RegVal_min = u16Org_dqsm_ph_all0;
    u16RegVal_max = u16Org_dqsm_ph_all0;
    if(u16RegVal_min >= u16Org_dqsm_ph_all1){u16RegVal_min = u16Org_dqsm_ph_all1;}
    if(u16RegVal_min >= u16Org_dqsm_ph_all2){u16RegVal_min = u16Org_dqsm_ph_all2;}
    if(u16RegVal_min >= u16Org_dqsm_ph_all3){u16RegVal_min = u16Org_dqsm_ph_all3;}

    if(u16RegVal_max <= u16Org_dqsm_ph_all1){u16RegVal_max = u16Org_dqsm_ph_all1;}
    if(u16RegVal_max <= u16Org_dqsm_ph_all2){u16RegVal_max = u16Org_dqsm_ph_all2;}
    if(u16RegVal_max <= u16Org_dqsm_ph_all3){u16RegVal_max = u16Org_dqsm_ph_all3;}

    u16RegVal_min_determined0	= 0;
    u16RegVal_min_determined1	= 0;
    u16RegVal_min_determined2	= 0;
    u16RegVal_min_determined3	= 0;
    u16RegVal_pass_min0 = u16RegVal_min-2*ph_num;
    u16RegVal_pass_min1 = u16RegVal_min-2*ph_num;
    u16RegVal_pass_min2 = u16RegVal_min-2*ph_num;
    u16RegVal_pass_min3 = u16RegVal_min-2*ph_num;
    u16RegVal_pass_max0 = u16RegVal_min-2*ph_num;
    u16RegVal_pass_max1 = u16RegVal_min-2*ph_num;
    u16RegVal_pass_max2 = u16RegVal_min-2*ph_num;
    u16RegVal_pass_max3 = u16RegVal_min-2*ph_num;

    MHal_MIU_WritReg16(u16RegMiuAtop_E, 0xf0, 0x0000 ); //skew offset need to be 0

    MHal_MIU_WritReg16(u16RegMiuDtop, 0xe0, 0x0006);
    MHal_MIU_WritReg16(u16RegMiuDtop, 0xe2, 0x0000);
    MHal_MIU_WritReg16(u16RegMiuDtop, 0xe4, 0x2000);

    for(j = u16RegVal_min-2*ph_num; j <= u16RegVal_max+2*ph_num; j++)
    {

        MHal_MIU_WritReg16(u16RegMiuDtop, 0xe0, 0x0006);
        MHal_MIU_WritReg16(u16RegMiuAtop, 0x0e, (((j/skew_num/ph_num)<<1 )& 0x003e) | (MHal_MIU_ReadReg16(u16RegMiuAtop, 0x0e) & 0xffc1) );   //set delay
        MHal_MIU_WritReg16(u16RegMiuAtop, 0xf0, ((((j%(skew_num*ph_num))/ph_num) )& 0x000f) | (MHal_MIU_ReadReg16(u16RegMiuAtop, 0xf0) & 0xfff0) );   //set skew0
        MHal_MIU_WritReg16(u16RegMiuAtop, 0xf0, ((((j%(skew_num*ph_num))/ph_num)<<4 )& 0x00f0) | (MHal_MIU_ReadReg16(u16RegMiuAtop, 0xf0) & 0xff0f) );   //set skew1
        MHal_MIU_WritReg16(u16RegMiuAtop, 0xf0, ((((j%(skew_num*ph_num))/ph_num)<<8 )& 0x0f00) | (MHal_MIU_ReadReg16(u16RegMiuAtop, 0xf0) & 0xf0ff) );   //set skew2
        MHal_MIU_WritReg16(u16RegMiuAtop, 0xf0, ((((j%(skew_num*ph_num))/ph_num)<<12)& 0xf000) | (MHal_MIU_ReadReg16(u16RegMiuAtop, 0xf0) & 0x0fff) );   //set skew3
        MHal_MIU_WritReg16(u16RegMiuAtop_E, 0x60, (((j%ph_num)    )& 0x000f) | (MHal_MIU_ReadReg16(u16RegMiuAtop_E, 0x60) & 0xfff0) );   //set ph0
        MHal_MIU_WritReg16(u16RegMiuAtop_E, 0x60, (((j%ph_num)<<8 )& 0x0f00) | (MHal_MIU_ReadReg16(u16RegMiuAtop_E, 0x60) & 0xf0ff) );   //set ph1
        MHal_MIU_WritReg16(u16RegMiuAtop_E, 0x62, (((j%ph_num)    )& 0x000f) | (MHal_MIU_ReadReg16(u16RegMiuAtop_E, 0x62) & 0xfff0) );   //set ph2
        MHal_MIU_WritReg16(u16RegMiuAtop_E, 0x62, (((j%ph_num)<<8 )& 0x0f00) | (MHal_MIU_ReadReg16(u16RegMiuAtop_E, 0x62) & 0xf0ff) );   //set ph3
        delayus_ddr(1);

        MHal_MIU_WritReg16(u16RegMiuAtop, 0x1c, (MHal_MIU_ReadReg16(u16RegMiuAtop, 0x1c) & 0xfffd)); //reset rx fifo
        MHal_MIU_WritReg16(u16RegMiuAtop, 0x1c, (MHal_MIU_ReadReg16(u16RegMiuAtop, 0x1c) | 0x0002)); //reset rx fifo
        MHal_MIU_WritReg16(u16RegMiuAtop, 0x1c, (MHal_MIU_ReadReg16(u16RegMiuAtop, 0x1c) & 0xfffd)); //reset rx fifo

        MHal_MIU_WritReg16(u16RegMiuAtop, 0x1e, 0x0005); //push butt
        MHal_MIU_WritReg16(u16RegMiuAtop, 0x1e, 0x000f); //push butt
        MHal_MIU_WritReg16(u16RegMiuAtop, 0x1e, 0x0005); //push butt
        delayus_ddr(1);

        MHal_MIU_WritReg16(u16RegMiuDtop, 0xe0, 0x0007); //enable BIST

        while ((MHal_MIU_ReadReg16(u16RegMiuDtop, 0xe0) & 0x8000) != 0x8000); // wait for BIST finish

        if ( (MHal_MIU_ReadReg16(u16RegMiuDtop, 0xa0) & 0x00ff) == 0x0000) //byte0 pass or not //pass
        {
            u16RegVal_pass_cont_cnt0 = u16RegVal_pass_cont_cnt0+1;
            if( (u16RegVal_pass_cont_cnt0 >=3) & (u16RegVal_min_determined0 ==0))
            {
	        u16RegVal_min_determined0 = 1;
	        u16RegVal_pass_min0 = j-2;
            }
        }
        else //fail
        {
            if(u16RegVal_pass_cont_cnt0 >=5)  // pass window must >= 5 phase
            {
                u16RegVal_pass_max0 = j-1;
            }
            u16RegVal_pass_cont_cnt0 = 0;
        }
        if ( (MHal_MIU_ReadReg16(u16RegMiuDtop, 0xa0) & 0xff00) == 0x0000) //byte1 pass or not //pass
        {
            u16RegVal_pass_cont_cnt1 = u16RegVal_pass_cont_cnt1+1;
            if( (u16RegVal_pass_cont_cnt1 >=3) & (u16RegVal_min_determined1 ==0))
            {
                u16RegVal_min_determined1 = 1;
                u16RegVal_pass_min1 = j-2;
            }
        }
        else //fail
        {
            if(u16RegVal_pass_cont_cnt1 >=5)  // pass window must >= 5 phase
            {
                u16RegVal_pass_max1 = j-1;
            }
            u16RegVal_pass_cont_cnt1 = 0;
        }

        if ( (MHal_MIU_ReadReg16(u16RegMiuDtop, 0xa2) & 0x00ff) == 0x0000) //byte2 pass or not //pass
        {
            u16RegVal_pass_cont_cnt2 = u16RegVal_pass_cont_cnt2+1;
            if( (u16RegVal_pass_cont_cnt2 >=3) & (u16RegVal_min_determined2 ==0))
            {
                u16RegVal_min_determined2 = 1;
                u16RegVal_pass_min2 = j-2;
            }
        }
        else //fail
        {
            if(u16RegVal_pass_cont_cnt2 >=5)  // pass window must >= 5 phase
            {
                u16RegVal_pass_max2 = j-1;
            }
            u16RegVal_pass_cont_cnt2 = 0;
        }
        if ( (MHal_MIU_ReadReg16(u16RegMiuDtop, 0xa2) & 0xff00) == 0x0000) //byte3 pass or not //pass
        {
            u16RegVal_pass_cont_cnt3 = u16RegVal_pass_cont_cnt3+1;
            if( (u16RegVal_pass_cont_cnt3 >=3) & (u16RegVal_min_determined3 ==0))
            {
                u16RegVal_min_determined3 = 1;
                u16RegVal_pass_min3 = j-2;
            }
        }
        else //fail
        {
            if(u16RegVal_pass_cont_cnt3 >=5)  // pass window must >= 5 phase
            {
                u16RegVal_pass_max3 = j-1;
            }
            u16RegVal_pass_cont_cnt3 = 0;
        }
    }

    MHal_MIU_WritReg16(u16RegMiuDtop, 0xe0, 0x0000); //disable BIST
    MHal_MIU_WritReg16(u16RegMiuAtop, 0x1c, (MHal_MIU_ReadReg16(u16RegMiuAtop, 0x1c) & 0xfffd)); //reset rx fifo
    MHal_MIU_WritReg16(u16RegMiuAtop, 0x1c, (MHal_MIU_ReadReg16(u16RegMiuAtop, 0x1c) | 0x0002)); //reset rx fifo
    MHal_MIU_WritReg16(u16RegMiuAtop, 0x1c, (MHal_MIU_ReadReg16(u16RegMiuAtop, 0x1c) & 0xfffd)); //reset rx fifo

    MHal_MIU_WritReg16(u16RegMiuAtop, 0x1e, 0x0005); //push butt
    MHal_MIU_WritReg16(u16RegMiuAtop, 0x1e, 0x000f); //push butt
    MHal_MIU_WritReg16(u16RegMiuAtop, 0x1e, 0x0005); //push butt
    delayus_ddr(1);

    u16RegVal_pass_center0 = (u16RegVal_pass_min0 + u16RegVal_pass_max0)/2;
    u16RegVal_pass_center1 = (u16RegVal_pass_min1 + u16RegVal_pass_max1)/2;
    u16RegVal_pass_center2 = (u16RegVal_pass_min2 + u16RegVal_pass_max2)/2;
    u16RegVal_pass_center3 = (u16RegVal_pass_min3 + u16RegVal_pass_max3)/2;

    u16RegVal_min = u16RegVal_pass_center0;
    if(u16RegVal_min >= u16RegVal_pass_center1){u16RegVal_min = u16RegVal_pass_center1;}
    if(u16RegVal_min >= u16RegVal_pass_center2){u16RegVal_min = u16RegVal_pass_center2;}
    if(u16RegVal_min >= u16RegVal_pass_center3){u16RegVal_min = u16RegVal_pass_center3;}

    u16RegVal = u16RegVal_min/skew_num/ph_num;
    MHal_MIU_WritReg16(u16RegMiuAtop, 0x0e, ((u16RegVal<<1)& 0x003e) | (MHal_MIU_ReadReg16(u16RegMiuAtop, 0x0e) & 0xffc1) );
    MHal_MIU_WritReg16(u16RegMiuAtop, 0xf0, ((((u16RegVal_pass_center0 - u16RegVal*skew_num*ph_num)/ph_num)     )& 0x000f) | (MHal_MIU_ReadReg16(u16RegMiuAtop, 0xf0) & 0xfff0) );
    MHal_MIU_WritReg16(u16RegMiuAtop, 0xf0, ((((u16RegVal_pass_center1 - u16RegVal*skew_num*ph_num)/ph_num)<< 4 )& 0x00f0) | (MHal_MIU_ReadReg16(u16RegMiuAtop, 0xf0) & 0xff0f) );
    MHal_MIU_WritReg16(u16RegMiuAtop, 0xf0, ((((u16RegVal_pass_center2 - u16RegVal*skew_num*ph_num)/ph_num)<< 8 )& 0x0f00) | (MHal_MIU_ReadReg16(u16RegMiuAtop, 0xf0) & 0xf0ff) );
    MHal_MIU_WritReg16(u16RegMiuAtop, 0xf0, ((((u16RegVal_pass_center3 - u16RegVal*skew_num*ph_num)/ph_num)<< 12)& 0xf000) | (MHal_MIU_ReadReg16(u16RegMiuAtop, 0xf0) & 0x0fff) );
    MHal_MIU_WritReg16(u16RegMiuAtop_E, 0x60, (((u16RegVal_pass_center0%ph_num)     )& 0x000f) | (MHal_MIU_ReadReg16(u16RegMiuAtop_E, 0x60) & 0xfff0) );
    MHal_MIU_WritReg16(u16RegMiuAtop_E, 0x60, (((u16RegVal_pass_center1%ph_num)<< 8 )& 0x0f00) | (MHal_MIU_ReadReg16(u16RegMiuAtop_E, 0x60) & 0xf0ff) );
    MHal_MIU_WritReg16(u16RegMiuAtop_E, 0x62, (((u16RegVal_pass_center2%ph_num)     )& 0x000f) | (MHal_MIU_ReadReg16(u16RegMiuAtop_E, 0x62) & 0xfff0) );
    MHal_MIU_WritReg16(u16RegMiuAtop_E, 0x62, (((u16RegVal_pass_center3%ph_num)<< 8 )& 0x0f00) | (MHal_MIU_ReadReg16(u16RegMiuAtop_E, 0x62) & 0xf0ff) );
}
//-------------------------------------------------------------------------------------------------
//####################################################################################
//
//DDR3 & DDR4 Auto-phase procedure
//
//####################################################################################
void BootRom_MiuDdrDqs(u8 u8MiuDev)
{
    u16 u16RegVal0;
    u16 u16RegVal1;
    u16 u16RegVal2;

    u16 sub0_u16RegMiuArb;
    u16 sub0_u16RegMiuArbb;
    u16 sub0_u16RegMiuAtop;
    u16 sub0_u16RegMiuDtop;
    u16 sub0_u16RegMiuDtopE;
    u16 sub0_u16RegMiuArb_F;
    u16 sub0_u16RegMiuArb_E;
    u16 sub0_u16RegMiuAtop_E;
    u32 sub0_u32KcodeOffsetValue;
    u16 sub0_Byte0_u16DQSCenter[8];
    u16 sub0_Byte1_u16DQSCenter[8];
    u16 sub0_Byte2_u16DQSCenter[8];
    u16 sub0_Byte3_u16DQSCenter[8];
    u16 sub0_Byte0_u16DQSCenter_2nd[8];
    u16 sub0_Byte1_u16DQSCenter_2nd[8];
    u16 sub0_Byte2_u16DQSCenter_2nd[8];
    u16 sub0_Byte3_u16DQSCenter_2nd[8];
    u16 sub0_u16DQSMaxCenter[4];
    u16 sub0_u16DQSMaxCenter_2nd[4];
    u16 sub0_u16KCodeOffset[4];
    u16 sub0_u16KCodeOffset_2nd[4];
    u16 sub0_u16KCode;

    u16 sub1_u16RegMiuArb;
    u16 sub1_u16RegMiuArbb;
    u16 sub1_u16RegMiuAtop;
    u16 sub1_u16RegMiuDtop;
    u16 sub1_u16RegMiuDtopE;
    u16 sub1_u16RegMiuArb_F;
    u16 sub1_u16RegMiuArb_E;
    u16 sub1_u16RegMiuAtop_E;
    u32 sub1_u32KcodeOffsetValue;
    u16 sub1_u16DQSMaxCenter[4];
    u16 sub1_u16KCodeOffset[4];
    u16 sub1_u16KCode;
    u16 u16MIU_TX_DQSM_PHASE_CH[16];

    u8 i = 0;

    u16 u16DQPos0 = 0;
    u16 u16DQPos1 = 0;
    u16 u16DQPos2 = 0;
    u16 u16DQPos3 = 0;
    u16 u16DQPosRes = 0;

    u16 u16RegVal;

    u16 sub0_u16Vref_indx_tmp = 0;
    u16 sub1_u16Vref_indx_tmp = 0;
    u16 sub0_u16Vref_indx = 0;
    u16 sub1_u16Vref_indx = 0;


    u16 TX_DQS0_ph = 0;
    u16 TX_DQS1_ph = 0;
    u16 TX_DQS2_ph = 0;
    u16 TX_DQS3_ph = 0;
    u16 TX_DQS01_ph = 0;
    u16 TX_DQS23_ph = 0;

    u16 MIU0_default_ph0 = 0;
    u16 MIU0_default_ph1 = 0;

    sub0_u16RegMiuArb    = CH0_RIU_ARB;
		sub0_u16RegMiuArbb   = CH0_RIU_ARBB;
    sub0_u16RegMiuAtop   = CH0_RIU_ATOP;
    sub0_u16RegMiuDtop   = CH0_RIU_DTOP;
    sub0_u16RegMiuDtopE  = CH0_RIU_DTOP_E;
    sub0_u16RegMiuArb_F  = CH0_RIU_ARB_F;
    sub0_u16RegMiuArb_E  = CH0_RIU_ARB_E;
    sub0_u16RegMiuAtop_E = CH0_RIU_ATOP_E;

    sub1_u16RegMiuArb    = CH1_RIU_ARB;
		sub1_u16RegMiuArbb   = CH1_RIU_ARBB;
    sub1_u16RegMiuAtop   = CH1_RIU_ATOP;
    sub1_u16RegMiuDtop   = CH1_RIU_DTOP;
    sub1_u16RegMiuDtopE  = CH1_RIU_DTOP_E;
    sub1_u16RegMiuArb_F  = CH1_RIU_ARB_F;
    sub1_u16RegMiuArb_E  = CH1_RIU_ARB_E;
    sub1_u16RegMiuAtop_E = CH1_RIU_ATOP_E;

    // Clear DQS info
    MHal_MIU_WritReg16(CH0_RIU_DTOP, 0x60, 0x0000);

    //----------------------------------------------------------------
    //
    //Un-mask BIST
    //
    MHal_MIU_WritReg16_sub01(sub0_u16RegMiuArb  , sub1_u16RegMiuArb  , 0xe6, 0x7ffe);
    MHal_MIU_WritReg16_sub01(sub0_u16RegMiuDtop , sub1_u16RegMiuDtop , 0x1e, 0x8c08);
    //----------------------------------------------------------------

    MHal_MIU_WritReg16(sub0_u16RegMiuDtopE , 0xc8, 0x0000); //set DCM off
    MHal_MIU_WritReg16(sub1_u16RegMiuDtopE , 0xc8, 0x0000); //set DCM off

	  //16 + 16 need mark this setting!!
		MHal_MIU_WritReg16(sub0_u16RegMiuDtop, 0xd6, (MHal_MIU_ReadReg16(sub0_u16RegMiuDtop, 0xd6) | 0x0020) );//[5] : reg_sub_bist_128_bus_en= 1
		MHal_MIU_WritReg16(sub1_u16RegMiuDtop, 0xd6, (MHal_MIU_ReadReg16(sub1_u16RegMiuDtop, 0xd6) | 0x0020) );//[5] : reg_sub_bist_128_bus_en= 1

		MHal_MIU_WritReg16_sub01(sub0_u16RegMiuDtopE,  sub1_u16RegMiuDtopE,  0x14, 0x0001); // [0] : reg_auto_ref_off = 1
		delayus_ddr(10);

		MHal_MIU_WritReg16(sub0_u16RegMiuDtop, 0x30, (MHal_MIU_ReadReg16(sub0_u16RegMiuDtop, 0x30) & ~0xc000) );//[15] : reg_rw_switch_en= 0
		MHal_MIU_WritReg16(sub1_u16RegMiuDtop, 0x30, (MHal_MIU_ReadReg16(sub1_u16RegMiuDtop, 0x30) & ~0xc000) );//[15] : reg_rw_switch_en= 0

		MHal_MIU_WritReg16(sub0_u16RegMiuDtopE, 0x14, (MHal_MIU_ReadReg16(sub0_u16RegMiuDtopE, 0x14) & ~0x0001)); //[00] : reg_auto_ref_off = 0

    MHal_MIU_WritReg16(sub0_u16RegMiuDtop , 0xfe, MHal_MIU_ReadReg16(sub0_u16RegMiuDtop, 0xfe) & ~0x0800); //set reg_miu_test_off = 0
    MHal_MIU_WritReg16(sub1_u16RegMiuDtop , 0xfe, MHal_MIU_ReadReg16(sub1_u16RegMiuDtop, 0xfe) & ~0x0800); //set reg_miu_test_off = 0

    //----------------------------------------------------------------
    //
    //Arbitration setting for auto-phase
    //
    //----------------------------------------------------------------
    MHal_MIU_WritReg16_sub01(sub0_u16RegMiuArbb, sub1_u16RegMiuArbb, 0x1c, 0x0002); //enable miu_test limit mask (test_pre_arb4)
    MHal_MIU_WritReg16_sub01(sub0_u16RegMiuArb , sub1_u16RegMiuArb , 0xe2, 0x0000); //disable ctrl_arb member_limit_en

    //MHal_MIU_WritReg16(sub0_u16RegMiuDtop, 0x38, MHal_MIU_ReadReg16(sub0_u16RegMiuDtop, 0x38) & ~0x0020 ); // [1] reg_precharge_in_idle_en = 0
    //MHal_MIU_WritReg16(sub1_u16RegMiuDtop, 0x38, MHal_MIU_ReadReg16(sub1_u16RegMiuDtop, 0x38) & ~0x0020 ); // [1] reg_precharge_in_idle_en = 0

    MHal_MIU_WritReg16(sub0_u16RegMiuArb , 0x06, MHal_MIU_ReadReg16(sub0_u16RegMiuArb, 0x06) & ~0x8000); // Trun off miu_test intra reorder
    MHal_MIU_WritReg16(sub1_u16RegMiuArb , 0x06, MHal_MIU_ReadReg16(sub1_u16RegMiuArb, 0x06) & ~0x8000); // Turn off miu_test intra reorder

    //MHal_MIU_WritReg16(sub0_u16RegMiuDtopE , 0x8a, MHal_MIU_ReadReg16(sub0_u16RegMiuDtopE, 0xaa) & ~0x0800); //set reg_miu_test_off = 0
    //MHal_MIU_WritReg16(sub1_u16RegMiuDtopE , 0x8a, MHal_MIU_ReadReg16(sub1_u16RegMiuDtopE, 0xaa) & ~0x0800); //set reg_miu_test_off = 0
    //----------------------------------------------------------------
    //
    //MIU test pattern setting
    //
    //----------------------------------------------------------------
    MHal_MIU_WritReg16_sub01(sub0_u16RegMiuDtop, sub1_u16RegMiuDtop ,0xe0, 0x0006);
    MHal_MIU_WritReg16_sub01(sub0_u16RegMiuDtop, sub1_u16RegMiuDtop ,0xe2, 0x0000); //base
    MHal_MIU_WritReg16_sub01(sub0_u16RegMiuDtop, sub1_u16RegMiuDtop ,0xe4, 0x7000); //length
    MHal_MIU_WritReg16_sub01(sub0_u16RegMiuDtop, sub1_u16RegMiuDtop ,0xe6, 0x0000); //length

	//-- Multi-pat mode begin --
    //MHal_MIU_WritReg16(CH0_RIU_ARB, 0xcc, 0x0432);  	// [15:12,11:8,7:4,3:0] = {pat3,pat2,pat1,pat0} = {1,5,7,9}
	//MHal_MIU_WritReg16(CH0_RIU_ARB, 0xcc, 0x0432);  	// [15:12,11:8,7:4,3:0] = {pat3,pat2,pat1,pat0} = {1,5,7,9}
	//MHal_MIU_WritReg16(CH1_RIU_ARB, 0xcc, 0x0432);  	// [15:12,11:8,7:4,3:0] = {pat3,pat2,pat1,pat0} = {1,5,7,9}

	//MHal_MIU_WritReg16(CH0_RIU_ARB, 0xce, 0x0006);  	// [2:1] pat_mode_pat_cnt	=3 (mode1,mode7)
	//MHal_MIU_WritReg16(CH1_RIU_ARB, 0xce, 0x0006);  	// [2:1] pat_mode_pat_cnt	=3 (mode1,mode7)

	//MHal_MIU_WritReg16(CH0_RIU_ARB, 0xce, 0x0007);  	// [0] multi_pattern_en		=1
	//MHal_MIU_WritReg16(CH1_RIU_ARB, 0xce, 0x0007);  	// [0] multi_pattern_en		=1
	//-- Multi-pat mode end --
    //----------------------------------------------------------------
    //
    //DPAT pre-setting
    //
    //----------------------------------------------------------------



    MHal_MIU_WritReg16_sub01(sub0_u16RegMiuArb, sub1_u16RegMiuArb,0x70, 0x0000); //[6:0]  reg_rx_ph_scan_st_offset
    MHal_MIU_WritReg16_sub01(sub0_u16RegMiuArb, sub1_u16RegMiuArb,0x72, 0x2000); //[3:0]  reg_tx_ph_scan_st_offset
                                                                                 //[7:4]  reg_tx_ph_scan_ed_offset
    MHal_MIU_WritReg16_sub01(sub0_u16RegMiuArb, sub1_u16RegMiuArb,0xa8, 0x0920); //[5:0]  reg_max_tx_dq_phase
                                                                                 //[13:8] reg_max_tx_cmd_phase
    //MHal_MIU_WritReg16_sub01(sub0_u16RegMiuArb, sub0_u16RegMiuArb,0xaa, 0x000d); //[5:0]  reg_max_rx_dqsm_phase
    MHal_MIU_WritReg16_sub01(sub1_u16RegMiuArb, sub1_u16RegMiuArb,0xaa, 0x8009); //[5:0]  reg_max_rx_dqsm_phase
                                                                                 //[15]   reg_rx_deskew_w_sel
    MHal_MIU_WritReg16_sub01(sub0_u16RegMiuArb, sub1_u16RegMiuArb,0x78, 0x0004); //[2] : reg_dpat_sw_rst = 1
    MHal_MIU_WritReg16_sub01(sub0_u16RegMiuArb, sub1_u16RegMiuArb,0x78, 0x0000); //[2] : reg_dpat_sw_rst = 0
    MHal_MIU_WritReg16_sub01(sub0_u16RegMiuArb, sub1_u16RegMiuArb,0x7c, 0x8000); //[15:0] : reg_dpat_deb_sel
    //MHal_MIU_WritReg16_sub01(sub0_u16RegMiuArb, sub1_u16RegMiuArb,0x74, 0x0d81); //[0] reg_live_test_en         = 0
	MHal_MIU_WritReg16_sub01(sub0_u16RegMiuArb, sub1_u16RegMiuArb,0x74, 0x0441); //[0] reg_live_test_en         = 0
                                                                                 //[1] reg_live_test_tx_enhance = 0


#ifdef DQSM_TRAINING_EN
//#if !defined(CONFIG_MTK_PACKAGE)
//    if(((MHal_MIU_ReadReg16(sub0_u16RegMiuDtopE, 0x20) & 0x01f) == 0x04) && ((MHal_MIU_ReadReg16(sub1_u16RegMiuDtopE, 0x20) & 0x01f) == 0x04))
//#endif
    { //ch0 = DDR4 &ch1 Case = DDR4
        // Set DQS info
        BootRom_MiuSetDqsInfo(MIU_DQS_INFO_DQSM_ENABLE);
//====================================================================================
//
//
//Read DQSM training
//
//
//====================================================================================

    MHal_MIU_WritReg16_sub01(sub0_u16RegMiuDtopE,  sub1_u16RegMiuDtopE,  0x14, 0x0001); // [0] : reg_auto_ref_off = 1
    delayus_ddr(1);

    MHal_MIU_WritReg16_sub01(sub0_u16RegMiuArb,  sub1_u16RegMiuArb,  0x70, 0x0303);
    MHal_MIU_WritReg16_sub01(sub0_u16RegMiuArb,  sub1_u16RegMiuArb,  0x7c, 0x800b);
    MHal_MIU_WritReg16_sub01(sub0_u16RegMiuArb,  sub1_u16RegMiuArb,  0x78, 0x0004);
    MHal_MIU_WritReg16_sub01(sub0_u16RegMiuArb,  sub1_u16RegMiuArb,  0x78, 0x0000);
    MHal_MIU_WritReg16_sub01(sub0_u16RegMiuArb,  sub1_u16RegMiuArb,  0x76, 0x0004);
    MHal_MIU_WritReg16_sub01(sub0_u16RegMiuArb,  sub1_u16RegMiuArb,  0x78, 0x0013);

    delayus_ddr(1);

    while((MHal_MIU_ReadReg16(sub0_u16RegMiuArb, 0x78) & 0x8000) == 0x0);

		if(((MHal_MIU_ReadReg16(sub0_u16RegMiuDtopE, 0x20) & 0x01f) == 0x04) && ((MHal_MIU_ReadReg16(sub1_u16RegMiuDtopE, 0x20) & 0x01f) == 0x04))
    {
    	RX_DQSM_ph_update_DDR4 (sub0_u16RegMiuDtop, sub0_u16RegMiuDtopE, sub0_u16RegMiuAtop, sub0_u16RegMiuAtop_E, sub0_u16RegMiuArb, sub0_u16RegMiuArb);
        if((MHal_MIU_ReadReg16(sub1_u16RegMiuDtop, 0x02) & 0x0c00) == 0x0000) { //No swap
            RX_DQSM_ph_update_DDR4 (sub1_u16RegMiuDtop, sub1_u16RegMiuDtopE, sub1_u16RegMiuAtop, sub1_u16RegMiuAtop_E, sub0_u16RegMiuArb, sub1_u16RegMiuArb);
        }else{ // swap
            RX_DQSM_ph_update_DDR4_swap (sub1_u16RegMiuDtop, sub1_u16RegMiuDtopE, sub1_u16RegMiuAtop, sub1_u16RegMiuAtop_E, sub0_u16RegMiuArb, sub1_u16RegMiuArb);
        }
		}else
		{
    	RX_DQSM_ph_update (sub0_u16RegMiuDtop, sub0_u16RegMiuDtopE, sub0_u16RegMiuAtop, sub0_u16RegMiuAtop_E, sub0_u16RegMiuArb, sub0_u16RegMiuArb);
        if((MHal_MIU_ReadReg16(sub1_u16RegMiuDtop, 0x02) & 0x0c00) == 0x0000) { //No swap
            RX_DQSM_ph_update (sub1_u16RegMiuDtop, sub1_u16RegMiuDtopE, sub1_u16RegMiuAtop, sub1_u16RegMiuAtop_E, sub0_u16RegMiuArb, sub1_u16RegMiuArb);
        }else{ // swap
            RX_DQSM_ph_update_swap (sub1_u16RegMiuDtop, sub1_u16RegMiuDtopE, sub1_u16RegMiuAtop, sub1_u16RegMiuAtop_E, sub0_u16RegMiuArb, sub1_u16RegMiuArb);
        }
		}
		

		MHal_MIU_WritReg16_sub01(sub0_u16RegMiuDtopE,  sub1_u16RegMiuDtopE,  0x14, 0x0000); // [0] : reg_auto_ref_off = 0
		delayus_ddr(1);

    }

#endif

#ifdef MIU_ENABLE_AUTO_READ_PHASE_WITH_MPR
#if !defined(CONFIG_MTK_PACKAGE)
    if(((MHal_MIU_ReadReg16(sub0_u16RegMiuDtopE, 0x20) & 0x01f) == 0x04) && ((MHal_MIU_ReadReg16(sub1_u16RegMiuDtopE, 0x20) & 0x01f) == 0x04))
#endif
    {
        // Set DQS info
        BootRom_MiuSetDqsInfo(MIU_DQS_INFO_READ_PHASE_MPR_ENABLE);
//====================================================================================
//
//
//Read DQ deskew training
//
//
//====================================================================================

		MHal_MIU_WritReg16(sub0_u16RegMiuDtopE, 0x14, (MHal_MIU_ReadReg16(sub0_u16RegMiuDtopE, 0x14) | 0x0001)); //[00] : reg_auto_ref_off = 1
		delayus_ddr(1);


		single_cmd(sub1_u16RegMiuDtopE, 0x0400, 0x02); //Pre-charge all command
    single_cmd(sub0_u16RegMiuDtopE, 0x0400, 0x02); //Pre-charge all command
    delayus_ddr(1); //wait 1ms

		single_cmd(sub1_u16RegMiuDtopE, 0x7004, 0x00); //{3'b011,mpr_mode,11'h004}
    single_cmd(sub0_u16RegMiuDtopE, 0x7004, 0x00); //{3'b011,mpr_mode,11'h004}
    delayus_ddr(1); //wait 1ms

    MHal_MIU_WritReg16(sub0_u16RegMiuDtop, 0xd6, (MHal_MIU_ReadReg16(sub0_u16RegMiuDtop, 0xd6) | 0x0001) ); //[00] : enable MPR
    MHal_MIU_WritReg16(sub1_u16RegMiuDtop, 0xd6, (MHal_MIU_ReadReg16(sub1_u16RegMiuDtop, 0xd6) | 0x0001) ); //[00] : enable MPR

    MHal_MIU_WritReg16_sub01(sub0_u16RegMiuDtop, sub1_u16RegMiuDtop ,0xe0, 0x0100);
    MHal_MIU_WritReg16_sub01(sub0_u16RegMiuDtop, sub1_u16RegMiuDtop ,0xe2, 0x0001); //base
    MHal_MIU_WritReg16_sub01(sub0_u16RegMiuDtop, sub1_u16RegMiuDtop ,0xe4, 0x1001); //length
    MHal_MIU_WritReg16_sub01(sub0_u16RegMiuDtop, sub1_u16RegMiuDtop ,0xe6, 0x0000); //length


    MHal_MIU_WritReg16_sub01(sub0_u16RegMiuArb,  sub1_u16RegMiuArb,  0x7c, 0x800b);
    MHal_MIU_WritReg16_sub01(sub0_u16RegMiuAtop, sub1_u16RegMiuAtop, 0x70, 0x0000);
    MHal_MIU_WritReg16_sub01(sub0_u16RegMiuAtop, sub1_u16RegMiuAtop, 0x90, 0xf0f0);
    MHal_MIU_WritReg16_sub01(sub0_u16RegMiuAtop, sub1_u16RegMiuAtop, 0x70, 0x0800);
    MHal_MIU_WritReg16_sub01(sub0_u16RegMiuArb,  sub1_u16RegMiuArb,  0x78, 0x0004);
    MHal_MIU_WritReg16_sub01(sub0_u16RegMiuArb,  sub1_u16RegMiuArb,  0x78, 0x0000);
    MHal_MIU_WritReg16_sub01(sub0_u16RegMiuArb,  sub1_u16RegMiuArb,  0x76, 0x0011);
    MHal_MIU_WritReg16_sub01(sub0_u16RegMiuArb,  sub1_u16RegMiuArb,  0x78, 0x0013);

    delayus_ddr(1);

    while ((MHal_MIU_ReadReg16(sub0_u16RegMiuArb, 0x7e) & 0x000f) != 0x000e);

    single_cmd(sub1_u16RegMiuDtopE, 0x6000, 0x00); //program MR3 by MRX (disable MPR)
    single_cmd(sub0_u16RegMiuDtopE, 0x6000, 0x00); //program MR3 by MRX (disable MPR)
    delayus_ddr(1); //wait 1ms


		MHal_MIU_WritReg16(sub0_u16RegMiuDtop, 0xd6, (MHal_MIU_ReadReg16(sub0_u16RegMiuDtop, 0xd6) & ~0x0001) ); //[00] : disable MPR
		MHal_MIU_WritReg16(sub1_u16RegMiuDtop, 0xd6, (MHal_MIU_ReadReg16(sub1_u16RegMiuDtop, 0xd6) & ~0x0001) ); //[00] : disable MPR

    MHal_MIU_WritReg16_sub01(sub0_u16RegMiuDtop, sub1_u16RegMiuDtop ,0xe0, 0x0006);
    MHal_MIU_WritReg16_sub01(sub0_u16RegMiuDtop, sub1_u16RegMiuDtop ,0xe2, 0x0000); //base
    MHal_MIU_WritReg16_sub01(sub0_u16RegMiuDtop, sub1_u16RegMiuDtop ,0xe4, 0x7000); //length
    MHal_MIU_WritReg16_sub01(sub0_u16RegMiuDtop, sub1_u16RegMiuDtop ,0xe6, 0x0000); //length

    MHal_MIU_WritReg16(sub0_u16RegMiuDtopE, 0x14, (MHal_MIU_ReadReg16(sub0_u16RegMiuDtopE, 0x14) & ~0x0001)); //[00] : reg_auto_ref_off = 0

    delayus_ddr(100);

    while((MHal_MIU_ReadReg16(sub0_u16RegMiuArb, 0x78) & 0x8000) == 0x0);

    RX_DQ_ph_update (sub0_u16RegMiuAtop, sub0_u16RegMiuAtop_E);

		if((MHal_MIU_ReadReg16(sub1_u16RegMiuDtop, 0x02) & 0x0c00) == 0x0000) { //No swap
    RX_DQ_ph_update (sub1_u16RegMiuAtop, sub1_u16RegMiuAtop_E);
    }else{ // swap
    RX_DQ_ph_update_swap (sub1_u16RegMiuAtop, sub1_u16RegMiuAtop_E);
    }
    }
#endif


#ifdef VREF_DQ_EN
    if(((MHal_MIU_ReadReg16(sub0_u16RegMiuDtopE, 0x20) & 0x01f) == 0x04) && ((MHal_MIU_ReadReg16(sub1_u16RegMiuDtopE, 0x20) & 0x01f) == 0x04))
    { //ch0 = DDR4 &ch1 Case = DDR4
        // Set DQS info
        BootRom_MiuSetDqsInfo(MIU_DQS_INFO_VREF_ENABLE);
//====================================================================================
//
//
//VrefDQ training
//
//
//====================================================================================
        MHal_MIU_WritReg16_sub01(sub0_u16RegMiuDtopE, sub1_u16RegMiuDtopE, 0x14, 0x0001);       //[0] : reg_auto_ref_off = 1

	      MHal_MIU_WritReg16(sub0_u16RegMiuDtopE, 0x1c, (MHal_MIU_ReadReg16(sub0_u16RegMiuDtopE, 0x6c) & 0xff00) );       //Copy From DIG_E 0x36 [15:8] to DIG_E 0x0e [15:8]
        MHal_MIU_WritReg16(sub1_u16RegMiuDtopE, 0x1c, (MHal_MIU_ReadReg16(sub1_u16RegMiuDtopE, 0x6c) & 0xff00) );       //Copy From DIG_E 0x36 [15:8] to DIG_E 0x0e [15:8]

        // Fine tune -->step :  +/- 2 codes twice
        u16RegVal = 4;//TDB
        u16RegVal = VrefDQ_train_loop(sub0_u16RegMiuDtop,
                                      sub1_u16RegMiuDtop,
                                      sub0_u16RegMiuDtopE,
                                      sub1_u16RegMiuDtopE,
                                      sub0_u16RegMiuArb,
                                      sub1_u16RegMiuArb,
                                      u16RegVal-4,          //Start Index
                                      1,                    //Step
                                      9);                   //Max


        sub0_u16Vref_indx_tmp =  (u16RegVal & 0x00ff)       ;//+ 4; //4 is VrefDQ offset (20180226 skydo mail update)
        sub1_u16Vref_indx_tmp = ((u16RegVal & 0xff00) >> 8) ;//+ 4; //4 is VrefDQ offset (20180226 skydo mail update)

        if(sub0_u16Vref_indx_tmp > 9) {
          sub0_u16Vref_indx = 9;
        } else {
            sub0_u16Vref_indx = sub0_u16Vref_indx_tmp;
        }

        if(sub1_u16Vref_indx_tmp > 9) {
          sub1_u16Vref_indx = 9;
        } else {
            sub1_u16Vref_indx = sub1_u16Vref_indx_tmp;
        }

        //SW need calculate Vref_Val = The Vref_val that have Max. minimum margin
        MHal_MIU_WritReg16_sub01(sub0_u16RegMiuArb  , sub1_u16RegMiuArb  , 0x78, 0x0000);
        MHal_MIU_WritReg16_sub01(sub0_u16RegMiuDtopE, sub1_u16RegMiuDtopE, 0x14, 0x0001);       //[0] : reg_auto_ref_off = 1

        //Enable & Change DQ Vref


          //Set MRx[6:0] = Choose VrefDQ value & Range
          single_cmd(sub1_u16RegMiuDtopE,(MHal_MIU_ReadReg16(sub1_u16RegMiuDtopE, 0x6c) & ~0x00ff) | VREF_VAL[sub1_u16Vref_indx] | 0x80, 0x00); // (Enable VrefDQ training)
          delayus_ddr(1); //wait 150ns for tVREFDQE
          //Set MRx[6:0] = Choose VrefDQ value & Range
          single_cmd(sub0_u16RegMiuDtopE,(MHal_MIU_ReadReg16(sub0_u16RegMiuDtopE, 0x6c) & ~0x00ff) | VREF_VAL[sub0_u16Vref_indx] | 0x80, 0x00); // (Enable VrefDQ training)
          delayus_ddr(1); //wait 150ns for tVREFDQE

          //Enable & Change DQ Vref
          single_cmd(sub1_u16RegMiuDtopE,(MHal_MIU_ReadReg16(sub1_u16RegMiuDtopE, 0x6c) & ~0x00ff) | VREF_VAL[sub1_u16Vref_indx] | 0x80, 0x00); // (Enable VrefDQ training)
          delayus_ddr(1); //wait 150ns for tVREFDQE
          //Enable & Change DQ Vref
          single_cmd(sub0_u16RegMiuDtopE,(MHal_MIU_ReadReg16(sub0_u16RegMiuDtopE, 0x6c) & ~0x00ff) | VREF_VAL[sub0_u16Vref_indx] | 0x80, 0x00); // (Enable VrefDQ training)
          delayus_ddr(1); //wait 150ns for tVREFDQE

          //Exit DQ Vref training Mode
          single_cmd(sub1_u16RegMiuDtopE,(MHal_MIU_ReadReg16(sub1_u16RegMiuDtopE, 0x1c) & ~0x0080) , 0x00); // (Disable VrefDQ training)
          delayus_ddr(1); //wait 150ns for tVREFDQE
          //Exit DQ Vref training Mode
          single_cmd(sub0_u16RegMiuDtopE,(MHal_MIU_ReadReg16(sub0_u16RegMiuDtopE, 0x1c) & ~0x0080) , 0x00); // (Disable VrefDQ training)
          delayus_ddr(1); //wait 150ns for tVREFDQE



        MHal_MIU_WritReg16_sub01(sub0_u16RegMiuDtopE, sub1_u16RegMiuDtopE, 0x14, 0x0000);       //[0] : reg_auto_ref_off = 0

    }
#endif


#ifdef MIU_ENABLE_AUTO_WRITE_PHASE
#if !defined(CONFIG_MTK_PACKAGE)
    if(((MHal_MIU_ReadReg16(sub0_u16RegMiuDtopE, 0x20) & 0x01f) == 0x04) && ((MHal_MIU_ReadReg16(sub1_u16RegMiuDtopE, 0x20) & 0x01f) == 0x04))
#endif
    { //ch0 = DDR4 &ch1 Case = DDR4
        // Set DQS info
        BootRom_MiuSetDqsInfo(MIU_DQS_INFO_WRITE_PHASE_ENABLE);
//====================================================================================
//
//
//Write DQ phase training
//
//
//====================================================================================

    MHal_MIU_WritReg16_sub01(sub0_u16RegMiuArb, sub1_u16RegMiuArb, 0x78, 0x0004);
    MHal_MIU_WritReg16_sub01(sub0_u16RegMiuArb, sub1_u16RegMiuArb, 0x78, 0x0000);
    MHal_MIU_WritReg16_sub01(sub0_u16RegMiuArb, sub1_u16RegMiuArb, 0x76, 0x0002);
    MHal_MIU_WritReg16_sub01(sub0_u16RegMiuArb, sub1_u16RegMiuArb, 0x78, 0x0013);

    delayus_ddr(1);

    //while ((MHal_MIU_ReadReg16(sub0_u16RegMiuArb, 0x7e) & 0x000f) != 0x000e);

    //MHal_MIU_WritReg16(sub0_u16RegMiuDtopE, 0x14, (MHal_MIU_ReadReg16(sub0_u16RegMiuDtopE, 0x14) & ~0x0001)); //[00] : reg_auto_ref_off = 0

    //delayus_ddr(100);

    while((MHal_MIU_ReadReg16(sub0_u16RegMiuArb, 0x78) & 0x8000) == 0x0);

     delayus_ddr(1);

    // Store TX DQ phase before update 0x1515
    MIU_Phase_test_TX_DQ_ph_store(u16MIU_TX_DQSM_PHASE_CH, sub0_u16RegMiuAtop_E, 16 , 0x20);

#if defined(CONFIG_MTK_PACKAGE)
			if((MHal_MIU_ReadReg16(sub0_u16RegMiuAtop, 0x3e) & 0x000f) == 0x0000) //CHN packge
        TX_DQ_ph_update_for_CHN(sub0_u16RegMiuDtop, sub0_u16RegMiuDtopE, sub0_u16RegMiuAtop, sub0_u16RegMiuAtop_E);
      else
      	TX_DQ_ph_update(sub0_u16RegMiuDtop, sub0_u16RegMiuDtopE, sub0_u16RegMiuAtop, sub0_u16RegMiuAtop_E);
#else
				TX_DQ_ph_update(sub0_u16RegMiuDtop, sub0_u16RegMiuDtopE, sub0_u16RegMiuAtop, sub0_u16RegMiuAtop_E);
#endif

		if((MHal_MIU_ReadReg16(sub1_u16RegMiuDtop, 0x02) & 0x0c00) == 0x0000) { //No swap
        TX_DQ_ph_update(sub1_u16RegMiuDtop, sub1_u16RegMiuDtopE, sub1_u16RegMiuAtop, sub1_u16RegMiuAtop_E);
    }else{ // swap
        TX_DQ_ph_update_swap(sub1_u16RegMiuDtop, sub1_u16RegMiuDtopE, sub1_u16RegMiuAtop, sub1_u16RegMiuAtop_E);
    }

    // Check TX DQ phase after update
    MIU_Phase_test_TX_DQ_ph_check(u16MIU_TX_DQSM_PHASE_CH, sub1_u16RegMiuAtop_E, 16 , 0x20);



//====================================================================================
//
//
//Write DQM phase training
//
//
//====================================================================================


    MHal_MIU_WritReg16_sub01(sub0_u16RegMiuDtop, sub1_u16RegMiuDtop, 0xbe, 0x0001);
    MHal_MIU_WritReg16_sub01(sub0_u16RegMiuAtop, sub1_u16RegMiuAtop, 0x40, 0x0010);
    MHal_MIU_WritReg16_sub01(sub0_u16RegMiuArb , sub1_u16RegMiuArb , 0x78, 0x0004);
    MHal_MIU_WritReg16_sub01(sub0_u16RegMiuArb , sub1_u16RegMiuArb , 0x78, 0x0000);
    MHal_MIU_WritReg16_sub01(sub0_u16RegMiuArb , sub1_u16RegMiuArb , 0x76, 0x0002);
    MHal_MIU_WritReg16_sub01(sub0_u16RegMiuArb , sub1_u16RegMiuArb , 0x78, 0x0013);

    delayus_ddr(1);

    while((MHal_MIU_ReadReg16(sub0_u16RegMiuArb, 0x78) & 0x8000) == 0x0);

    // wriu -w 0x110dc0  0x0004
    MHal_MIU_WritReg16_sub01(sub0_u16RegMiuAtop, sub1_u16RegMiuAtop, 0xc0, 0x0004);
    delayus_ddr(1);


      u16RegVal0 = MHal_MIU_ReadReg16(sub0_u16RegMiuAtop, 0xca);
      MHal_MIU_WritReg16(sub0_u16RegMiuAtop_E, 0x14, u16RegVal0);

      u16RegVal0 = MHal_MIU_ReadReg16(sub0_u16RegMiuAtop, 0xcc);
      MHal_MIU_WritReg16(sub0_u16RegMiuAtop_E, 0x16, u16RegVal0);

		if((MHal_MIU_ReadReg16(sub1_u16RegMiuDtop, 0x02) & 0x0c00) == 0x0000) { //No swap
			u16RegVal0 = MHal_MIU_ReadReg16(sub1_u16RegMiuAtop, 0xca);
			MHal_MIU_WritReg16(sub1_u16RegMiuAtop_E, 0x14, u16RegVal0);	//leo test for miu1 LWHB

			if( ! ((MHal_MIU_ReadReg16(sub1_u16RegMiuDtopE, 0x20) & 0x030f) == 0x0004)  ) //if not DDR4 & only 1 word
			{
				u16RegVal0 = MHal_MIU_ReadReg16(sub1_u16RegMiuAtop, 0xcc);
				MHal_MIU_WritReg16(sub1_u16RegMiuAtop_E, 0x16, u16RegVal0);
			}
		}	else{ // swap
			u16RegVal0 = MHal_MIU_ReadReg16(sub1_u16RegMiuAtop, 0xca);
			MHal_MIU_WritReg16(sub1_u16RegMiuAtop_E, 0x16, u16RegVal0);

			if( ! ((MHal_MIU_ReadReg16(sub1_u16RegMiuDtopE, 0x20) & 0x030f) == 0x0004)  ) //if not DDR4 & only 1 word
			{
				u16RegVal0 = MHal_MIU_ReadReg16(sub1_u16RegMiuAtop, 0xcc);
				MHal_MIU_WritReg16(sub1_u16RegMiuAtop_E, 0x14, u16RegVal0);
			}			
		}

    MHal_MIU_WritReg16_sub01(sub0_u16RegMiuDtop, sub1_u16RegMiuDtop, 0xbe, 0x0000);
    MHal_MIU_WritReg16_sub01(sub0_u16RegMiuAtop, sub1_u16RegMiuAtop, 0x40, 0x0000);

    }
#endif

#ifdef MIU_ENABLE_AUTO_READ_PHASE
//====================================================================================
//
//
//Read DQ deskew training
//
//
//====================================================================================
    // Set DQS info
    BootRom_MiuSetDqsInfo(MIU_DQS_INFO_READ_PHASE_ENABLE);

		MHal_MIU_WritReg16(sub0_u16RegMiuDtopE, 0x14, (MHal_MIU_ReadReg16(sub0_u16RegMiuDtopE, 0x14) | 0x0001)); //[00] : reg_auto_ref_off = 1
		delayus_ddr(1);

    MHal_MIU_WritReg16_sub01(sub0_u16RegMiuArb,  sub1_u16RegMiuArb,  0x7c, 0x800b);
    MHal_MIU_WritReg16_sub01(sub0_u16RegMiuAtop, sub1_u16RegMiuAtop, 0x70, 0x0000);
    MHal_MIU_WritReg16_sub01(sub0_u16RegMiuAtop, sub1_u16RegMiuAtop, 0x90, 0xf0f0);
    MHal_MIU_WritReg16_sub01(sub0_u16RegMiuAtop, sub1_u16RegMiuAtop, 0x70, 0x0800);
    MHal_MIU_WritReg16_sub01(sub0_u16RegMiuArb,  sub1_u16RegMiuArb,  0x78, 0x0004);
    MHal_MIU_WritReg16_sub01(sub0_u16RegMiuArb,  sub1_u16RegMiuArb,  0x78, 0x0000);
    MHal_MIU_WritReg16_sub01(sub0_u16RegMiuArb,  sub1_u16RegMiuArb,  0x76, 0x0011);
    MHal_MIU_WritReg16_sub01(sub0_u16RegMiuArb,  sub1_u16RegMiuArb,  0x78, 0x0013);

    delayus_ddr(1);

    while ((MHal_MIU_ReadReg16(sub0_u16RegMiuArb, 0x7e) & 0x000f) != 0x000e);

    MHal_MIU_WritReg16(sub0_u16RegMiuDtopE, 0x14, (MHal_MIU_ReadReg16(sub0_u16RegMiuDtopE, 0x14) & ~0x0001)); //[00] : reg_auto_ref_off = 0

    delayus_ddr(100);

    while((MHal_MIU_ReadReg16(sub0_u16RegMiuArb, 0x78) & 0x8000) == 0x0);

		if(((MHal_MIU_ReadReg16(sub0_u16RegMiuDtopE, 0x20) & 0x01f) == 0x04) && ((MHal_MIU_ReadReg16(sub1_u16RegMiuDtopE, 0x20) & 0x01f) == 0x04) && ((MHal_MIU_ReadReg16(sub1_u16RegMiuAtop, 0x3e) & 0x000f) != 0x00))
    { //ch0 = DDR4 &ch1 Case = DDR4
    	RX_DQ_ph_update_DDR4 (sub0_u16RegMiuAtop, sub0_u16RegMiuAtop_E);

			if((MHal_MIU_ReadReg16(sub1_u16RegMiuDtop, 0x02) & 0x0c00) == 0x0000) { //No swap
    	RX_DQ_ph_update_DDR4 (sub1_u16RegMiuAtop, sub1_u16RegMiuAtop_E);
    	}else{ // swap
    	RX_DQ_ph_update_swap_DDR4 (sub1_u16RegMiuAtop, sub1_u16RegMiuAtop_E);
    	}
		}
		else
		{
    	RX_DQ_ph_update (sub0_u16RegMiuAtop, sub0_u16RegMiuAtop_E);

			if((MHal_MIU_ReadReg16(sub1_u16RegMiuDtop, 0x02) & 0x0c00) == 0x0000) { //No swap
    	RX_DQ_ph_update (sub1_u16RegMiuAtop, sub1_u16RegMiuAtop_E);
    	}else{ // swap
    	RX_DQ_ph_update_swap (sub1_u16RegMiuAtop, sub1_u16RegMiuAtop_E);
    	}
		}

#endif

    /* STEP 6 : Disable DPAT engine & Set DQS Phase = 1/2* Kcode+offset (ratio mode) */
	// wait 1 // wait about 500ns for Dummy write only worst pattern BIST time
    delayus_ddr(1);
    MHal_MIU_WritReg16_sub01(sub0_u16RegMiuAtop, sub1_u16RegMiuAtop, 0x70, 0x0000); //[11] reg_dline_gated_control = 0
    MHal_MIU_WritReg16_sub01(sub0_u16RegMiuAtop, sub1_u16RegMiuAtop, 0x90, 0xf0f3);
    delayus_ddr(1);
    MHal_MIU_WritReg16_sub01(sub0_u16RegMiuArb , sub1_u16RegMiuArb , 0x78, 0x0000); //[0] reg_dpat_en = 0
    MHal_MIU_WritReg16_sub01(sub0_u16RegMiuArb , sub1_u16RegMiuArb , 0x74, 0x0ff0); //[0] reg_live_test_en = 0
    MHal_MIU_WritReg16_sub01(sub0_u16RegMiuAtop, sub1_u16RegMiuAtop, 0x70, 0x0800); //[11] reg_dline_gated_control = 1

    //----------------------------------------------------------------
    //
    //Recovery settings
    //
    //----------------------------------------------------------------
	//-- Multi-pat mode recovery begin --
	//MHal_MIU_WritReg16(CH0_RIU_ARB, 0xce, 0x0000);  	// [0] multi_pattern_en		=0
	//MHal_MIU_WritReg16(CH1_RIU_ARB, 0xce, 0x0000);  	// [0] multi_pattern_en		=0
	//-- Multi-pat mode recovery end --
		//MHal_MIU_WritReg16(sub0_u16RegMiuDtop, 0xd6, (MHal_MIU_ReadReg16(sub0_u16RegMiuDtop, 0xd6) & ~0x0020) );//[5] : reg_sub_bist_128_bus_en= 0
		//MHal_MIU_WritReg16(sub1_u16RegMiuDtop, 0xd6, (MHal_MIU_ReadReg16(sub1_u16RegMiuDtop, 0xd6) & ~0x0020) );//[5] : reg_sub_bist_128_bus_en= 0

		MHal_MIU_WritReg16_sub01(sub0_u16RegMiuDtopE,  sub1_u16RegMiuDtopE,  0x14, 0x0001); // [0] : reg_auto_ref_off = 1
		delayus_ddr(10);

		//MHal_MIU_WritReg16(sub0_u16RegMiuDtop, 0x30, (MHal_MIU_ReadReg16(sub0_u16RegMiuDtop, 0x30) | 0xc000) );//[15] : reg_rw_switch_en= 0, bug fixed at 20200316
		//MHal_MIU_WritReg16(sub1_u16RegMiuDtop, 0x30, (MHal_MIU_ReadReg16(sub1_u16RegMiuDtop, 0x30) | 0xc000) );//[15] : reg_rw_switch_en= 0, bug fixed at 20200316

    MHal_MIU_WritReg16(sub0_u16RegMiuDtopE, 0x14, (MHal_MIU_ReadReg16(sub0_u16RegMiuDtopE, 0x14) & ~0x0001)); //[00] : reg_auto_ref_off = 0

    MHal_MIU_WritReg16(sub0_u16RegMiuArb , 0x06, MHal_MIU_ReadReg16(sub0_u16RegMiuArb, 0x06) | 0x8000); // Trun on miu_test intra reorder
    MHal_MIU_WritReg16(sub1_u16RegMiuArb , 0x06, MHal_MIU_ReadReg16(sub1_u16RegMiuArb, 0x06) | 0x8000); // Turn on miu_test intra reorder

  //MHal_MIU_WritReg16(sub0_u16RegMiuDtop, 0x38, MHal_MIU_ReadReg16(sub0_u16RegMiuDtop, 0x38) & ~0x0400 ); //[10] : reg_miu_cmd_cut_in_en = 0
  //MHal_MIU_WritReg16(sub1_u16RegMiuDtop, 0x38, MHal_MIU_ReadReg16(sub1_u16RegMiuDtop, 0x38) & ~0x0400 ); //[10] : reg_miu_cmd_cut_in_en = 0

    MHal_MIU_WritReg16_sub01(sub0_u16RegMiuArbb, sub1_u16RegMiuArbb, 0x1c, 0x0000); //enable miu_test limit mask (test_pre_arb4)
    MHal_MIU_WritReg16_sub01(sub0_u16RegMiuArb , sub1_u16RegMiuArb , 0xe2, 0x7ffe); //enable ctrl_arb member limit

   // MHal_MIU_WritReg16(sub0_u16RegMiuDtop, 0x38, MHal_MIU_ReadReg16(sub0_u16RegMiuDtop, 0x38) | 0x0020 ); // [1] reg_precharge_in_idle_en = 1
   // MHal_MIU_WritReg16(sub1_u16RegMiuDtop, 0x38, MHal_MIU_ReadReg16(sub1_u16RegMiuDtop, 0x38) | 0x0020 ); // [1] reg_precharge_in_idle_en = 1


    MHal_MIU_WritReg16(sub0_u16RegMiuDtopE , 0xc8, 0x0000); //set DCM off
    MHal_MIU_WritReg16(sub1_u16RegMiuDtopE , 0xc8, 0x0000); //set DCM off

    putk_ddr('M');
    putk_ddr('I');
    putk_ddr('U');
    putn_ddr(u8MiuDev);
    putk_ddr('_');
    putk_ddr('D');
    putk_ddr('Q');
    putk_ddr('S');
    putk_ddr('-');
    putk_ddr('O');
    putk_ddr('K');
    putk_ddr('\n');
    putk_ddr('\r');
}

void BootRom_MiuSetDqsInfo(u16 mode)
{
    u16 RegVal;

    RegVal = MHal_MIU_ReadReg16(CH0_RIU_DTOP, 0x60);
    MHal_MIU_WritReg16(CH0_RIU_DTOP, 0x60, RegVal | mode);
}
