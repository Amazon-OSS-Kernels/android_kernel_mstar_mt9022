# SPDX-License-Identifier: (GPL-2.0-only OR BSD-3-Clause) */
#
# Copyright (c) 2020 MediaTek Inc.
#
import sys
import re
import datetime
import os

###############################################################################################
# Variable
###############################################################################################
OutputFileName = "bootrom_clock.S"
OutputFileFunctionName = "BootRom_InitClock"

OutputBuf = []

tmpRegBank = "0x000000"

FindSpiFlashClock = False
ScriptIgnoreCount = 0

SpiFlashBuf = []

IpConfigList = [["spi", "#if !defined(CONFIG_MSTAR_ROM_BOOT_WITH_NAND_FLASH) && \\\n    !defined(CONFIG_MSTAR_ROM_BOOT_WITH_EMMC_FLASH)\n"]]
PreKeyWordIndex = -1

HasGpuClock = None

SupportHapsClock = True

KeyWordFuncNum = 0

###############################################################################################
# Function
###############################################################################################
def CheckRegBank(register):
    global tmpRegBank
    # Fix warning format ex: 0x001033 => 0x1033
    if len(register) > 8 :
        register = "0x" + register[len(register) - 6: len(register)]
    bank = register[0:6] + "00"
    bank = bank.lower();
    if (tmpRegBank != bank) :
        tmpRegBank = bank
        OutputBuf.append("    ldr         r1, =(MS_BUS_RIU_ADDR + (" + bank + " << 1))\n")
    return register

def CheckKeyWordIndex(IpName):
    index = 0
    for KeyWord in IpConfigList:
        if (IpName.lower() == KeyWord[0].lower()):
            return index
        index = index + 1
    return -1

def ResetRegBank():
    global tmpRegBank
    tmpRegBank = "0x000000"

def WriteStartHeader():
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
    OutputBuf.append("#ifndef _BOOT_INC_\n")
    OutputBuf.append("#include \"boot.inc\"\n")
    OutputBuf.append("#endif\n")
    OutputBuf.append("\n")

def WriteHapsClock():
    OutputBuf.append("#if defined(CONFIG_MSTAR_HAPS)\n")
    OutputBuf.append("    ldr         r1, =(MS_BUS_RIU_ADDR + (0x101d00 << 1))\n")
    OutputBuf.append("    ldr         r0, =0x01\n")
    OutputBuf.append("    strb        r0, [r1, #(0xf8 << 1)]                  //Set CPU clock MUX to ARMPLL clk\n")
    OutputBuf.append("    ldr         r1, =(MS_BUS_RIU_ADDR + (0x101800 << 1))\n")
    OutputBuf.append("    ldr         r0, =0x80\n")
    OutputBuf.append("    strb        r0, [r1, #(0x82 << 1)]\n")
    OutputBuf.append("    ldr         r0, =0x01\n")
    OutputBuf.append("    strb        r0, [r1, #(0x84 << 1)]\n")
    OutputBuf.append("    ldr         r1, =(MS_BUS_RIU_ADDR + (0x101d00 << 1))\n")
    OutputBuf.append("    ldr         r0, =0x03\n")
    OutputBuf.append("    strb        r0, [r1, #(0x02 << 1)]\n")
    OutputBuf.append("#else\n")

def WriteFunctionStart(name):
    OutputBuf.append("    .text\n")
    OutputBuf.append("    .global     " + name + "\n")
    OutputBuf.append("\n")
    OutputBuf.append(name + ":\n")
    OutputBuf.append("\n")
    OutputBuf.append("    push        {lr}\n")
    OutputBuf.append("\n")
    if (SupportHapsClock == True):
        WriteHapsClock()

def WriteFunctionEnd(name):
    if (SupportHapsClock == True):
        OutputBuf.append("#endif\n")
        OutputBuf.append("\n")
    OutputBuf.append("    pop         {lr}\n")
    OutputBuf.append("    bx          lr\n");
    OutputBuf.append("\n")

