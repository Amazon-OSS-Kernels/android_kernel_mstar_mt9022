# SPDX-License-Identifier: (GPL-2.0-only OR BSD-3-Clause) */
#
# Copyright (c) 2020 MediaTek Inc.
#
import re
import os
import sys
import datetime
import difflib
from os.path import join, getsize, dirname, abspath

filename    =   re.compile(r'^ *\/\/ *(?i)file *: *(\w*.h)');
board_id    =   re.compile(r'^ *\/\/ *(?i)Board ID *: *(\w*)');
bonding     =   re.compile(r'^ *\/\/ *(?i)Bonding *: *(\w*)');
src_num     =   re.compile(r'^ *\/\/ *(?i)Source Number *: *(\w*)');
src_ext     =   re.compile(r'^ *\/\/ *(?i)Source extend *: *(\w*)');
miu0_type   =   re.compile(r'^ *\/\/ *(?i)Miu0 Type *: *(\w*)');
miu0_MB     =   re.compile(r'^ *\/\/ *(?i)Miu0 Size MB *: *(\w*)');
miu0_vendor =   re.compile(r'^ *\/\/ *(?i)Miu0 vendor *: *(\w*)');
miu1_type   =   re.compile(r'^ *\/\/ *(?i)Miu1 Type *: *(\w*)');
miu1_MB     =   re.compile(r'^ *\/\/ *(?i)Miu1 Size MB *: *(\w*)');
miu1_vendor =   re.compile(r'^ *\/\/ *(?i)Miu1 vendor *: *(\w*)');
wriu =          re.compile(r'^ *wriu {1,}-w {1,}0x(\w*) {1,}0x(\w*)');
wriu_dc =       re.compile(r'^ *wriu {1,}-w {1,}0x(\w*) {1,}0x(\w*) *\/\/ *(?i)dc *: *wriu {1,}-w {1,}0x(\w*) {1,}0x(\w*)');
wriu_diff =     re.compile(r'^ *wriu {1,}-w {1,}0x(\w*) {1,}0x(\w*) *\/\/ *src diff*');
#table_start =   re.compile(r'^ *\/\/ *start table *\((\w+)\)');
table_start =   re.compile(r'^ *\/\/ *start table');
table_end   =   re.compile(r'^ *\/\/ *end table');
str_start   =   re.compile(r'^ *\/\/ *str start');
str_end     =   re.compile(r'^ *\/\/ *str end');
delay       =   re.compile(r'^ *(?i)wait *(\d*)');
annotation  =   re.compile(r'^ *\/\/');
empty       =   re.compile(r'^[ \t\r\n]*$');
CMD_DELAY = "CMD_DELAYUS"
CMD_WREG  = "CMD_WREG_16"
CMD_END = "CMD_END"
CMD_AC = "E_AC"
CMD_DC = "E_DC"
REG_TYPE_NORMAL = "REG_MIU"
REG_TYPE_DQS = "REG_DQS"

RegBankList = [
                "0x1012", "0x110d", "0x1515", "0x152b", "0x1615",
                "0x1006", "0x1616", "0x1516", "0x152c", "0x1622",
                "0x3102", "0x3103", "0x3104", "0x3105", "0x3106", "0x3107", "0x3108", "0x3109", "0x310a",
                "0x110e", "0x113b",
                "0x301a", "0x3110"
              ]

Miu_TableAlign_Size = 0x1000
Miu_TableOffset_Address = 0x2e000

################################################################################################
# AutoGen architecture
# 0 : build in
# 1 : Reload
################################################################################################

AutoGen_Arch = 0

################################################################################################
# Function
################################################################################################
def Miu_Script_Folder_By_Board_Name(BoardName):
    FolderName = ""
    if (len(BoardName) == 0):
        FolderName = "fpga"
    else:
        FolderName = BoardName.split("_")[0]
    return FolderName

def Miu_Write_Header(OutputBuf):
    now = datetime.datetime.now()
    OutputBuf.append("/*\n")
    OutputBuf.append(" * Copyright (c) [" + str(now.year) + "], MediaTek Inc. All rights reserved.\n")
    OutputBuf.append(" *\n")
    OutputBuf.append(" * This software/firmware and related documentation (\"MediaTek Software\") are\n")
    OutputBuf.append(" * protected under relevant copyright laws.\n")
    OutputBuf.append(" * The information contained herein is confidential and proprietary to\n")
    OutputBuf.append(" * MediaTek Inc. and/or its licensors.\n")
    OutputBuf.append(" * Except as otherwise provided in the applicable licensing terms with\n")
    OutputBuf.append(" * MediaTek Inc. and/or its licensors, any reproduction, modification, use or\n")
    OutputBuf.append(" * disclosure of MediaTek Software, and information contained herein, in whole\n")
    OutputBuf.append(" * or in part, shall be strictly prohibited.\n")
    OutputBuf.append(" */\n")
    OutputBuf.append("\n")

def Miu_AutoGen_bootHeader(SrcPath):
    FindString = False

    OpenFileName = SrcPath + "boot.inc"
    if (not os.path.isfile(OpenFileName)):
        print OpenFileName + " not exist"
        return

    OutputBuf = []
    Miu_Write_Header(OutputBuf)
    OutputBuf.append("#ifndef _BOARD_H_\n")
    OutputBuf.append("#include \"Board.h\"\n")
    OutputBuf.append("#endif\n")
    OutputBuf.append("\n")
    OutputBuf.append("#ifndef _BOOT_H_\n")
    OutputBuf.append("#define _BOOT_H_\n")
    OutputBuf.append("\n")

    with open(OpenFileName) as InputFileHandler:
        for InputLineData in InputFileHandler:
            if (InputLineData.find("Bist len start") != -1):
                FindString = True
                continue
            if (FindString == True):
                if (InputLineData.find("Bist len end") != -1):
                    OutputBuf.append("\n")
                    OutputBuf.append("#endif")
                    break
                if (InputLineData.find("BIST") != -1) and (InputLineData.find("LEN") != -1):
                    BistVal = InputLineData.split("=")
                    OutputBuf.append("#define " + BistVal[0] + BistVal[1].lstrip())
                else:
                    OutputBuf.append(InputLineData)
    InputFileHandler.close()

    OpenFileName = SrcPath + "boot.h"
    OutputBuf = "".join(OutputBuf)
    OutputFileHandler = open(OpenFileName, "w")
    OutputFileHandler.write(OutputBuf)
    OutputFileHandler.close()

    print "Output boot header: " + OpenFileName

def Miu_ReadData_by_Keywoard(FileName, KeyWord):
    DataBuf = ""

    with open(FileName) as InputFileHandler:
        for InputLineData in InputFileHandler:        
            if (InputLineData.find(KeyWord) != -1):
                DataBuf = InputLineData.split("=")
                DataBuf = DataBuf[1].split("\n")
                return DataBuf[0]
    InputFileHandler.close();

