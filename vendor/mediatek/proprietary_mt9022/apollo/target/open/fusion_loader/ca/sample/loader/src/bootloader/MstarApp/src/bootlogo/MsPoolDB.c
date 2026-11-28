//<MStar Software>
//******************************************************************************
// MStar Software
// Copyright (c) 2010 - 2012 MStar Semiconductor, Inc. All rights reserved.
// All software, firmware and related documentation herein ("MStar Software") are
// intellectual property of MStar Semiconductor, Inc. ("MStar") and protected by
// law, including, but not limited to, copyright law and international treaties.
// Any use, modification, reproduction, retransmission, or republication of all
// or part of MStar Software is expressly prohibited, unless prior written
// permission has been granted by MStar.
//
// By accessing, browsing and/or using MStar Software, you acknowledge that you
// have read, understood, and agree, to be bound by below terms ("Terms") and to
// comply with all applicable laws and regulations:
//
// 1. MStar shall retain any and all right, ownership and interest to MStar
//    Software and any modification/derivatives thereof.
//    No right, ownership, or interest to MStar Software and any
//    modification/derivatives thereof is transferred to you under Terms.
//
// 2. You understand that MStar Software might include, incorporate or be
//    supplied together with third party`s software and the use of MStar
//    Software may require additional licenses from third parties.
//    Therefore, you hereby agree it is your sole responsibility to separately
//    obtain any and all third party right and license necessary for your use of
//    such third party`s software.
//
// 3. MStar Software and any modification/derivatives thereof shall be deemed as
//    MStar`s confidential information and you agree to keep MStar`s
//    confidential information in strictest confidence and not disclose to any
//    third party.
//
// 4. MStar Software is provided on an "AS IS" basis without warranties of any
//    kind. Any warranties are hereby expressly disclaimed by MStar, including
//    without limitation, any warranties of merchantability, non-infringement of
//    intellectual property rights, fitness for a particular purpose, error free
//    and in conformity with any international standard.  You agree to waive any
//    claim against MStar for any loss, damage, cost or expense that you may
//    incur related to your use of MStar Software.
//    In no event shall MStar be liable for any direct, indirect, incidental or
//    consequential damages, including without limitation, lost of profit or
//    revenues, lost or damage of data, and unauthorized system use.
//    You agree that this Section 4 shall still apply without being affected
//    even if MStar Software has been modified by MStar in accordance with your
//    request or instruction for your use, except otherwise agreed by both
//    parties in writing.
//
// 5. If requested, MStar may from time to time provide technical supports or
//    services in relation with MStar Software to you for your use of
//    MStar Software in conjunction with your or your customer`s product
//    ("Services").
//    You understand and agree that, except otherwise agreed by both parties in
//    writing, Services are provided on an "AS IS" basis and the warranty
//    disclaimer set forth in Section 4 above shall apply.
//
// 6. Nothing contained herein shall be construed as by implication, estoppels
//    or otherwise:
//    (a) conferring any license or right to use MStar name, trademark, service
//        mark, symbol or any other identification;
//    (b) obligating MStar or any of its affiliates to furnish any person,
//        including without limitation, you and your customers, any assistance
//        of any kind whatsoever, or any information; or
//    (c) conferring any license or right under any intellectual property right.
//
// 7. These terms shall be governed by and construed in accordance with the laws
//    of Taiwan, R.O.C., excluding its conflict of law rules.
//    Any and all dispute arising out hereof or related hereto shall be finally
//    settled by arbitration referred to the Chinese Arbitration Association,
//    Taipei in accordance with the ROC Arbitration Law and the Arbitration
//    Rules of the Association by three (3) arbitrators appointed in accordance
//    with the said Rules.
//    The place of arbitration shall be in Taipei, Taiwan and the language shall
//    be English.
//    The arbitration award shall be final and binding to both parties.
//
//******************************************************************************
//<MStar Software>
//-------------------------------------------------------------------------------------------------
// Includes
//-------------------------------------------------------------------------------------------------
#include <MsTypes.h>
#include <drvBDMA.h>
#include <bootlogo/MsPoolDB.h>
#include <MsDebug.h>
#include <MsSystem.h>
#include <MsMmap.h>
#include <MsEnvironment.h>
#include <MsApiPanel.h>
#include <uboot_mmap.h>
#include <bootlogo/MsBootLogo.h>
#if defined(CONFIG_CUS_PROJECT_ID_EEPROM) && (CONFIG_CUS_PROJECT_ID_EEPROM == 1)
#if defined(CONFIG_CMD_EEPROM) && (CONFIG_MSTARI2C == 1)
#include "MsEeprom.h"
#endif
#endif

#define CONFIG_SYS_CBSIZE       2048

//-------------------------------------------------------------------------------------------------
//  Debug Functions
//-------------------------------------------------------------------------------------------------