def WriteGPUClock():
    OutputBuf.append("\n")
    OutputBuf.append("#if defined(CONFIG_MSTAR_GPU_MANUAL)\n")
    OutputBuf.append("    bl          BootRom_SetGPUClock\n")
    OutputBuf.append("#endif\n")
    OutputBuf.append("\n")

def WriteGPUClockFunction():
    OutputBuf.append("#if defined(CONFIG_MSTAR_GPU_MANUAL)\n")
    OutputBuf.append("@//-------------------------------------------------------------------------------------------------\n")
    OutputBuf.append("@// BootRom_SetGPUClock\n")
    OutputBuf.append("@// @param\n")
    OutputBuf.append("@// @return None\n")
    OutputBuf.append("@// @note\n")
    OutputBuf.append("@//-------------------------------------------------------------------------------------------------\n")
    OutputBuf.append("BootRom_SetGPUClock:\n")
    OutputBuf.append("    @//Set GPU Clock\n")
    OutputBuf.append("    ldr         r1, =(MS_BUS_RIU_ADDR + (0x110800 << 1))\n")
    OutputBuf.append("    ldr         r0, =CONFIG_GPU_CLOCK\n")
    OutputBuf.append("    ldr         r0, [r1, #(0x8c << 1)]\n")
    OutputBuf.append("    ldr         r0, [r1, #(0xd2 << 1)]\n")
    OutputBuf.append("    orr         r0, r0, #0x01\n")
    OutputBuf.append("    str         r0, [r1, #(0xd2 << 1)]\n")
    OutputBuf.append("\n")
    OutputBuf.append("    bx          lr\n")
    OutputBuf.append("#endif\n")

def WriteSpiFlashClock():
    OutputBuf.append("\n")
    OutputBuf.append("#if !defined(CONFIG_MSTAR_TITANIA_BD_FPGA) && \\\n")
    OutputBuf.append("    !defined(CONFIG_BOOTING_FROM_EXT_SPI_WITH_PM51) && \\\n")
    OutputBuf.append("    !defined(CONFIG_MSTAR_ROM_BOOT_WITH_NAND_FLASH) && \\\n")
    OutputBuf.append("    !defined(CONFIG_MSTAR_ROM_BOOT_WITH_EMMC_FLASH)\n")
    OutputBuf.append("    bl          BootRom_InitSpiFlashClock\n")
    OutputBuf.append("#endif\n")

def WriteDelay(ms):
    OutputBuf.append("    // wait " + str(ms) + "ms\n")
    OutputBuf.append("    DELAYUS     " + str(int(ms) * 1000) + "\n")

def WriteWord(RegAddr, val):
    RegAddr = CheckRegBank(str(RegAddr))
    reg = str(RegAddr)[6:8]
    OutputBuf.append("    ldr         r0, =" + str(val).lower() + "\n")
    if (int(RegAddr, 0) % 2) == 0:
        OutputBuf.append("    str         r0, [r1, #(0x" + reg.lower() + " << 1)]\n\n")
    else:
        OutputBuf.append("    strb        r0, [r1, #((" + str('0x{0:02x}'.format(int(reg, 16) - 1)).lower() + " << 1) + 1)]\n\n")

def WriteByteMask(RegAddr, mask, val):
    RegAddr = CheckRegBank(str(RegAddr))
    reg = str(RegAddr)[6:8]
    if (int(RegAddr, 0) % 2) == 0:
        OutputBuf.append("    ldr         r0, [r1, #(0x" + reg.lower() + " << 1)]\n")
        OutputBuf.append("    bic         r0, r0, #" + str(mask).lower() + "\n")
        OutputBuf.append("    ldr         r2, =" + str(val).lower() + "\n")
        OutputBuf.append("    and         r2, r2, #" + str(mask).lower() + "\n")
        OutputBuf.append("    orr         r0, r0, r2\n")
        OutputBuf.append("    str         r0, [r1, #(0x" + reg + " << 1)]\n\n")
    else:
        OutputBuf.append("    ldrb        r0, [r1, #((" + str('0x{0:02x}'.format(int(reg, 16) - 1)).lower() + " << 1) + 1)]\n")
        OutputBuf.append("    bic         r0, r0, #" + str(mask).lower() + "\n")
        OutputBuf.append("    ldr         r2, =" + str(val).lower() + "\n")
        OutputBuf.append("    and         r2, r2, #" + str(mask).lower() + "\n")
        OutputBuf.append("    orr         r0, r0, r2\n")
        OutputBuf.append("    strb        r0, [r1, #((" + str('0x{0:02x}'.format(int(reg, 16) - 1)).lower() + " << 1) + 1)]\n\n")