def Miu_AutoGen_MiuVersion(SrcPath):
    OpenFileName = SrcPath + "/miu_version.txt"
    if (not os.path.isfile(OpenFileName)):
        print OpenFileName + " not exist"
        return

    MiuBoardType = Miu_ReadData_by_Keywoard(OpenFileName, "BOARD_NO")
    MiuBoardType = MiuBoardType + "-"
    MiuBoardType = MiuBoardType + Miu_ReadData_by_Keywoard(OpenFileName, "PCB_LAYER")
    MiuBoardType = MiuBoardType + "-"
    MiuBoardType = MiuBoardType + Miu_ReadData_by_Keywoard(OpenFileName, "PCB_LAYER_2")
    MiuBoardType = MiuBoardType + "-"
    MiuBoardType = MiuBoardType + Miu_ReadData_by_Keywoard(OpenFileName, "MIU_VER")
    MiuBoardType = MiuBoardType + "-"
    MiuDate = Miu_ReadData_by_Keywoard(OpenFileName, "MIU_DATE")

    OutputBuf = []
    Miu_Write_Header(OutputBuf)
    OutputBuf.append("#ifndef _MIU_VER_H_\n")
    OutputBuf.append("#define _MIU_VER_H_\n")
    OutputBuf.append("\n")
    OutputBuf.append("#include \"miu_inc.h\"\n")
    OutputBuf.append("\n")
    OutputBuf.append("const char MiuBoardType[] = \"" + MiuBoardType + "\";\n")
    OutputBuf.append("const char MiuDate[] = \"" + MiuDate + "\";\n")
    OutputBuf.append("\n")
    OutputBuf.append("#endif")

    OpenFileName = SrcPath + "/../../miu_version.h"
    OutputBuf = "".join(OutputBuf)
    OutputFileHandler = open(OpenFileName, "w")
    OutputFileHandler.write(OutputBuf)
    OutputFileHandler.close()

    print "Output Miu version: " + OpenFileName

def Miu_AutoGen_AddrHeader(SrcPath):
    FindString = False

    OpenFileName = SrcPath + "/mstar_addr.inc"
    if (not os.path.isfile(OpenFileName)):
        print OpenFileName + " not exist"
        return

    OutputBuf = []
    Miu_Write_Header(OutputBuf)

    with open(OpenFileName) as InputFileHandler:
        for InputLineData in InputFileHandler:
            if (InputLineData.find("_MSTAR_ADDR_INC_") != -1):
                FindString = True
            if (FindString == True):
                if (InputLineData.startswith("#") == False) and (InputLineData.startswith("\n") == False):
                    AddrString = InputLineData.split("=")
                    OutputBuf.append("#define " + AddrString[0] + AddrString[1])
                else:
                    OutputBuf.append(InputLineData)
    InputFileHandler.close()

    OpenFileName = SrcPath + "mstar_addr.h"
    OutputBuf = "".join(OutputBuf)
    OutputFileHandler = open(OpenFileName, "w")
    OutputFileHandler.write(OutputBuf)
    OutputFileHandler.close()

    print "Output addr header: " + OpenFileName

def Miu_Version_Gen_vendor(miu_vendor):
    ddr_pkg = miu_vendor.split("_")[0]
    ddr_vendor = "0x00"

    if (ddr_pkg.upper().find("MCP") != -1):
        ddr_vendor = miu_vendor.split("_")[1]
        print "ddr_vendor = " + ddr_vendor.upper()
        if (ddr_vendor.upper().find("SAMSUNG") != -1):
            ddr_vendor = "0x01"
        elif (ddr_vendor.upper().find("MICRON") != -1):
            ddr_vendor = "0x02"
        elif (ddr_vendor.upper().find("HYNIX") != -1):
            ddr_vendor = "0x03"
        elif (ddr_vendor.upper().find("NANYA") != -1):
            ddr_vendor = "0x04"
        elif (ddr_vendor.upper().find("WINBOND") != -1):
            ddr_vendor = "0x05"
        elif (ddr_vendor.upper().find("ETRON") != -1):
            ddr_vendor = "0x06"
        else:
            print "Unknow MCP vendor"

    return ddr_vendor

def Miu_Version_Gen_Info(miu_type, miu_size, miu_vendor):
    ddr_type = miu_type.split("_")[0]
    ddr_mode = miu_type.split("_")[2][0]
    ddr_pkg = miu_vendor.split("_")[0]

    if (ddr_type.upper().find("DDR3") != -1):
        ddr_type = "0"
    else:
        ddr_type = "1"

    if (ddr_pkg.upper().find("MCP") != -1):
        ddr_pkg = "0"
    else:
        ddr_pkg = "1"

    #MB to Mb
    ddr_size = int(miu_size) * 8

    if (ddr_size <= 8192):
        ddr_size = ddr_size / 1024
    else:
        ddr_size = (ddr_size - 8192) / (512 * 8) + 8

    miu_info = "0x" + str('{0:01x}'.format(ddr_size)).lower() + ddr_type + ddr_pkg + ddr_mode
    return miu_info

def Miu_Info_Get_by_Keyword(MiuSrcInfo, keyword):
    InfoList = MiuSrcInfo.split(",");
    for info in InfoList:
        if info.split("=")[0].lower() == keyword.lower():
            return info.split("=")[1]

    return "none"

def Miu_Info_Get_Board(MiuSrcInfo):
    return MiuSrcInfo.split(",")[0]

def Miu_Info_Get_Bonding(MiuSrcInfo):
    return Miu_Info_Get_by_Keyword(MiuSrcInfo, "bonding")

def Miu_Info_Get_SourceNumber(MiuSrcInfo):
    return Miu_Info_Get_by_Keyword(MiuSrcInfo, "src_num")

def Miu_Info_Get_ExtendBase(MiuSrcInfo):
    return Miu_Info_Get_by_Keyword(MiuSrcInfo, "src_ext")

def Miu_Info_Get_Type(MiuSrcInfo, index):
    keyword = "type" + str(index)
    return Miu_Info_Get_by_Keyword(MiuSrcInfo, keyword)

def Miu_Info_Get_Size(MiuSrcInfo, index):
    keyword = "size" + str(index)
    return Miu_Info_Get_by_Keyword(MiuSrcInfo, keyword)

def Miu_Info_Get_Vendor(MiuSrcInfo, index):
    keyword = "vendor" + str(index)
    return Miu_Info_Get_by_Keyword(MiuSrcInfo, keyword)

def Miu_Check_MiuVersion_Support(MiuSrcInfo):
    TempStr = Miu_Info_Get_Vendor(MiuSrcInfo, 0)
    if TempStr == "none":
        return False
    return True

def Miu_Info_Get_Board_by_SrcNum(SrcList, index):
    for MiuSrcInfo in SrcList:
        MiuSrcNum = Miu_Info_Get_SourceNumber(MiuSrcInfo);
        if (MiuSrcNum == index):
            return Miu_Info_Get_Board(MiuSrcInfo)

def Miu_SrcList_Sorting(SrcList):
    SrcInfoList = []
    for MiuSrcInfo in SrcList:
        if len(SrcInfoList) == 0:
            SrcInfoList.append(MiuSrcInfo);
        else:
            CurSrcInfo = Miu_Info_Get_SourceNumber(MiuSrcInfo)
            InfoIndex = 0
            for SrcInfoTmp in SrcInfoList:
                SrcInfo = Miu_Info_Get_SourceNumber(SrcInfoTmp)
                if (int(CurSrcInfo) < int(SrcInfo)):
                    SrcInfoList.insert(InfoIndex, MiuSrcInfo)
                    break
                else:
                    if (InfoIndex + 1 == len(SrcInfoList)):
                        SrcInfoList.append(MiuSrcInfo);
                    else:
                        InfoIndex = InfoIndex + 1

    return SrcInfoList