//-------------------------------------------------------------------------------------------------
//  Local Defines
//-------------------------------------------------------------------------------------------------
const char const *sDB_INDEX[E_DB_MAX] =
{
    "E_DB_LOGO",
    "E_DB_MUSIC",
    "E_DB_BOARD_PARA",
    "E_DB_PANEL_PARA",
    "E_DB_URSA_6M30",
    "E_DB_URSA",
    "E_DB_TCON",
#if defined(CONFIG_UPDATE_VCOM_DATA_ENABLE)
    "E_DB_TCON_DATA",
#endif
    "E_DB_PNL_VB1",
    "E_DB_PNL_GOPMUX",
    "E_DB_PWM",
    "E_DB_MISC",
    "E_DB_MSPI",
    "E_DB_DMA",
    "E_DB_HDMITX",
    "E_DB_IR_BOOTCHECK",
    "E_DB_IR_WAKEUP",
    "E_DB_RGBW",
    "E_DB_KEYPAD",
    "E_DB_3DLUT",
#if defined(CONFIG_DATA_SEPARATION)
    "E_DB_KEYPAD_WAKEUP",
#endif
#if defined(CONFIG_VOICE_CM4)
    "E_DB_MIC_CONFIG",
#endif
    "E_DB_MAX"
}; // command index for db_table_init and debug message for DB_INDEX

ST_DBTABLE gstDbtable;

static char gPnlPath[BUFFER_SIZE];
static char gBoardPath[BUFFER_SIZE];
static char gLogoPath[BUFFER_SIZE];
static char gMusicPath[BUFFER_SIZE];
static char gGopMuxPath[BUFFER_SIZE];
static char gTconBinPath[BUFFER_SIZE];
static char gRGBWBinPath[BUFFER_SIZE];
static char g3DLUTBinPath[BUFFER_SIZE];
static char gLocalDimmingPath[BUFFER_SIZE];
static char gKeypadPath[BUFFER_SIZE];

#define ANDROIDFBRC_PATH     "an_dfbrc_ini_path"

#define MPoolVolumeOffset(addr, u32DbtableOffset) (addr-u32DbtableOffset)

typedef struct
{
    DB_INDEX db_index;
    int (*load)(void *this);       // loads content to buffer
    int (*parse)(void *this);     // parse content (src) to parsed_struct (dst)
    int (*save)(void *this, U32 u32DbTableOffset); // save parsed_struct to dbtable
    int (*finalize)(void *this);  // free
    void *raw_content; // non private for external loader e.g. tftp/usb
    int raw_content_size; // non private for external loader e.g. tftp/usb
    void *_st_content;
    int _loadByLoader;
} DbTableLoader;

//-------------------------------------------------------------------------------------------------
//  Global Variables
//-------------------------------------------------------------------------------------------------

//-------------------------------------------------------------------------------------------------
//  Local Variables
//-------------------------------------------------------------------------------------------------
pnl_VB1ChannelOrder stVB1Channel1order;
st_sys_misc_setting gstSysMiscSetting;
st_pwm_setting gstPWMSetting;

static U8 *pDbBufferAddr = 0;
static U32 u32Dbload_size = 0;
st_hdmitx_setting stHdmitxSetting;

//-------------------------------------------------------------------------------------------------
//  Extern Functions
//-------------------------------------------------------------------------------------------------
//extern char * strncpy(char * dest,const char *src,size_t count);
//extern int snprintf(char *str, size_t size, const char *fmt, ...);
extern unsigned int GetRealOffset(unsigned int);

//-------------------------------------------------------------------------------------------------
//  Private Functions
//-------------------------------------------------------------------------------------------------
int Load_DataToDbBuffer(U32 u32DbtableOffset, DB_INDEX db_index, U32 pu32DataAddr);
int Load_LogoToFlash(U32 u32DbtableOffset);
int Load_PanelSetting_ToFlash(U32 u32DbtableOffset);
int Load_BoardSetting_ToFlash(U32 u32DbtableOffset);
int Load_MusicToFlash(U32 u32DbtableOffset);
int Load_GopMuxToFlash(U32 u32DbtableOffset);
int Load_TConToFlash(U32 u32DbtableOffset);

int Load_PnlVb1ToFlash(U32 u32DbtableOffset);
int Load_PWMSetting_ToFlash(U32 u32DbtableOffset);
int Load_MiscSetting_ToFlash(U32 u32DbtableOffset);
int Load_LDMPara_ToFlash(U32 u32DbtableOffset);
int Load_HDMITXToFlash(U32 u32DbtableOffset);

int Load_RGBWBinToFlash(U32 u32DbtableOffset);
int Load_3DLUTBinToFlash(U32 u32DbtableOffset);
int Load_KeypadToFlash(U32 u32DbtableOffset);

static void _print_dbtable_info(void);
void count_data_crc32_save(U32 addr,int size,DB_INDEX db_index);
int count_data_crc32_cmp(U32 addr,int size, DB_INDEX db_index);

// panel loader
static int load_panel(DbTableLoader *self);
static int parse_panel(DbTableLoader *self);
static int save_panel(DbTableLoader *self, U32 u32DbTableOffset);

// dbtable loader
static DbTableLoader* get_dbtable_loader(DB_INDEX db_index);
static int dbtable_finalizer(DbTableLoader *self);

static DbTableLoader dbtable_loaders[] =
{
#if 1//(CONFIG_PANEL_INIT)
    {E_DB_PANEL_PARA, .load = load_panel, .parse = parse_panel, .save = save_panel, .finalize = dbtable_finalizer},
#endif
};
//-------------------------------------------------------------------------------------------------
//-------------------------------------------------------------------------------------------------