def WriteByte(RegAddr, val):
    RegAddr = CheckRegBank(str(RegAddr))
    reg = str(RegAddr)[6:8]
    OutputBuf.append("    ldr         r0, =" + str(val).lower() + "\n")
    if (int(RegAddr, 0) % 2) == 0:
        OutputBuf.append("    strb        r0, [r1, #(0x" + reg.lower() + " << 1)]\n\n")
    else:
        OutputBuf.append("    strb        r0, [r1, #((" + str('0x{0:02x}'.format(int(reg, 16) - 1)).lower() + " << 1) + 1)]\n\n")

def WriteRegisterByMode(RegAddr, mask, val, mode):
    if (mode == 1):
        WriteByte(RegAddr, val)
    elif (mode == 2):
        WriteByteMask(RegAddr, mask, val)
    elif (mode == 3):
        WriteWord(RegAddr, val)
    else:
        print "Invalid mode..."
        sys.exit()

def WriteRegister(RegAddr, mask, val, mode, KeyWordStr):
    global KeyWordFuncNum
    global OutputFileFunctionName

    cmd = None
    if KeyWordStr:
        KeyWordStrList = KeyWordStr.split(":")
        cmd = KeyWordStrList[1]

    if cmd:
        if (cmd == "p"):
            CheckRegBank("0x001e")
            OutputBuf.append("    ldrb        r0, [r1, #((0x02 << 1) + 1)]\n")
            OutputBuf.append("    cmp         r0, #" + str('0x{0:02x}'.format(int(KeyWordStrList[2], 16) - 1)) + "\n")
            OutputBuf.append("    bgt         " + OutputFileFunctionName + "_" + str(KeyWordFuncNum + 1) + "\n")
            OutputBuf.append("\n")

            WriteRegisterByMode(RegAddr, mask, KeyWordStrList[3], mode)
            OutputBuf.append("    b           " + OutputFileFunctionName + "_" + str(KeyWordFuncNum + 1) + "_End\n")
            OutputBuf.append("\n")

            OutputBuf.append(OutputFileFunctionName + "_" + str(KeyWordFuncNum + 1) + ":\n")
            ResetRegBank()
            WriteRegisterByMode(RegAddr, mask, val, mode)
            OutputBuf.append(OutputFileFunctionName + "_" + str(KeyWordFuncNum + 1) + "_End:\n")
            OutputBuf.append("\n")

            KeyWordFuncNum = KeyWordFuncNum + 1
        elif (cmd == "i"):
            CheckRegBank("0x001e")
            OutputBuf.append("    ldr         r0, [r1, #((0x02 << 1) + 1)]\n")
            OutputBuf.append("    cmp         r0, #" + str('0x{0:02x}'.format(int(KeyWordStrList[2], 16) - 1)) + "\n")
            OutputBuf.append("    ble         " + OutputFileFunctionName + "_" + str(KeyWordFuncNum + 1) + "_End\n")
            OutputBuf.append("\n")

            WriteRegisterByMode(RegAddr, mask, val, mode)
            OutputBuf.append(OutputFileFunctionName + "_" + str(KeyWordFuncNum + 1) + "_End:\n")
            OutputBuf.append("\n")

            ResetRegBank()
            KeyWordFuncNum = KeyWordFuncNum + 1
    else:
        WriteRegisterByMode(RegAddr, mask, val, mode)