def Miu_AutoGen_SrcHeader(TargetPath, SrcList, ChipName):
    OutputBuf = []
    Miu_Write_Header(OutputBuf)
    OutputBuf.append("#ifndef _MIU_SRC_INC_\n")
    OutputBuf.append("#define _MIU_SRC_INC_\n")
    OutputBuf.append("\n")

    OutputBuf.append("#define MIU_MAX_SUPPORT_NUM                      " + str(len(SrcList)) + "\n")
    OutputBuf.append("\n")

    SrcInfoList = Miu_SrcList_Sorting(SrcList);

    for MiuSrcInfo in SrcInfoList:
        SrcInfo = MiuSrcInfo.split(",")
        #print MiuSrcInfo
        if (len(SrcInfo) < 2):
            break;
        SrcNumStr = Miu_Info_Get_SourceNumber(MiuSrcInfo)
        if (int(SrcNumStr) > 3):
            SrcNumStr = SrcNumStr + "TH"
        elif (int(SrcNumStr) == 3):
            SrcNumStr = SrcNumStr + "RD"
        elif (int(SrcNumStr) == 2):
            SrcNumStr = SrcNumStr + "ND"
        else:
            SrcNumStr = SrcNumStr + "ST"

        SrcExtStr = Miu_Info_Get_ExtendBase(MiuSrcInfo)

        OutputBuf.append("#define MIU0_" + SrcNumStr + "_BONDING                         " + Miu_Info_Get_Bonding(MiuSrcInfo) + "\n")
        if (SrcExtStr == "none"):
            OutputBuf.append("#define MIU0_" + SrcNumStr + "_TABLE                           " + SrcInfo[0] + "\n")
            OutputBuf.append("#define MIU0_" + SrcNumStr + "_TABLE_EXT                       NULL\n")
        else:
            OutputBuf.append("#define MIU0_" + SrcNumStr + "_TABLE                           " + Miu_Info_Get_Board_by_SrcNum(SrcInfoList, SrcExtStr) + "\n")
            OutputBuf.append("#define MIU0_" + SrcNumStr + "_TABLE_EXT                       " + Miu_Info_Get_Board(MiuSrcInfo) + "\n")

        if Miu_Check_MiuVersion_Support(MiuSrcInfo) == False:
            continue

        #For MIU version
        miu0_type = Miu_Info_Get_Type(MiuSrcInfo, 0)
        miu0_size = Miu_Info_Get_Size(MiuSrcInfo, 0)
        miu0_vendor = Miu_Info_Get_Vendor(MiuSrcInfo, 0)
        miu1_type = Miu_Info_Get_Type(MiuSrcInfo, 1)
        miu1_size = Miu_Info_Get_Size(MiuSrcInfo, 1)
        miu1_vendor = Miu_Info_Get_Vendor(MiuSrcInfo, 1)

        miu0_info = Miu_Version_Gen_Info(miu0_type, miu0_size, miu0_vendor)
        miu0_speed = str('0x{0:04x}'.format(int(miu0_type.split("_")[1]))).lower()
        miu0_info_vendor = Miu_Version_Gen_vendor(miu0_vendor)

        OutputBuf.append("#define MIU0_" + SrcNumStr + "_INFO                            " + miu0_info + "\n")
        OutputBuf.append("#define MIU0_" + SrcNumStr + "_SPEED                           " + miu0_speed + "\n")
        OutputBuf.append("#define MIU0_" + SrcNumStr + "_VENDOR                          " + miu0_info_vendor + "\n")

        miu1_info = Miu_Version_Gen_Info(miu1_type, miu1_size, miu1_vendor)
        miu1_speed = str('0x{0:04x}'.format(int(miu1_type.split("_")[1]))).lower()
        miu1_info_vendor = Miu_Version_Gen_vendor(miu1_vendor)

        OutputBuf.append("#define MIU1_" + SrcNumStr + "_INFO                            " + miu1_info + "\n")
        OutputBuf.append("#define MIU1_" + SrcNumStr + "_SPEED                           " + miu1_speed + "\n")
        OutputBuf.append("#define MIU1_" + SrcNumStr + "_VENDOR                          " + miu1_info_vendor + "\n")

        miu_total_size = (int(miu0_size) + int(miu1_size)) * 1024 * 1024
        OutputBuf.append("#define MIU_" + SrcNumStr + "_SIZE                             0x" + str('{0:01x}'.format(miu_total_size)).lower() + "\n")
        OutputBuf.append("\n")

    OutputBuf.append("\n")
    OutputBuf.append("#endif")

    OpenFileName = TargetPath + "MIU_"+ ChipName + "_SrcList.h"
    OutputBuf = "".join(OutputBuf)
    OutputFileHandler = open(OpenFileName, "w")
    OutputFileHandler.write(OutputBuf)
    OutputFileHandler.close()

    print "Output Miu srource list  header: " + OpenFileName

def Miu_Check_DqsReg(reg):
    DqsRegList = [
            "0x151510", "0x151512",
            "0x151514", "0x151516",
            "0x151520", "0x151522", "0x151524", "0x151526",
            "0x151528", "0x15152a", "0x15152c", "0x15152e",
            "0x151530", "0x151532", "0x151534", "0x151536",
            "0x151538", "0x15153a", "0x15153c", "0x15153e",
            "0x110d94", "0x110d96", "0x110da4", "0x110da6",
            "0x151580", "0x151582", "0x151584", "0x151586",
            "0x151588", "0x15158a", "0x15158c", "0x15158e",
            "0x151590", "0x151592", "0x151594", "0x151596",
            "0x151598", "0x15159a", "0x15159c", "0x15159e",
            "0x151560", "0x151562",
            "0x110df0",
            "0x110d0e",
            "0x1515f0",
            "0x151610", "0x151612",
            "0x151614", "0x151616",
            "0x151620", "0x151622", "0x151624", "0x151626",
            "0x151628", "0x15162a", "0x15162c", "0x15162e",
            "0x151630", "0x151632", "0x151634", "0x151636",
            "0x151638", "0x15163a", "0x15163c", "0x15163e",
            "0x161694", "0x161696", "0x1616a4", "0x1616a6",
            "0x151680", "0x151682", "0x151684", "0x151686",
            "0x151688", "0x15168a", "0x15168c", "0x15168e",
            "0x151690", "0x151692", "0x151694", "0x151696",
            "0x151698", "0x15169a", "0x15169c", "0x15169e",
            "0x151660", "0x151662",
            "0x1616f0",
            "0x16160e",
            "0x1516f0",
            ]

    for DqsReg in DqsRegList:
        if (str(DqsReg).lower().find(reg.lower()) != -1):
            return True

    return False

def Miu_RegToEnum(reg):

    bank = reg[0:4]

    for RegBank in RegBankList:
        if (str(RegBank).lower().find(bank.lower()) != -1):
            return str("E_BANK" + RegBank[2:6].upper())

    print "Unkown bank " + str(bank)
    exit(1)