int Str2U8Array(char *str,unsigned char *pu8Array)
{
    unsigned char u8Number =0;
    char puTmp[16]={0};

    UBOOT_DEBUG("spilitting string : %s\n",str);
    while ((str=strstr(str,"0x"))!=NULL)
    {
        memcpy(puTmp,str,sizeof(puTmp)-1);
        u8Number=simple_strtoul(puTmp,NULL,16);
        //UBOOT_INFO("0x%x ",(unsigned int)u8Number);
        *(pu8Array++)=u8Number;
        str+=2;
    }
    UBOOT_INFO("\n");
    return 0;
}

int Str2U16Array(char *str, MS_U16 *pu16Array)
{
    MS_U16 u16Number =0;
    char puTmp[7]={0};

    UBOOT_DEBUG("spilitting string : %s\n",str);
    while ((str=strstr(str,"0x"))!=NULL)
    {
        memcpy(puTmp,str,sizeof(puTmp)-1);
        u16Number=simple_strtoul(puTmp,NULL,16);
        //UBOOT_INFO("0x%x \n",(unsigned int)u16Number);
        *(pu16Array++)=u16Number;
        str+=2;
    }
    UBOOT_INFO("\n");
    return 0;
}

//
// MPool structure:
// |---------------------------------------|
// |  * gstDbtable[E_DB_MAX]:              |
// |    offset, size, crc32                |
// |  * crc32 of gstDbtable                |
// |---------------------------------------|
// |  * structure of "E_DB_LOGO"           |
// |  ...                                  |
// |  * structure of "E_DB_KEYPAD_WAKEUP"  |
// |---------------------------------------|
//
// write_dbtable_from_mem update the content of gstDbtable and
// structure of specified DB_INDEX
//