def WriteSpiFlashClockFunction():
    ResetRegBank()
    OutputBuf.append("")
    OutputBuf.append("#if !defined(CONFIG_MSTAR_ROM_BOOT_WITH_NAND_FLASH) && \\\n")
    OutputBuf.append("    !defined(CONFIG_MSTAR_ROM_BOOT_WITH_EMMC_FLASH)\n")
    OutputBuf.append("@//-------------------------------------------------------------------------------------------------\n")
    OutputBuf.append("@// BootRom_InitSpiFlashClock SPI Clock init\n")
    OutputBuf.append("@// @param  None\n")
    OutputBuf.append("@// @return None\n")
    OutputBuf.append("@// @note   do SPI Clock init\n")
    OutputBuf.append("@//-------------------------------------------------------------------------------------------------\n")
    OutputBuf.append("BootRom_InitSpiFlashClock:\n")
    SpiFlashClockEndCount = 0
    for InputLineData in SpiFlashBuf:
        InputDataPattern = re.compile("^\s+|\s* \s*|\s+$|\t")
        InputDataList = InputDataPattern.split(InputLineData)
        if InputDataList[0] == "wait":
            WriteDelay(InputDataList[1])
        elif InputDataList[0] == "wriu":
            if InputDataList[1] == "-w":
                WriteWord(InputDataList[2], InputDataList[3])
            elif InputDataList[1] == "-b":
                WriteByteMask(InputDataList[2], InputDataList[3], InputDataList[4])
            else:
                WriteByte(InputDataList[1], InputDataList[2])
    OutputBuf.append("    bx          lr\n")
    OutputBuf.append("#endif\n")
    OutputBuf.append("\n")

def CheckEmptyItem(InputLineData, IsLastOutput = False):
    LastIndex = len(OutputBuf)
    if (IsLastOutput == False):
        if (OutputBuf[LastIndex - 2].find(str(InputLineData).rstrip()) != -1):
            del OutputBuf[LastIndex - 1]
            del OutputBuf[LastIndex - 2]
            del OutputBuf[LastIndex - 3]
    else:
        if (OutputBuf[LastIndex - 1].find(str(InputLineData).rstrip()) != -1):
            del OutputBuf[LastIndex - 1]
            del OutputBuf[LastIndex - 2]
            del OutputBuf[LastIndex - 3]

def AddKeyWordConfig(KeyWordIndex):
    LastIndex = len(OutputBuf)
    OutputBuf.insert(LastIndex - 2, IpConfigList[KeyWordIndex][1])

def AddKeyWordConfigEnd():
    LastIndex = len(OutputBuf)
    OutputBuf.insert(LastIndex - 2, "#endif\n")

def RegKeywordCheck(InputDataList):

    for InputData in InputDataList:
        if (InputData.find("keyword:") != -1):
            return InputData

    return None

###############################################################################################
# Main
# argv[0] = script path
# argv[1] = 0: w/o GPU clock, 1: w/ GPU clock
###############################################################################################
ScriptFileName = ""
ChipFolderPath = "./"
SupportGpuClock = ""

# check parameters
if len(sys.argv) > 1:
    ChipFolderPath = sys.argv[1]
    for FileName in os.listdir(os.path.join(ChipFolderPath, "include/init_script")):
        if FileName.find("CLK") != -1:
            ScriptFileName = os.path.join(ChipFolderPath, os.path.join("include/init_script", FileName))
            print "ScriptFileName = " + ScriptFileName
            break

if len(sys.argv) >= 3:
    if (sys.argv[2] == "0"):
        SupportGpuClock = "n"
    else:
        SupportGpuClock = "y"

if len(ScriptFileName) == 0:
    ScriptFileName = raw_input("Please enter the script filename: ")
    if ScriptFileName == "":
        print "[ERROR] No Any Files Existed"
        sys.exit()