def Miu_Gen_MiuIncHeader(TargetPath):
    global Miu_TableAlign_Size
    global Miu_TableOffset_Address

    OutputBuf = []
    Miu_Write_Header(OutputBuf)
    OutputBuf.append("#ifndef _MIU_INC_H_\n")
    OutputBuf.append("#define _MIU_INC_H_\n")
    OutputBuf.append("\n")
    OutputBuf.append("#include \"mstar_addr.h\"\n")
    OutputBuf.append("#if !defined(CONFIG_MSTAR_HAPS)\n")
    OutputBuf.append("#define MIU_VERSION_SUPPORT\n")
    OutputBuf.append("#endif\n")
    OutputBuf.append("\n")
    OutputBuf.append("typedef unsigned char   u8;\n")
    OutputBuf.append("typedef unsigned int   u16;\n")
    OutputBuf.append("typedef unsigned long  u32;\n")
    OutputBuf.append("\n")
    OutputBuf.append("extern const u32 MiuRegBankMapping[];\n")
    OutputBuf.append("\n")
    OutputBuf.append("#define REG16(reg)        (*(volatile u16*)(MS_BUS_RIU_ADDR + ((reg) << 1)))\n")
    OutputBuf.append("#define REG8(reg)         (*(volatile u8*)(MS_BUS_RIU_ADDR + ((reg) << 1)))\n")
    OutputBuf.append("#define REG8_HI(reg)      (*(volatile u8*)(MS_BUS_RIU_ADDR + ((reg) << 1) + 1))\n")
    OutputBuf.append("\n")

    # Gen register bank macro
    for RegBank in RegBankList:
        OutputBuf.append("#define REG_BANK" + str(RegBank[2:6]).upper() + "           " + RegBank + "00\n")

    OutputBuf.append("\n")

    # Gen enum
    OutputBuf.append("typedef enum {\n")
    for RegBank in RegBankList:
        OutputBuf.append("    E_BANK" + str(RegBank[2:6]).upper() + ",\n")
    OutputBuf.append("} E_MIU_BANK;\n")
    OutputBuf.append("\n")

    OutputBuf.append("typedef struct\n")
    OutputBuf.append("{\n")
    OutputBuf.append("    u16 info;\n")
    OutputBuf.append("    u16 speed;\n")
    OutputBuf.append("    u16 vendor;\n")
    OutputBuf.append("} MiuVersion;\n")
    OutputBuf.append("\n")
    OutputBuf.append("#define MIU_TABLE_IMAGE_ADDRESS     " + str(hex(Miu_TableOffset_Address)) + "\n")
    OutputBuf.append("#define MIU_TABLE_ALIGN_SIZE        " + str(hex(Miu_TableAlign_Size))+ "\n")
    OutputBuf.append("#define MIU_TABLE_SIG_SIZE          0x100\n")
    OutputBuf.append("\n")
    OutputBuf.append("#endif")

    OpenFileName = TargetPath + "miu_inc.h"
    OutputBuf = "".join(OutputBuf)
    OutputFileHandler = open(OpenFileName, "w")
    OutputFileHandler.write(OutputBuf)
    OutputFileHandler.close()

    print "Output Miu include header: " + OpenFileName