void _print_dbtable_info(void)
{
    UBOOT_DEBUG("read_dbtable success...>>>\n");
    UBOOT_DEBUG("read table >>> \n");
    UBOOT_DEBUG("logo  offset[0x%08x] size[0x%08x] end[0x%08x]\n",      (unsigned int)gstDbtable.dbdata[E_DB_LOGO].Offset,        (unsigned int)gstDbtable.dbdata[E_DB_LOGO].Size,       (unsigned int)(gstDbtable.dbdata[E_DB_LOGO].Offset       + gstDbtable.dbdata[E_DB_LOGO].Size));
    UBOOT_DEBUG("music offset[0x%08x] size[0x%08x] end[0x%08x]\n",      (unsigned int)gstDbtable.dbdata[E_DB_MUSIC].Offset,       (unsigned int)gstDbtable.dbdata[E_DB_MUSIC].Size,      (unsigned int)(gstDbtable.dbdata[E_DB_MUSIC].Offset      + gstDbtable.dbdata[E_DB_MUSIC].Size));
    UBOOT_DEBUG("board offset[0x%08x] size[0x%08x] end[0x%08x]\n",      (unsigned int)gstDbtable.dbdata[E_DB_BOARD_PARA].Offset,  (unsigned int)gstDbtable.dbdata[E_DB_BOARD_PARA].Size, (unsigned int)(gstDbtable.dbdata[E_DB_BOARD_PARA].Offset + gstDbtable.dbdata[E_DB_BOARD_PARA].Size));
    UBOOT_DEBUG("panel offset[0x%08x] size[0x%08x] end[0x%08x]\n",      (unsigned int)gstDbtable.dbdata[E_DB_PANEL_PARA].Offset,  (unsigned int)gstDbtable.dbdata[E_DB_PANEL_PARA].Size, (unsigned int)(gstDbtable.dbdata[E_DB_PANEL_PARA].Offset + gstDbtable.dbdata[E_DB_PANEL_PARA].Size));
    UBOOT_DEBUG("ursa 6m30  offset[0x%08x] size[0x%08x] end[0x%08x]\n", (unsigned int)gstDbtable.dbdata[E_DB_URSA_6M30].Offset,   (unsigned int)gstDbtable.dbdata[E_DB_URSA_6M30].Size,  (unsigned int)(gstDbtable.dbdata[E_DB_URSA_6M30].Offset  + gstDbtable.dbdata[E_DB_URSA_6M30].Size));
    UBOOT_DEBUG("ursa  offset[0x%08x] size[0x%08x] end[0x%08x]\n",      (unsigned int)gstDbtable.dbdata[E_DB_URSA].Offset,        (unsigned int)gstDbtable.dbdata[E_DB_URSA].Size,       (unsigned int)(gstDbtable.dbdata[E_DB_URSA].Offset       + gstDbtable.dbdata[E_DB_URSA].Size));
    UBOOT_DEBUG("tcon  offset[0x%08x] size[0x%08x] end[0x%08x]\n",      (unsigned int)gstDbtable.dbdata[E_DB_TCON].Offset,        (unsigned int)gstDbtable.dbdata[E_DB_TCON].Size,       (unsigned int)(gstDbtable.dbdata[E_DB_TCON].Offset       + gstDbtable.dbdata[E_DB_TCON].Size));
#if defined(CONFIG_UPDATE_VCOM_DATA_ENABLE)
    UBOOT_DEBUG("tcon data offset[0x%08x] size[0x%08x] end[0x%08x]\n",  (unsigned int)gstDbtable.dbdata[E_DB_TCON_DATA].Offset,   (unsigned int)gstDbtable.dbdata[E_DB_TCON_DATA].Size,  (unsigned int)(gstDbtable.dbdata[E_DB_TCON_DATA].Offset  + gstDbtable.dbdata[E_DB_TCON_DATA].Size));
#endif
    UBOOT_DEBUG("vb1   offset[0x%08x] size[0x%08x] end[0x%08x]\n",      (unsigned int)gstDbtable.dbdata[E_DB_PNL_VB1].Offset,     (unsigned int)gstDbtable.dbdata[E_DB_PNL_VB1].Size,    (unsigned int)(gstDbtable.dbdata[E_DB_PNL_VB1].Offset    + gstDbtable.dbdata[E_DB_PNL_VB1].Size));
    UBOOT_DEBUG("gopmux  offset[0x%08x] size[0x%08x] end[0x%08x]\n",    (unsigned int)gstDbtable.dbdata[E_DB_PNL_GOPMUX].Offset,  (unsigned int)gstDbtable.dbdata[E_DB_PNL_GOPMUX].Size, (unsigned int)(gstDbtable.dbdata[E_DB_PNL_GOPMUX].Offset + gstDbtable.dbdata[E_DB_PNL_GOPMUX].Size));
    UBOOT_DEBUG("pwm   offset[0x%08x] size[0x%08x] end[0x%08x]\n",      (unsigned int)gstDbtable.dbdata[E_DB_PWM].Offset,         (unsigned int)gstDbtable.dbdata[E_DB_PWM].Size,        (unsigned int)(gstDbtable.dbdata[E_DB_PWM].Offset        + gstDbtable.dbdata[E_DB_PWM].Size));
    UBOOT_DEBUG("misc  offset[0x%08x] size[0x%08x] end[0x%08x]\n",      (unsigned int)gstDbtable.dbdata[E_DB_MISC].Offset,        (unsigned int)gstDbtable.dbdata[E_DB_MISC].Size,       (unsigned int)(gstDbtable.dbdata[E_DB_MISC].Offset       + gstDbtable.dbdata[E_DB_MISC].Size));
    UBOOT_DEBUG("mspi  offset[0x%08x] size[0x%08x] end[0x%08x]\n",      (unsigned int)gstDbtable.dbdata[E_DB_MSPI].Offset,        (unsigned int)gstDbtable.dbdata[E_DB_MSPI].Size,       (unsigned int)(gstDbtable.dbdata[E_DB_MSPI].Offset       + gstDbtable.dbdata[E_DB_MSPI].Size));
    UBOOT_DEBUG("dma  offset[0x%08x] size[0x%08x] end[0x%08x]\n",       (unsigned int)gstDbtable.dbdata[E_DB_DMA].Offset,         (unsigned int)gstDbtable.dbdata[E_DB_DMA].Size,        (unsigned int)(gstDbtable.dbdata[E_DB_DMA].Offset        + gstDbtable.dbdata[E_DB_DMA].Size));
    UBOOT_DEBUG("bootcheck  offset[0x%08x] size[0x%08x] end[0x%08x]\n", (unsigned int)gstDbtable.dbdata[E_DB_IR_BOOTCHECK].Offset, (unsigned int)gstDbtable.dbdata[E_DB_IR_BOOTCHECK].Size, (unsigned int)(gstDbtable.dbdata[E_DB_IR_BOOTCHECK].Offset + gstDbtable.dbdata[E_DB_IR_BOOTCHECK].Size));
    UBOOT_DEBUG("wakeup  offset[0x%08x] size[0x%08x] end[0x%08x]\n",    (unsigned int)gstDbtable.dbdata[E_DB_IR_WAKEUP].Offset,   (unsigned int)gstDbtable.dbdata[E_DB_IR_WAKEUP].Size,  (unsigned int)(gstDbtable.dbdata[E_DB_IR_WAKEUP].Offset  + gstDbtable.dbdata[E_DB_IR_WAKEUP].Size));
    UBOOT_DEBUG("rgbw  offset[0x%08x] size[0x%08x] end[0x%08x]\n",      (unsigned int)gstDbtable.dbdata[E_DB_RGBW].Offset,        (unsigned int)gstDbtable.dbdata[E_DB_RGBW].Size,       (unsigned int)(gstDbtable.dbdata[E_DB_RGBW].Offset       + gstDbtable.dbdata[E_DB_RGBW].Size));
    UBOOT_DEBUG("keypad  offset[0x%08x] size[0x%08x] end[0x%08x]\n",    (unsigned int)gstDbtable.dbdata[E_DB_KEYPAD].Offset,      (unsigned int)gstDbtable.dbdata[E_DB_KEYPAD].Size,     (unsigned int)(gstDbtable.dbdata[E_DB_KEYPAD].Offset     + gstDbtable.dbdata[E_DB_KEYPAD].Size));
    UBOOT_DEBUG("3dlut  offset[0x%08x] size[0x%08x] end[0x%08x]\n",    (unsigned int)gstDbtable.dbdata[E_DB_3DLUT].Offset,      (unsigned int)gstDbtable.dbdata[E_DB_3DLUT].Size,     (unsigned int)(gstDbtable.dbdata[E_DB_3DLUT].Offset     + gstDbtable.dbdata[E_DB_3DLUT].Size));
#if defined(CONFIG_DATA_SEPARATION)
    UBOOT_DEBUG("keypad wakeup  offset[0x%08x] size[0x%08x] end[0x%08x]\n",       (unsigned int)gstDbtable.dbdata[E_DB_KEYPAD_WAKEUP].Offset,   (unsigned int)gstDbtable.dbdata[E_DB_KEYPAD_WAKEUP].Size,  (unsigned int)(gstDbtable.dbdata[E_DB_KEYPAD_WAKEUP].Offset  + gstDbtable.dbdata[E_DB_KEYPAD_WAKEUP].Size));
#endif
#if defined(CONFIG_VOICE_CM4)
    UBOOT_DEBUG("Mic config  offset[0x%08x] size[0x%08x] end[0x%08x]\n",       (unsigned int)gstDbtable.dbdata[E_DB_MIC_CONFIG].Offset,   (unsigned int)gstDbtable.dbdata[E_DB_MIC_CONFIG].Size,  (unsigned int)(gstDbtable.dbdata[E_DB_MIC_CONFIG].Offset  + gstDbtable.dbdata[E_DB_MIC_CONFIG].Size));
#endif
}