if len(SupportGpuClock) == 0:
    try:
        HasGpuClock
    except NameError:
        SupportGpuClock = "n"
    else:
        while True:
            SupportGpuClock = raw_input("Is support GPU clock function(Y/N)? ")
            if SupportGpuClock.lower() == "":
                print "[ERROR] No Any Files Existed"
                sys.exit()
            elif SupportGpuClock.lower() == "y" or SupportGpuClock.lower() == "n":
                FineGpuClock = SupportGpuClock.lower()
                break

WriteStartHeader()
WriteFunctionStart(OutputFileFunctionName)

with open(ScriptFileName) as InputFileHandler:
    for InputLineData in InputFileHandler:
        InputDataPattern = re.compile("^\s+|\s* \s*|\s+$|\t")
        InputDataList = InputDataPattern.split(InputLineData)
        if InputDataList[0] == "wait":
            if (ScriptIgnoreCount > 0):
                SpiFlashBuf.append(InputLineData)
                continue
            WriteDelay(InputDataList[1])
        elif InputDataList[0] == "wriu":
            if (ScriptIgnoreCount > 0):
                SpiFlashBuf.append(InputLineData)
                continue
            if InputDataList[1] == "-w":
                RegKeyWordStr = RegKeywordCheck(InputDataList)
                RegAddr = InputDataList[2]
                val = InputDataList[3]
                mask = 0
                mode = 3
            elif InputDataList[1] == "-b":
                RegKeyWordStr = RegKeywordCheck(InputDataList)
                RegAddr = InputDataList[2]
                val = InputDataList[4]
                mask = InputDataList[3]
                mode = 2
            else:
                RegKeyWordStr = RegKeywordCheck(InputDataList)
                RegAddr = InputDataList[1]
                val = InputDataList[2]
                mask = 0
                mode = 1
            WriteRegister(RegAddr, mask, val, mode, RegKeyWordStr)
        elif (InputDataList[0].find("//") != -1) and (InputDataList[0].find("////") == -1) and ((InputDataList[0].find("-----") != -1) or (InputLineData.lower().find("ip:") != -1)):
            if (InputLineData.lower().find("spiflash") != -1):
                LastIndex = len(OutputBuf)
                # remove //--------
                del OutputBuf[LastIndex - 1]
                FindSpiFlashClock = True
                ScriptIgnoreCount = 2
                continue
            elif (ScriptIgnoreCount > 0):
                ScriptIgnoreCount = ScriptIgnoreCount - 1

            if (ScriptIgnoreCount == 0):
                InputLineData = InputLineData.replace("\t", " ")
                OutputBuf.append("    " + str(InputLineData).rstrip() + "\n")
                # Check config list
                if (InputDataList[1].lower() == "ip:"):
                    KeyWordIndex = CheckKeyWordIndex(InputDataList[2].lower())
                    if (PreKeyWordIndex != -1):
                        AddKeyWordConfigEnd()
                        PreKeyWordIndex = -1
                    if (KeyWordIndex != -1):
                        AddKeyWordConfig(KeyWordIndex)
                        PreKeyWordIndex = KeyWordIndex


InputFileHandler.close()

if (PreKeyWordIndex != -1):
    OutputBuf.append("#endif\n")
CheckEmptyItem("//-----", True)
if (FindSpiFlashClock == True):
    WriteSpiFlashClock()
if (SupportGpuClock == "y"):
    WriteGPUClock()
WriteFunctionEnd(OutputFileFunctionName)
if (SupportGpuClock == "y"):
    WriteGPUClockFunction()
if (FindSpiFlashClock == True):
    WriteSpiFlashClockFunction()
OutputBuf.append("    .end")
OutputFileName = os.path.join(ChipFolderPath, OutputFileName)
OutputBuf = "".join(OutputBuf)
OutputFileHandler = open(OutputFileName, "w")
OutputFileHandler.write(OutputBuf)
OutputFileHandler.close()

print('\x1b[1;31m' + "Output file: " + OutputFileName + '\x1b[0m' + "\n")