def Miu_Gen_MiuCode(TargetPath, SrcList):
    global Miu_TableOffset_Address

    OutputBuf = []
    Miu_Write_Header(OutputBuf)
    OutputBuf.append("#include <stdlib.h>\n")
    OutputBuf.append("#include \"drv_miu_init.h\"\n")
    OutputBuf.append("\n")
    OutputBuf.append("extern u8 Miu_Get_Bonding(void);\n")
    OutputBuf.append("#if defined(CONFIG_ENABLE_MIU_SCRIPT_RELOAD)\n")
    OutputBuf.append("extern u32 _ld_miu_reload_start;\n")
    OutputBuf.append("#endif\n")
    OutputBuf.append("\n")

    # Gen register mapping array
    OutputBuf.append("const u32 MiuRegBankMapping[] =\n")
    OutputBuf.append("{\n")
    for RegBank in RegBankList:
        OutputBuf.append("    REG_BANK" + str(RegBank[2:6]).upper() + ",\n")
    OutputBuf.append("};\n")
    OutputBuf.append("\n")

    # Gen check dram support function
    OutputBuf.append("#if !defined(CONFIG_MSTAR_HAPS)\n")
    OutputBuf.append("void Miu_Check_DramSupport(void)\n")
    OutputBuf.append("{\n")
    OutputBuf.append("#if !defined(CONFIG_EXT_MIU_SUPPORT)\n")
    OutputBuf.append("    u8 bonding = Miu_Get_Bonding();\n")
    OutputBuf.append("#else\n")
    OutputBuf.append("    u16 bonding = Miu_Get_Bonding();\n")
    OutputBuf.append("    bonding = Miu_Check_ExtGpio(bonding);\n")
    OutputBuf.append("#endif\n")
    OutputBuf.append("\n")
    OutputBuf.append("    switch(bonding)\n")
    OutputBuf.append("    {\n")
    for index in range(1, len(SrcList) + 1):
        if (index == 1):
            OutputBuf.append("        case MIU0_1ST_BONDING:\n")
        elif (index == 2):
            OutputBuf.append("        case MIU0_2ND_BONDING:\n")
        elif (index == 3):
            OutputBuf.append("        case MIU0_3RD_BONDING:\n")
        else:
            OutputBuf.append("        case MIU0_" +str(index) + "TH_BONDING:\n")
    OutputBuf.append("            break;\n")
    OutputBuf.append("        default:\n")
    OutputBuf.append("            puts(\"Dram not support\\r\\n\");\n")
    OutputBuf.append("            while(1);\n")
    OutputBuf.append("    }\n")
    OutputBuf.append("\n")
    OutputBuf.append("    return;\n")
    OutputBuf.append("}\n")
    OutputBuf.append("\n")

    # Gen table index function
    OutputBuf.append("u8 Miu_Get_Table_Index(void)\n")
    OutputBuf.append("{\n")
    OutputBuf.append("    u8 index = 0;\n")
    OutputBuf.append("#if !defined(CONFIG_EXT_MIU_SUPPORT)\n")
    OutputBuf.append("    u8 bonding = Miu_Get_Bonding();\n")
    OutputBuf.append("#else\n")
    OutputBuf.append("    u16 bonding = Miu_Get_Bonding();\n")
    OutputBuf.append("    bonding = Miu_Check_ExtGpio(bonding);\n")
    OutputBuf.append("#endif\n")
    OutputBuf.append("\n")
    OutputBuf.append("    switch(bonding)\n")
    OutputBuf.append("    {\n")
    for index in range(1, len(SrcList) + 1):
        if (index == 1):
            OutputBuf.append("        case MIU0_1ST_BONDING:\n")
        elif (index == 2):
            OutputBuf.append("        case MIU0_2ND_BONDING:\n")
        elif (index == 3):
            OutputBuf.append("        case MIU0_3RD_BONDING:\n")
        else:
            OutputBuf.append("        case MIU0_" +str(index) + "TH_BONDING:\n")
        OutputBuf.append("            index = " + str(index - 1) + ";\n")
        OutputBuf.append("            break;\n")
    OutputBuf.append("    }\n")
    OutputBuf.append("\n")
    OutputBuf.append("    return index;\n")
    OutputBuf.append("}\n")
    OutputBuf.append("#endif\n")
    OutputBuf.append("\n")

    # Gen load table function
    OutputBuf.append("void Miu_Load_Script(u32 str)\n")
    OutputBuf.append("{\n")
    OutputBuf.append("#if defined(MIU_VERSION_SUPPORT)\n")
    OutputBuf.append("#if !defined(CONFIG_MIU0_DRAM_NONE)\n")
    OutputBuf.append("    MiuVersion Miu0Ver;\n")
    OutputBuf.append("#endif\n")
    OutputBuf.append("#if !defined(CONFIG_MIU1_DRAM_NONE)\n")
    OutputBuf.append("    MiuVersion Miu1Ver;\n")
    OutputBuf.append("#endif\n")
    OutputBuf.append("#endif\n")
    OutputBuf.append("\n")
    OutputBuf.append("#if defined(CONFIG_MSTAR_HAPS)\n")
    OutputBuf.append("    MDrv_WriteRegTbl32_C(HAPS, str, NULL);\n")
    OutputBuf.append("#else\n")
    OutputBuf.append("    u8 MiuIndex = Miu_Get_Table_Index();\n")
    OutputBuf.append("#if defined(CONFIG_ENABLE_MIU_SCRIPT_RELOAD)\n")
    OutputBuf.append("    u32 MiuTableAddr = 0;\n")
    OutputBuf.append("#endif\n")
    OutputBuf.append("\n")
    OutputBuf.append("    switch(MiuIndex)\n")
    OutputBuf.append("    {\n")
    for index in range(1, len(SrcList) + 1):
        OutputBuf.append("        case " + str(index - 1) + ":\n")
        if (index == 1):
            IndexStr = str(index) + "ST"
        elif (index == 2):
            IndexStr = str(index) + "ND"
        elif (index == 3):
            IndexStr = str(index) + "RD"
        else:
            IndexStr = str(index) + "TH"
        OutputBuf.append("#if !defined(CONFIG_ENABLE_MIU_SCRIPT_RELOAD)\n")
        OutputBuf.append("            MDrv_WriteRegTbl32_C(MIU0_" + IndexStr + "_TABLE, str, MIU0_" + IndexStr + "_TABLE_EXT);\n")
        OutputBuf.append("#endif\n")
        OutputBuf.append("            if (!str)\n")
        OutputBuf.append("                puts(\"" + IndexStr + "\\r\\n\");\n")
        OutputBuf.append("#if defined(MIU_VERSION_SUPPORT)\n")
        OutputBuf.append("#if !defined(CONFIG_MIU0_DRAM_NONE)\n")
        OutputBuf.append("            Miu0Ver.info = MIU0_" + IndexStr + "_INFO;\n")
        OutputBuf.append("            Miu0Ver.speed = MIU0_" + IndexStr + "_SPEED;\n")
        OutputBuf.append("            Miu0Ver.vendor = MIU0_" + IndexStr + "_VENDOR;\n")
        OutputBuf.append("#endif\n")
        OutputBuf.append("#if !defined(CONFIG_MIU1_DRAM_NONE)\n")
        OutputBuf.append("            Miu1Ver.info = MIU1_" + IndexStr + "_INFO;\n")
        OutputBuf.append("            Miu1Ver.speed = MIU1_" + IndexStr + "_SPEED;\n")
        OutputBuf.append("            Miu1Ver.vendor = MIU1_" + IndexStr + "_VENDOR;\n")
        OutputBuf.append("#endif\n")
        OutputBuf.append("#endif\n")
        OutputBuf.append("            break;\n")
    OutputBuf.append("#if defined(CONFIG_ENABLE_MIU_SCRIPT_RELOAD)\n")
    OutputBuf.append("#if !defined(CONFIG_MSTAR_FAST_STR_BUILD_DC_LOADER)\n")
    OutputBuf.append("        default:\n")
    for index in range(1, len(SrcList) + 1):
        if (index == 1):
            IndexStr = str(index) + "ST"
        elif (index == 2):
            IndexStr = str(index) + "ND"
        elif (index == 3):
            IndexStr = str(index) + "RD"
        else:
            IndexStr = str(index) + "TH"
        OutputBuf.append("            MDrv_WriteRegTbl32_C(MIU0_" + IndexStr + "_TABLE, str, MIU0_" + IndexStr + "_TABLE_EXT);\n")
    OutputBuf.append("#endif\n")
    OutputBuf.append("#endif\n")
    OutputBuf.append("    }\n")
    OutputBuf.append("\n")
    OutputBuf.append("#if defined(CONFIG_ENABLE_MIU_SCRIPT_RELOAD)\n")
    OutputBuf.append("#if !defined(CONFIG_MSTAR_FAST_STR_BUILD_DC_LOADER)\n")
    OutputBuf.append("    MiuTableAddr = MIU_TABLE_IMAGE_ADDRESS + (MIU_TABLE_ALIGN_SIZE * MiuIndex);\n")
    OutputBuf.append("    MiuTableAddr >>= 9;\n")
    OutputBuf.append("\n")
    OutputBuf.append("    eMMC_LoadImages((u32)&_ld_miu_reload_start, MIU_TABLE_ALIGN_SIZE, MiuTableAddr);\n")
    OutputBuf.append("\n")
    OutputBuf.append("#if defined(CONFIG_MSTAR_AUTHEN_ENABLE)\n")
    OutputBuf.append("    MiuTableAddr = (u32)&_ld_miu_reload_start;\n")
    OutputBuf.append("    MiuTableAddr = MiuTableAddr + MIU_TABLE_ALIGN_SIZE  - MIU_TABLE_SIG_SIZE;\n")
    OutputBuf.append("    if (!MDrv_AESDMA_SecureMain_SHA384((u32)&_ld_miu_reload_start, MIU_TABLE_ALIGN_SIZE - MIU_TABLE_SIG_SIZE, MiuTableAddr, 1))\n")
    OutputBuf.append("    {\n")
    OutputBuf.append("        puts(\"AUTH FAIL\\r\\n\");\n")
    OutputBuf.append("        while(1);\n")
    OutputBuf.append("    }\n")
    OutputBuf.append("#endif\n")
    OutputBuf.append("#endif\n")
    OutputBuf.append("\n")
    OutputBuf.append("    MDrv_WriteRegTbl32_C((reg_tbl*)&_ld_miu_reload_start, str, NULL);\n")
    OutputBuf.append("#endif\n")
    OutputBuf.append("\n")
    OutputBuf.append("#endif\n")
    OutputBuf.append("\n")
    OutputBuf.append("#if defined(MIU_VERSION_SUPPORT)\n")
    OutputBuf.append("    if (!str)\n")
    OutputBuf.append("    {\n")
    OutputBuf.append("#if !defined(CONFIG_MIU0_DRAM_NONE)\n")
    OutputBuf.append("        REG16(0x1033a0) = 0xbabe;\n")
    OutputBuf.append("        REG16(0x1033a2) = Miu0Ver.info;\n")
    OutputBuf.append("        REG16(0x1033a4) = Miu0Ver.speed;\n")
    OutputBuf.append("        REG16(0x1033a6) = Miu0Ver.vendor;\n")
    OutputBuf.append("#endif\n")
    OutputBuf.append("\n")
    OutputBuf.append("#if !defined(CONFIG_MIU1_DRAM_NONE)\n")
    OutputBuf.append("        REG16(0x1033b0) = 0xbabe;\n")
    OutputBuf.append("        REG16(0x1033b2) = Miu1Ver.info;\n")
    OutputBuf.append("        REG16(0x1033b4) = Miu1Ver.speed;\n")
    OutputBuf.append("        REG16(0x1033b6) = Miu1Ver.vendor;\n")
    OutputBuf.append("#endif\n")
    OutputBuf.append("    }\n")
    OutputBuf.append("#endif\n")
    OutputBuf.append("}\n")
    OutputBuf.append("\n")

    # Gen get size function
    OutputBuf.append("unsigned long long Miu_Get_Max_Size(void)\n")
    OutputBuf.append("{\n")
    OutputBuf.append("#if !defined(CONFIG_MSTAR_HAPS)\n")
    OutputBuf.append("    u8 MiuIndex = Miu_Get_Table_Index();\n")
    OutputBuf.append("#endif\n")
    OutputBuf.append("    unsigned long long Miu_Size = 0x80000000;\n")
    OutputBuf.append("\n")
    OutputBuf.append("#if !defined(CONFIG_MSTAR_HAPS)\n")
    OutputBuf.append("    switch(MiuIndex)\n")
    OutputBuf.append("    {\n")
    for index in range(1, len(SrcList) + 1):
        OutputBuf.append("        case " + str(index - 1) + ":\n")
        if (index == 1):
            IndexStr = str(index) + "ST"
        elif (index == 2):
            IndexStr = str(index) + "ND"
        elif (index == 3):
            IndexStr = str(index) + "RD"
        else:
            IndexStr = str(index) + "TH"
        OutputBuf.append("            Miu_Size = MIU_" + IndexStr + "_SIZE;\n")
        OutputBuf.append("            break;\n")
    OutputBuf.append("    }\n")
    OutputBuf.append("#endif\n")
    OutputBuf.append("\n")
    OutputBuf.append("    return Miu_Size;\n")
    OutputBuf.append("}\n")

    OpenFileName = TargetPath + "../bootrom_miu_common.c"
    OutputBuf = "".join(OutputBuf)
    OutputFileHandler = open(OpenFileName, "w")
    OutputFileHandler.write(OutputBuf)
    OutputFileHandler.close()

    print "Output Miu Common code: " + OpenFileName