int read_dbtable(U32 u32DbtableOffset)
{
    if(-1 == raw_read((U32)&gstDbtable,u32DbtableOffset,sizeof(gstDbtable)))
    {
        UBOOT_ERROR("ERROR: read_mmc_dbtable fail...>>>\n");
        return -1;
    }
    else
    {
        _print_dbtable_info();
    }
/*    U32 checksum = 0,savesum = 0;
    checksum = crc32(0, (unsigned char *)&gstDbtable, sizeof(ST_DBDATA)*E_DB_MAX);
    savesum = gstDbtable.u32CrcCheck;

    if(checksum != savesum)
    {
        UBOOT_ERROR("Error : savesum =%08x , checksum= %08x \n",savesum,checksum);
        UBOOT_ERROR("Reload the dbtable from AP !!!\n");
//        return write_dbtable(u32DbtableOffset);
    }
*/
    return 0;
}


int count_data_crc32_cmp(U32 addr,int size, DB_INDEX db_index)
{
    int ret = -1;
    U32 checksum,savesum;
	
	checksum = 0;
    crc32((unsigned char *)addr,size,&checksum);

    savesum = gstDbtable.dbdata[db_index].u32CrcCheck;

    if(checksum == savesum)
    {
        UBOOT_DEBUG("## CRC check done, %s\n", sDB_INDEX[db_index]);
        ret = 0;
    }
    else
    {
        UBOOT_ERROR("checksum :0X%x ; savesum :0X%x\n",(unsigned int)checksum,(unsigned int)savesum);
        UBOOT_ERROR("## CRC check Error, %s\n", sDB_INDEX[db_index]);
//        uenv_update_value("db_table","0");
    }
    return ret;
}

int Read_FlashDataToAddr(U32 u32DstAddr, DB_INDEX db_index)
{
	int ret = -1;
    UBOOT_TRACE("IN\n");
    UBOOT_DEBUG("gstDbtable.dbdata[%s] Offset =:0x%x ... Size=: 0x%x\n",
                sDB_INDEX[db_index],
                (unsigned int)gstDbtable.dbdata[db_index].Offset,
                (unsigned int)gstDbtable.dbdata[db_index].Size);

    if(-1 == raw_read(u32DstAddr, gstDbtable.dbdata[db_index].Offset, gstDbtable.dbdata[db_index].Size))
    {
        UBOOT_ERROR("ERROR: Read_FlashDataToAddr fail...>>>\n");
    }
    else
    {
        UBOOT_DEBUG("Read_FlashDataToAddr success...>>>\n");
        //crc check
        if(count_data_crc32_cmp(u32DstAddr,gstDbtable.dbdata[db_index].Size,db_index)==-1)
        {
            UBOOT_ERROR("check FlashDataToAddr fail..>>>\n");
            return ret;
        }
        else
        {
            ret = 0;
        }

		ret = 0;
    }
    UBOOT_TRACE("OK\n");
    return ret;
}

int Read_BoardParaFromflash(st_board_para * board_data)
{
    int ret = -1;
    ret = Read_FlashDataToAddr((U32)board_data, E_DB_BOARD_PARA);
    return ret;
}

int Read_PanelParaFromflash(PanelType * panel_data)
{
    int ret = -1;
    ret = Read_FlashDataToAddr((U32)panel_data, E_DB_PANEL_PARA);
    UBOOT_DEBUG("panel_data.m_wPanelVStart=: 0x%x\n",panel_data->m_wPanelVStart);
    UBOOT_DEBUG("panel_data.m_wPanelWidth=: 0x%x\n",panel_data->m_wPanelWidth);
    UBOOT_DEBUG("panel_data.m_wPanelHeight=: 0x%x\n",panel_data->m_wPanelHeight);

    return ret;
}

int Read_TConFromFlash(U32 u32TConAddr)
{
    int ret = 0;
    ret = Read_FlashDataToAddr(u32TConAddr, E_DB_TCON);
    return ret;
}