def Miu_Gen_CommonCode(TargetPath, dram_src_list):
    Miu_Gen_MiuIncHeader(TargetPath)
    Miu_Gen_MiuCode(TargetPath, dram_src_list)

def Miu_Gen_Model_MappingTable(SrcPath, dram_src_list):
    OpenFileName = SrcPath + "/miu_model_mapping.txt"
    if (not os.path.isfile(OpenFileName)):
        print OpenFileName + " not exist"
        return

    OutputBuf = []
    Miu_Write_Header(OutputBuf)
    OutputBuf.append("#define MIU_END         0xFFFF\n")
    OutputBuf.append("\n")

    MiuMappingTable = []

    with open(OpenFileName) as InputFileHandler:
        for InputLineData in InputFileHandler:
            if (InputLineData.startswith("//") != True):
                #print InputLineData
                MiuMappingTable.append(InputLineData)
    InputFileHandler.close();

    OutputBuf.append("typedef struct {\n")
    OutputBuf.append("    unsigned int bonding;\n")
    OutputBuf.append("    unsigned char model_id;\n")
    OutputBuf.append("} ChipModel;\n")
    OutputBuf.append("\n")

    OutputBuf.append("const ChipModel ModelTable[] =\n")
    OutputBuf.append("{\n");

    for MiuMapping in MiuMappingTable:
        Model = MiuMapping.split(",")
        SrcNumStr = Model[0].strip()
        OutputBuf.append("#if (MIU_MAX_SUPPORT_NUM >= " + Model[0].strip() + ")\n")
        if (int(SrcNumStr) > 3):
            SrcNumStr = SrcNumStr + "TH"
        elif (int(SrcNumStr) == 3):
            SrcNumStr = SrcNumStr + "RD"
        elif (int(SrcNumStr) == 2):
            SrcNumStr = SrcNumStr + "ND"
        else:
            SrcNumStr = SrcNumStr + "ST"
        OutputBuf.append("    {MIU0_" + SrcNumStr + "_BONDING, " + Model[1].strip() + "},\n")
        OutputBuf.append("#endif\n");

    OutputBuf.append("    {MIU_END, 0xFF}\n");
    OutputBuf.append("};\n");

    OpenFileName = SrcPath + "/../../miu_model_mapping.h"
    OutputBuf = "".join(OutputBuf)
    OutputFileHandler = open(OpenFileName, "w")
    OutputFileHandler.write(OutputBuf)
    OutputFileHandler.close()

    print "Output Miu model mapping table: " + OpenFileName

def Miu_Get_SourceNumber_From_File(FilePath):
    InputFile = open(FilePath, 'r')

    SrcNum = -1

    for line in InputFile.readlines():
        match_src_num = src_num.search(line)
        if(match_src_num):
            SrcNum = int(match_src_num.group(1))


    InputFile.close()
    return SrcNum

def Miu_Gen_Ld(TargetPath, SrcList, ChipName):

    OutputBuf = []
    SrcInfoList = Miu_SrcList_Sorting(SrcList);

    OutputBuf.append("        _ld_miu_table_addr = ABSOLUTE(.);\n")
    for MiuSrcInfo in SrcInfoList:
        OutputBuf.append("        *bootrom_miu_" + ChipName + ".o       (.rodata." + Miu_Info_Get_Board(MiuSrcInfo) + ")\n")
        OutputBuf.append("        . = ALIGN(" + str(hex(Miu_TableAlign_Size)) + ");\n")

    OpenFileName = TargetPath + "sboot_miu.ld.S"
    OutputBuf = "".join(OutputBuf)
    OutputFileHandler = open(OpenFileName, "w")
    OutputFileHandler.write(OutputBuf)
    OutputFileHandler.close()

    print "Output Miu linker script: " + OpenFileName

def Miu_Add_DiffInfo_to_File(FilePath, diff_info_list, BaseNum, DestNum):
    DestFile = open(FilePath, 'r')

    SrcDiff_Keyword = "// src diff"
    dataOutput = ""
    MiuStr = ""

    for line in DestFile.readlines():
        MiuStr = line
        match_src_num = src_num.search(line)
        for diff_info in diff_info_list:
            diff_type = diff_info.split(":")[0]
            diff_str = diff_info.split(":")[1]
            replace_str = diff_str

            if (diff_str.find(SrcDiff_Keyword) != -1):
                replace_str = diff_str
            elif (diff_str.startswith("//") != -1):
                index = diff_str.find("//")
                replace_str = replace_str[0:index] + SrcDiff_Keyword + " " + replace_str[index:len(replace_str)]
            else:
                replace_str = diff_str + SrcDiff_Keyword

            MiuStr = MiuStr.replace(diff_str, replace_str)

        dataOutput += MiuStr
        if (match_src_num):
            MiuStr = MiuStr.replace("Number", "extend")
            MiuStr = MiuStr.replace(str(DestNum), str(BaseNum))
            dataOutput += MiuStr

    DestFile.close()

    OutputFileHandler = open("Output.txt", "w")
    OutputFileHandler.write(dataOutput)
    OutputFileHandler.close()