int Read_Gop_Mux_ParaFromFlash(st_gopmux_para *gopmux_para)
{
    int ret = -1;
    memset(gopmux_para, 0, sizeof(st_gopmux_para));
    ret = Read_FlashDataToAddr((U32)gopmux_para, E_DB_PNL_GOPMUX);

    UBOOT_DEBUG("gopmux_para.m_u16SettingCounts=: 0x%x\n",gopmux_para->m_u16SettingCounts);
    UBOOT_DEBUG("gopmux_para.m_u16Setting0GopIndex=: 0x%x\n",gopmux_para->m_u16Setting0GopIndex);
    UBOOT_DEBUG("gopmux_para.m_u16Setting1GopIndex=: 0x%x\n",gopmux_para->m_u16Setting1GopIndex);
    UBOOT_DEBUG("gopmux_para.m_u16Setting2GopIndex=: 0x%x\n",gopmux_para->m_u16Setting2GopIndex);
    UBOOT_DEBUG("gopmux_para.m_u16Setting3GopIndex=: 0x%x\n",gopmux_para->m_u16Setting3GopIndex);
    UBOOT_DEBUG("gopmux_para.m_u16Setting4GopIndex=: 0x%x\n",gopmux_para->m_u16Setting4GopIndex);
    return ret;
}

int Load_DataToDbBuffer(U32 u32DbtableOffset, DB_INDEX db_index, U32 pu32DataAddr)
{
	UBOOT_TRACE("IN\n");
    UBOOT_DEBUG("gstDbtable.dbdata[%s] Offset =:0x%x ... Size=: 0x%x\n",
                sDB_INDEX[db_index],
                (int)gstDbtable.dbdata[db_index].Offset,
                (int)gstDbtable.dbdata[db_index].Size);
	// copy data to db pool memory buffer
    memcpy( (void*)(pDbBufferAddr + MPoolVolumeOffset(gstDbtable.dbdata[db_index].Offset,u32DbtableOffset)),
            (void*)pu32DataAddr,
            gstDbtable.dbdata[db_index].Size);

    count_data_crc32_save(pu32DataAddr,gstDbtable.dbdata[db_index].Size,db_index);
	UBOOT_TRACE("OK\n");
	return 0;
}

#define ENABLE_DISPLAY_LOGO 1

int Read_LogoToDisplayAddr(U32 u32LogoAddr)
{
    int ret = -1;
    ret = Read_FlashDataToAddr(u32LogoAddr, E_DB_LOGO);
    return ret;
}
//#endif

#define CONFIG_PANEL_INIT 1


int Read_PnlVb1FromFlash(pnl_VB1ChannelOrder * channelOrder_data)
{
    int ret = 0;
    UBOOT_TRACE("IN\n");
    memset(channelOrder_data, 0, sizeof(pnl_VB1ChannelOrder));
    ret = Read_FlashDataToAddr((U32)channelOrder_data, E_DB_PNL_VB1);
    UBOOT_DEBUG("channelOrder_data.u8Vb116vOrder 0             = 0x%x\n", channelOrder_data->u8Vb116vOrder[0]);
    UBOOT_DEBUG("channelOrder_data.u8Vb116vOrder 1             = 0x%x\n", channelOrder_data->u8Vb116vOrder[1]);
    UBOOT_DEBUG("channelOrder_data.u8Vb116vOrder 2             = 0x%x\n", channelOrder_data->u8Vb116vOrder[2]);
    UBOOT_DEBUG("channelOrder_data.u8Vb116vOrder 3             = 0x%x\n", channelOrder_data->u8Vb116vOrder[3]);
    UBOOT_DEBUG("channelOrder_data.u8Vb116vOrder 4             = 0x%x\n", channelOrder_data->u8Vb116vOrder[4]);
    UBOOT_DEBUG("channelOrder_data.u8Vb116vOrder 5             = 0x%x\n", channelOrder_data->u8Vb116vOrder[5]);
    UBOOT_DEBUG("channelOrder_data.u8Vb116vOrder 6             = 0x%x\n", channelOrder_data->u8Vb116vOrder[6]);
    UBOOT_DEBUG("channelOrder_data.u8Vb116vOrder 7             = 0x%x\n", channelOrder_data->u8Vb116vOrder[7]);
    UBOOT_DEBUG("channelOrder_data.u8Vb18vOrder 0             = 0x%x\n", channelOrder_data->u8Vb18vOrder[0]);
    UBOOT_DEBUG("channelOrder_data.u8Vb18vOrder 1             = 0x%x\n", channelOrder_data->u8Vb18vOrder[1]);
    UBOOT_DEBUG("channelOrder_data.u8Vb18vOrder 2             = 0x%x\n", channelOrder_data->u8Vb18vOrder[2]);
    UBOOT_DEBUG("channelOrder_data.u8Vb18vOrder 3             = 0x%x\n", channelOrder_data->u8Vb18vOrder[3]);
    UBOOT_DEBUG("channelOrder_data.u8Vb18vOrder 4             = 0x%x\n", channelOrder_data->u8Vb18vOrder[4]);
    UBOOT_DEBUG("channelOrder_data.u8Vb18vOrder 5             = 0x%x\n", channelOrder_data->u8Vb18vOrder[5]);
    UBOOT_DEBUG("channelOrder_data.u8Vb18vOrder 6             = 0x%x\n", channelOrder_data->u8Vb18vOrder[6]);
    UBOOT_DEBUG("channelOrder_data.u8Vb18vOrder 7             = 0x%x\n", channelOrder_data->u8Vb18vOrder[7]);
    UBOOT_DEBUG("channelOrder_data.u8Vb18vOrder 0             = 0x%x\n", channelOrder_data->u8Vb14vOrder[0]);
    UBOOT_DEBUG("channelOrder_data.u8Vb14vOrder 1             = 0x%x\n", channelOrder_data->u8Vb14vOrder[1]);
    UBOOT_DEBUG("channelOrder_data.u8Vb14vOrder 2             = 0x%x\n", channelOrder_data->u8Vb14vOrder[2]);
    UBOOT_DEBUG("channelOrder_data.u8Vb14vOrder 3             = 0x%x\n", channelOrder_data->u8Vb14vOrder[3]);
    UBOOT_DEBUG("channelOrder_data.u8Vb14vOrder 4             = 0x%x\n", channelOrder_data->u8Vb14vOrder[4]);
    UBOOT_DEBUG("channelOrder_data.u8Vb14vOrder 5             = 0x%x\n", channelOrder_data->u8Vb14vOrder[5]);
    UBOOT_DEBUG("channelOrder_data.u8Vb14vOrder 6             = 0x%x\n", channelOrder_data->u8Vb14vOrder[6]);
    UBOOT_DEBUG("channelOrder_data.u8Vb14vOrder 7             = 0x%x\n", channelOrder_data->u8Vb14vOrder[7]);
    UBOOT_DEBUG("channelOrder_data.u8Vb11vOrder 0             = 0x%x\n", channelOrder_data->u8Vb11vOrder[0]);
    UBOOT_DEBUG("channelOrder_data.u8Vb11vOrder 1             = 0x%x\n", channelOrder_data->u8Vb11vOrder[1]);
    UBOOT_DEBUG("channelOrder_data.u8Vb11vOrder 2             = 0x%x\n", channelOrder_data->u8Vb11vOrder[2]);
    UBOOT_DEBUG("channelOrder_data.u8Vb11vOrder 3             = 0x%x\n", channelOrder_data->u8Vb11vOrder[3]);
    UBOOT_DEBUG("channelOrder_data.u8Vb11vOrder 4             = 0x%x\n", channelOrder_data->u8Vb11vOrder[4]);
    UBOOT_DEBUG("channelOrder_data.u8Vb11vOrder 5             = 0x%x\n", channelOrder_data->u8Vb11vOrder[5]);
    UBOOT_DEBUG("channelOrder_data.u8Vb11vOrder 6             = 0x%x\n", channelOrder_data->u8Vb11vOrder[6]);
    UBOOT_DEBUG("channelOrder_data.u8Vb11vOrder 7             = 0x%x\n", channelOrder_data->u8Vb11vOrder[7]);
    UBOOT_TRACE("OK\n");
    return ret;
}

int Load_MiscSetting_ToFlash(U32 u32DbtableOffset)
{
    int ret = -1;
    UBOOT_TRACE("IN\n");
    ret = Load_DataToDbBuffer(u32DbtableOffset, E_DB_MISC, (U32)&gstSysMiscSetting);
    UBOOT_DEBUG("gstSysMiscSetting.m_u32MusicVol               = 0x%x\n", (unsigned int)gstSysMiscSetting.m_u32MusicVol);
    UBOOT_DEBUG("gstSysMiscSetting.m_u8LogoGopIdx              = 0x%x\n", gstSysMiscSetting.m_u8LogoGopIdx);
    UBOOT_DEBUG("gstSysMiscSetting.m_u16Panel_SwingLevel       = 0x%x\n", gstSysMiscSetting.m_u16Panel_SwingLevel);
    UBOOT_DEBUG("gstSysMiscSetting.m_u8MirrorMode              = 0x%x\n", gstSysMiscSetting.m_u8MirrorMode);
    UBOOT_DEBUG("gstSysMiscSetting.m_u16Panel_ext_type         = 0x%x\n", gstSysMiscSetting.m_u16Panel_ext_type);
    UBOOT_DEBUG("gstSysMiscSetting.m_Panel_LVDS_Connect_Type   = %s\n"  , gstSysMiscSetting.m_Panel_LVDS_Connect_Type);
    UBOOT_DEBUG("gstSysMiscSetting.m_u16PanelDCLK              = 0x%x\n", gstSysMiscSetting.m_u16PanelDCLK);
    UBOOT_DEBUG("gstSysMiscSetting.m_u32ursa_type              = 0x%x\n", (unsigned int)gstSysMiscSetting.m_u32ursa_type);
    UBOOT_DEBUG("gstSysMiscSetting.m_Ursa_Bin_Name             = %s\n"  , gstSysMiscSetting.m_Ursa_Bin_Name);
    UBOOT_DEBUG("gstSysMiscSetting.m_u8PixelShiftEnable        = 0x%x\n", gstSysMiscSetting.m_u8PixelShiftEnable);
    UBOOT_DEBUG("gstSysMiscSetting.m_u8MOD_H_MirrorMode        = 0x%x\n", gstSysMiscSetting.m_u8MOD_H_MirrorMode);
    UBOOT_DEBUG("gstSysMiscSetting.m_u8VideoMirrorMode         = 0x%x\n", gstSysMiscSetting.m_u8VideoMirrorMode);
    UBOOT_DEBUG("gstSysMiscSetting.m_u16OsdWidth         = %d\n", gstSysMiscSetting.m_u16OsdWidth);
    UBOOT_DEBUG("gstSysMiscSetting.m_u16OsdHeight         = %d\n", gstSysMiscSetting.m_u16OsdHeight);
    UBOOT_TRACE("OK\n");
    return ret;
}