def Miu_Autogen_diff(BaseFilePath, DestFilePath):
    print "BaseFile : " + BaseFilePath
    print "DestFile : " + DestFilePath
    BaseFile = open(BaseFilePath, 'r')
    DestFile = open(DestFilePath, 'r')

    diff = difflib.ndiff(BaseFile.readlines(), DestFile.readlines())

    diff_info_list = []
    PrevLine = ""

    # Check diff type
    for line in diff:
        diff_info = ""
        if (PrevLine.startswith("+ ") == True):
            if (line.startswith("? ") == True):
                if (PrevLine[2:len(PrevLine)].startswith("//") == False):
                    diff_info = "diff:" + PrevLine[2:len(PrevLine)]
                else:
                    diff_info = "remove:" + PrevLine[2:len(PrevLine)]
            else:
                diff_info = "add:" + PrevLine[2:len(PrevLine)]
        else:
            PrevLine = line
            continue

        if (len(diff_info) > 0):
            if (diff_info.find("wriu") != -1):
                diff_info_list.append(diff_info.replace("\r\n", ""))

        PrevLine = line

    BaseFile.close()
    DestFile.close()

    for info in diff_info_list:
        print info

    BaseNum = Miu_Get_SourceNumber_From_File(BaseFilePath)
    DestNum = Miu_Get_SourceNumber_From_File(DestFilePath)
    Miu_Add_DiffInfo_to_File(DestFilePath, diff_info_list, BaseNum, DestNum)

def Miu_Autogen_Check_Feature(argv):
    cmd = argv[1]
    if (cmd == "diff"):
        print "#################################################"
        print "Feature: Diff"
        print "#################################################"
        Miu_Autogen_diff(argv[2], argv[3])
        exit(0)
    else:
        # Gen Miu_table (default)
        Miu_Gen_Table(argv)