int Read_MiscSetting_ToFlash(st_sys_misc_setting * misc_data)
{
    int ret = -1;
    memset(misc_data, 0, sizeof(st_sys_misc_setting));
    ret = Read_FlashDataToAddr((U32)misc_data, E_DB_MISC);
    UBOOT_DEBUG("misc_data->m_u32MusicVol               =: 0x%x\n", (unsigned int)misc_data->m_u32MusicVol);
    UBOOT_DEBUG("misc_data->m_u8LogoGopIdx              =: 0x%x\n", misc_data->m_u8LogoGopIdx);
    UBOOT_DEBUG("misc_data->m_u16Panel_SwingLevel       =: 0x%x\n", misc_data->m_u16Panel_SwingLevel);
    UBOOT_DEBUG("misc_data->m_u8MirrorMode              =: 0x%x\n", misc_data->m_u8MirrorMode);
    UBOOT_DEBUG("misc_data->m_u16Panel_ext_type         =: 0x%x\n", misc_data->m_u16Panel_ext_type);
    UBOOT_DEBUG("misc_data->m_Panel_LVDS_Connect_Type   =: %s\n"  , misc_data->m_Panel_LVDS_Connect_Type);
    UBOOT_DEBUG("misc_data->m_u16PanelDCLK              =: 0x%x\n", misc_data->m_u16PanelDCLK);
    UBOOT_DEBUG("misc_data->m_u32ursa_type              =: 0x%x\n", (unsigned int)misc_data->m_u32ursa_type);
    UBOOT_DEBUG("misc_data->m_Ursa_Bin_Name             =: %s\n"  , misc_data->m_Ursa_Bin_Name);
    UBOOT_DEBUG("misc_data.m_u8PixelShiftEnable         =: 0x%x\n", misc_data->m_u8PixelShiftEnable);
    UBOOT_DEBUG("misc_data->m_u8MOD_H_MirrorMode        =: 0x%x\n", misc_data->m_u8MOD_H_MirrorMode);
    UBOOT_DEBUG("misc_data->m_u8VideoMirrorMode         =: 0x%x\n", misc_data->m_u8VideoMirrorMode);
    UBOOT_DEBUG("misc_data->m_u16OsdWidth               = %d\n", misc_data->m_u16OsdWidth);
    UBOOT_DEBUG("misc_data->m_u16OsdHeight              = %d\n", misc_data->m_u16OsdHeight);
    return ret;
}

int Load_PWMSetting_ToFlash(U32 u32DbtableOffset)
{
    int ret = -1;
    UBOOT_TRACE("IN\n");
    ret = Load_DataToDbBuffer(u32DbtableOffset, E_DB_PWM, (U32)&gstPWMSetting);
    UBOOT_DEBUG("gstPWMSetting.m_u32PWMPeriod              = 0x%x\n", (unsigned int)gstPWMSetting.m_u32PWMPeriod);
    UBOOT_DEBUG("gstPWMSetting.m_u16DivPWM                 = 0x%x\n", gstPWMSetting.m_u16DivPWM);
    UBOOT_DEBUG("gstPWMSetting.m_u32PWMDuty                = 0x%x\n", (unsigned int)gstPWMSetting.m_u32PWMDuty);
    UBOOT_DEBUG("gstPWMSetting.m_bPolPWM                   = 0x%x\n", gstPWMSetting.m_bPolPWM);
    UBOOT_DEBUG("gstPWMSetting.m_u16maxPWM                 = 0x%x\n", gstPWMSetting.m_u16maxPWM);
    UBOOT_DEBUG("gstPWMSetting.m_u16minPWM                 = 0x%x\n", gstPWMSetting.m_u16minPWM);
    UBOOT_DEBUG("gstPWMSetting.m_u16PWMPort                = 0x%x\n", gstPWMSetting.m_u16PWMPort);
    UBOOT_TRACE("OK\n");
    return ret;
}

int Read_PWMSetting_ToFlash(st_pwm_setting * pwm_data)
{
    int ret = -1;
    ret = Read_FlashDataToAddr((U32)pwm_data, E_DB_PWM);
    UBOOT_DEBUG("pwm_data->m_u32PWMPeriod              = 0x%x\n", (unsigned int)pwm_data->m_u32PWMPeriod);
    UBOOT_DEBUG("pwm_data->m_u16DivPWM                 = 0x%x\n", pwm_data->m_u16DivPWM);
    UBOOT_DEBUG("pwm_data->m_u32PWMDuty                = 0x%x\n", (unsigned int)pwm_data->m_u32PWMDuty);
    UBOOT_DEBUG("pwm_data->m_bPolPWM                   = 0x%x\n", pwm_data->m_bPolPWM);
    UBOOT_DEBUG("pwm_data->m_u16maxPWM                 = 0x%x\n", pwm_data->m_u16maxPWM);
    UBOOT_DEBUG("pwm_data->m_u16minPWM                 = 0x%x\n", pwm_data->m_u16minPWM);
    UBOOT_DEBUG("pwm_data->m_u16PWMPort                = 0x%x\n", pwm_data->m_u16PWMPort);
    return ret;
}