def Miu_Gen_Table(argv):
    global AutoGen_Arch

    file_name = 0
    table_name = ""

    CHIPNAME = argv[2]
    PATH = argv[1]
    #Miu_Script_Path = ""
    now_dir = os.path.dirname(__file__)
    now_dir = os.path.join(now_dir, "../")
    target_dir = os.path.join(now_dir, argv[1])
    if (len(argv) < 4):
        target_dir = os.path.join(target_dir, Miu_Script_Folder_By_Board_Name(""))
    else:
        target_dir = os.path.join(target_dir, Miu_Script_Folder_By_Board_Name(argv[3]))
    if (not os.path.isdir(target_dir)):
        print target_dir + " not exist"
        exit (1)

    src_target_dir = join(target_dir, "../../../")
    inc_target_dir = join(target_dir, "../../")

    string=""
    start_parsing = 0

    dram_src_list = [];

    if (AutoGen_Arch == 0):
        FILENAME = "MIU_" + str(CHIPNAME) + ".h"
        TABLEFILENAME = FILENAME
        string += "#ifndef _MIU_" + str(CHIPNAME).upper() + "_H_\n"
        string += "#define _MIU_" + str(CHIPNAME).upper() + "_H_\n"
    elif (AutoGen_Arch == 1):
        FILENAME = "MIU_" + str(CHIPNAME) + ".h"
        TABLEFILENAME = "../bootrom_miu_" + str(CHIPNAME) + ".c"
        string += "#if defined(CONFIG_ENABLE_MIU_SCRIPT_RELOAD)\n"
        string += "#include \"drvRIU_c.h\"\n"
        string += "#include \"miu_inc.h\"\n"
    else:
        print "Unknow autogen architecture"
        exit(1)

    for f in os.listdir(target_dir):
        with open(os.path.join(target_dir, f), 'r') as file:
            #line = file.readline()
            line_cnt = 0
            src_info = ""
            miu_ext_table = 0
            while 1:
                line = file.readline()
                if not line:
                    start_parsing = 0
                    table_name = ""
                    break

                # Remove UTF-8 BOM
                if line_cnt == 0:
                    line = line.replace('\xef\xbb\xbf', '')

                #print line
                match_wriu = wriu.search(line)
                match_wriu_dc = wriu_dc.search(line)
                match_wriu_diff = wriu_diff.search(line)
                match_start_table = table_start.search(line)
                match_end_table = table_end.search(line)
                match_anno = annotation.search(line)
                #match_filename = filename.search(line)
                match_delay = delay.search(line)
                match_board = board_id.search(line)
                match_bonding = bonding.search(line)
                match_src_num = src_num.search(line)
                match_src_ext = src_ext.search(line)
                match_miu0_type = miu0_type.search(line)
                match_miu0_MB = miu0_MB.search(line)
                match_miu0_vendor = miu0_vendor.search(line)
                match_miu1_type = miu1_type.search(line)
                match_miu1_MB = miu1_MB.search(line)
                match_miu1_vendor = miu1_vendor.search(line)
                empty_line  = empty.search(line)
                #if(match_filename):
                #    file_name = match_filename.group(1)

                if(match_board):
                    print "match_board"
                    table_name = match_board.group(1)
                    print table_name
                    src_info = table_name

                if(match_bonding):
                    print "match_bonding"
                    src_info = src_info + ",bonding=" + match_bonding.group(1)

                if(match_src_num):
                    print "match_src_num"
                    src_info = src_info + ",src_num=" + match_src_num.group(1)

                if(match_src_ext):
                    print "match_src_ext"
                    src_info = src_info + ",src_ext=" + match_src_ext.group(1)
                    miu_ext_table = 1

                if(match_miu0_type):
                    print "match_miu0_type"
                    src_info = src_info + ",type0=" + match_miu0_type.group(1)

                if(match_miu0_MB):
                    print "match_miu0_MB"
                    src_info = src_info + ",size0=" + match_miu0_MB.group(1)

                if(match_miu0_vendor):
                    print "match_miu0_vendor"
                    src_info = src_info + ",vendor0=" + match_miu0_vendor.group(1)

                if(match_miu1_type):
                    print "match_miu1_type"
                    src_info = src_info + ",type1=" + match_miu1_type.group(1)

                if(match_miu1_MB):
                    print "match_miu1_MB"
                    src_info = src_info + ",size1=" + match_miu1_MB.group(1)

                if(match_miu1_vendor):
                    print "match_miu1_vendor"
                    src_info = src_info + ",vendor1=" + match_miu1_vendor.group(1)

                if(match_start_table):
                    dram_src_list.append(src_info)
                    print "src_info: " + src_info
                    print "match_start_table"
                    if(table_name != ""):
                        start_parsing = 1
                        #table_name = match_start_table.group(1)
                        string+="const reg_tbl " + table_name + "[] = \r\n{\r\n"
                        continue
                    else:
                        print "ERROR!!!, no \"Board ID\" in file " + f
                        exit(1);

                if(match_end_table):
                    print "match_end_table"
                    start_parsing = 0
                    string+="\t{" + CMD_END + ", 0x0, 0x0, 0x0},\r\n};"
                    continue

                if(start_parsing == 1):
                    if (miu_ext_table) and (AutoGen_Arch == 0):
                        if (match_wriu_diff):
                            #print "Find diff"
                            #print "======================================="
                            #print match_wriu_diff.group(1)
                            #print match_wriu_diff.group(2)
                            #print "======================================="
                            if (Miu_Check_DqsReg(match_wriu.group(1))):
                                string+="\t{" + CMD_WREG + ", " + CMD_AC + ", " + REG_TYPE_DQS + ", " + Miu_RegToEnum(match_wriu_diff.group(1)) + ", 0x" + match_wriu_diff.group(1)[4:6] + ", " + "0x" + match_wriu_diff.group(2)+"},\r\n"
                            else:
                                string+="\t{" + CMD_WREG + ", " + CMD_AC + ", " + REG_TYPE_NORMAL + ", " + Miu_RegToEnum(match_wriu_diff.group(1)) + ", 0x" + match_wriu_diff.group(1)[4:6] + ", " + "0x" + match_wriu_diff.group(2)+"},\r\n"
                        elif (match_wriu_dc) or (match_wriu) or (match_delay) or (match_anno) or (empty_line):
                            continue
                        else:
                            print line
                            print "Parse MIU script ERROR!!!"
                            print os.path.join(target_dir, f)
                            exit(1);
                    else:
                        if(match_wriu_dc):
                            string+="\t{" + CMD_WREG + ", " + CMD_AC + ", " + REG_TYPE_NORMAL + ", " + Miu_RegToEnum(match_wriu_dc.group(1)) + ", 0x" + match_wriu_dc.group(1)[4:6] + ", " + "0x" + match_wriu_dc.group(2)+"},\r\n" \
                                    "\t{" + CMD_WREG + ", " + CMD_DC + ", " + REG_TYPE_NORMAL + ", " + Miu_RegToEnum(match_wriu_dc.group(1)) + ", 0x" + match_wriu_dc.group(3)[4:6] + ", " + "0x" + match_wriu_dc.group(4)+"},\r\n"

                        elif(match_wriu):
                            #print "match_wriu"
                            #print (match_wriu.group(1))
                            #print (match_wriu.group(2))
                            if (Miu_Check_DqsReg(match_wriu.group(1))):
                                string+="\t{" + CMD_WREG + ", " + CMD_AC + ", " + REG_TYPE_DQS + ", " + Miu_RegToEnum(match_wriu.group(1)) + ", 0x" + match_wriu.group(1)[4:6] + ", " + "0x" + match_wriu.group(2)+"},\r\n"
                            else:
                                string+="\t{" + CMD_WREG + ", " + CMD_AC + ", " + REG_TYPE_NORMAL + ", " + Miu_RegToEnum(match_wriu.group(1)) + ", 0x" + match_wriu.group(1)[4:6] + ", " + "0x" + match_wriu.group(2)+"},\r\n"

                        elif(match_delay):
                            delay_with_anno = re.compile(r'^ *(?i)wait *(\d*) *\/\/ *wait *(\d*)');
                            match_delay_with_anno = delay_with_anno.search(line);
                            if(match_delay_with_anno):
                                DelayTime = int(match_delay_with_anno.group(2))
                            else:
                                DelayTime = int(match_delay.group(1)) * 1000
                            string+="\t{"+ CMD_DELAY + ", " + CMD_AC + ", " + REG_TYPE_NORMAL + ", {.delay={" + str(hex(DelayTime)) + "}}},\r\n"

                        elif(match_anno):
                            string+=line

                        elif(empty_line):
                            string+=line

                        else:
                            print line
                            print "Parse MIU script ERROR!!!"
                            print os.path.join(target_dir, f)
                            exit(1);

                line_cnt+=1
                #string+= "line " + str(line_cnt) +"-------------------------------------------------------\r\n"
                #line = next(file, None)
            string+="\r\n"

    string+="#endif\n"
    string+="\r\n"
    print "table      : "
    print string
    print "table name : "
    print table_name
    print "file name  : "
    print file_name
    print "script     : "
    print f
    file.close()
    #if(file_name == 0):
    #    print "ERROR!!! no \"Board ID\""
    #    exit(1)
    #else:
    file_name = join(join(target_dir, "../../"),TABLEFILENAME)
    print file_name
    with open(file_name, 'w') as file_out:
        file_out.write(string)
        file_out.close()

    if (AutoGen_Arch == 1):
        string = "#ifndef _MIU_" + str(CHIPNAME).upper() + "_H_\n"
        string += "#define _MIU_" + str(CHIPNAME).upper() + "_H_\n"
        string+="\r\n"
        for MiuSrcInfo in dram_src_list:
            string += "extern const reg_tbl " + Miu_Info_Get_Board(MiuSrcInfo) + "[];\n";
        string+="#endif\n"
        string+="\r\n"
        file_name = join(join(inc_target_dir),FILENAME)
        print file_name
        with open(file_name, 'w') as file_out:
            file_out.write(string)
            file_out.close()
        Miu_Gen_Ld(join(src_target_dir), dram_src_list, CHIPNAME)

    # Gen Miu source list header
    Miu_AutoGen_SrcHeader(join(inc_target_dir), dram_src_list, CHIPNAME)

    # Gen boot header
    Miu_AutoGen_bootHeader(join(inc_target_dir))

    # Gen Miu version
    Miu_AutoGen_MiuVersion(join(target_dir))

    # Gen Addr header
    Miu_AutoGen_AddrHeader(join(inc_target_dir))

    # Gen Miu Common code
    Miu_Gen_CommonCode(join(inc_target_dir), dram_src_list)

    # Gen Miu model mapping table
    Miu_Gen_Model_MappingTable(join(target_dir), dram_src_list)

def Miu_Autogen_Check_Env():
    global AutoGen_Arch
    global Miu_TableOffset_Address

    try:
        if (os.environ['CONFIG_ENABLE_MIU_SCRIPT_RELOAD'] == "y"):
            AutoGen_Arch = 1
            print os.environ['CONFIG_ENABLE_MIU_SCRIPT_RELOAD']
    except KeyError:
        print "Not found env CONFIG_ENABLE_MIU_SCRIPT_RELOAD, Use default settings (AutoGen_Arch = " + str(AutoGen_Arch) + ")"

    try:
        if (len(os.environ['CONFIG_BOOT_HASH1_MIU_IMAGE_ADDRESS']) != 0):
            Miu_TableOffset_Address = os.environ['CONFIG_BOOT_HASH1_MIU_IMAGE_ADDRESS']
            Miu_TableOffset_Address = int(Miu_TableOffset_Address, 16)
            print str(hex(Miu_TableOffset_Address))
    except KeyError:
        print "Not found env CONFIG_BOOT_HASH1_MIU_IMAGE_ADDRESS, Use default settings (CONFIG_BOOT_HASH1_MIU_IMAGE_ADDRESS = " + str(hex(Miu_TableOffset_Address)) + ")"


################################################################################################
# argv[1]: Script path
# argv[2]: Chip name
# argv[3]: Board name
################################################################################################

def main(argv):
    Miu_Autogen_Check_Env();

    Miu_Autogen_Check_Feature(argv)

    exit(0)

if __name__ == "__main__":
    main(sys.argv)

