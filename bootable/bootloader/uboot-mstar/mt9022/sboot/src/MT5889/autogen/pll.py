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
OutputFileName = "bootrom_pll.S"
OutputFileFunctionName = "BootRom_InitPll"

global OutputBuf
OutputBuf = []

tmpRegBank = "0x000000"

tmpArmPllSetting = []

FindUsbSetting = False
UsbKeyWordList = ["upll", "usb", "utmi"]

FindArmPllSetting = False
ArmPllKeyWordList = ["armpll"]

#HasCpuBL = None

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

def CheckKeyWord(KeyWordList, InputData):
    for KeyWord in KeyWordList:
        if (InputLineData.lower().find(KeyWord.lower()) != -1):
            return True
    return False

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

def WriteFunctionStart(name):
    OutputBuf.append("    .text\n")
    OutputBuf.append("    .global     " + name + "\n")
    OutputBuf.append("\n")
    OutputBuf.append(name + ":\n")
    OutputBuf.append("\n")
    OutputBuf.append("    push        {lr}\n")
    OutputBuf.append("\n")

def WriteFunctionEnd(name):
    OutputBuf.append("    pop         {lr}\n")
    OutputBuf.append("    bx          lr\n");
    OutputBuf.append("\n")
    OutputBuf.append("    .size       " + name + ",.-" + name + "\n")
    OutputBuf.append("\n")
    OutputBuf.append("    .end")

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

def WriteCpuClockSetting(ArmPllSetting, BigLittleStr = None):
    if (len(ArmPllSetting) != 2):
        print("Incorrect ArmPllSetting!")
        sys.exit()
    bank1 = str(ArmPllSetting[0])[0:6]
    bank2 = str(ArmPllSetting[1])[0:6]
    if (bank1 != bank2):
        print("Incorrect ArmPllSetting, register address is not correct")
        sys.exit()

    bank1 = CheckRegBank(bank1)
    RegH = int(str(ArmPllSetting[0])[6:8], 16)
    RegL = int(str(ArmPllSetting[1])[6:8], 16)
    if (RegH < RegL):
        reg = RegH
        RegH = RegL
        RegL = reg

    if (BigLittleStr == None):
        DvfsStr = "CONFIG_DVFS_CPU_CLOCK_INIT"
        CpuStr = "CONFIG_CPU_CLOCK"
    elif (BigLittleStr.lower() == "big"):
        DvfsStr = "CONFIG_DVFS_CPU_CLOCK_INIT_BIG"
        CpuStr = "CONFIG_CPU_CLOCK_BIG"
    else:
        DvfsStr = "CONFIG_DVFS_CPU_CLOCK_INIT_LIT"
        CpuStr = "CONFIG_CPU_CLOCK_LIT"

    OutputBuf.append("\n")
    OutputBuf.append("#ifdef CONFIG_MSTAR_DVFS_ENABLE\n")
    OutputBuf.append("    ldr         r0, =(" + DvfsStr + " & 0xFFFF)\n")
    OutputBuf.append("    str         r0, [r1, #(" + str(hex(RegL)).lower() + " << 1)]\n")
    OutputBuf.append("    ldr         r0, =((" + DvfsStr + " >> 16) & 0xFFFF)\n")
    OutputBuf.append("    str         r0, [r1, #(" + str(hex(RegH)).lower() +" << 1)]\n")
    OutputBuf.append("#else\n")
    OutputBuf.append("    ldr         r0, =(" + CpuStr + " & 0xFFFF)\n")
    OutputBuf.append("    str         r0, [r1, #(" + str(hex(RegL)).lower() + " << 1)]\n")
    OutputBuf.append("    ldr         r0, =((" + CpuStr + " >> 16) & 0xFFFF)\n")
    OutputBuf.append("    str         r0, [r1, #(" + str(hex(RegH)).lower() +" << 1)]\n")
    OutputBuf.append("#endif\n")
    OutputBuf.append("\n")


def WriteArmPll(InputLineData):
    InputDataPattern = re.compile("^\s+|\s* \s*|\s+$|\t")
    InputDataList = InputDataPattern.split(InputLineData)
    if (SupportCpuBL == "n"):
        for data in InputDataList:
            if (InputLineData.lower().find("cpu clock") != -1) or (InputLineData.lower().find("cpuclock") != -1) \
                and (len(tmpArmPllSetting) < 2):
                if (InputDataList[1] == "-w") or (InputDataList[1] == "-b"):
                    RegAddr = InputDataList[2]
                else:
                    RegAddr = InputDataList[1]
                    # Ignore high byte when byte write
                    if (int(RegAddr, 0) % 2) != 0:
                        return
                tmpArmPllSetting.append(RegAddr)
                if (len(tmpArmPllSetting) == 2):
                    WriteCpuClockSetting(tmpArmPllSetting)
                return
            else:
                break
    # Big.Little
    else:
        for data in InputDataList:
            if (InputLineData.lower().find("cpu clock") != -1) or (InputLineData.lower().find("cpuclock") != -1):
                if (InputLineData.lower().find("little") != -1):
                    BigLittleStr = "little"
                elif (InputLineData.lower().find("big") != -1):
                    BigLittleStr = "big"
                else:
                    print("[ERROR] Cannot find big.little keyword!")
                    sys.exit()

                if (len(tmpArmPllSetting) < 2):
                    if (InputDataList[1] == "-w") or (InputDataList[1] == "-b"):
                        RegAddr = InputDataList[2]
                    else:
                        RegAddr = InputDataList[1]
                        # Ignore high byte when byte write
                        if (int(RegAddr, 0) % 2) != 0:
                            return
                    tmpArmPllSetting.append(RegAddr)
                    if (len(tmpArmPllSetting) == 2):
                        WriteCpuClockSetting(tmpArmPllSetting, BigLittleStr)
                        del tmpArmPllSetting[:]
                    return
            else:
                break

    if InputDataList[0] == "wait":
        WriteDelay(InputDataList[1])
    elif InputDataList[0] == "wriu":
        if InputDataList[1] == "-w":
            WriteWord(InputDataList[2], InputDataList[3])
        elif InputDataList[1] == "-b":
            WriteByteMask(InputDataList[2], InputDataList[3], InputDataList[4])
        else:
            WriteByte(InputDataList[1], InputDataList[2])

def WriteArmPllEnd(backcount):
    OutputBuf.insert((len(OutputBuf) - backcount), "    ldr         r1, =(MS_BUS_RIU_ADDR + (0x100500 << 1))\n")
    OutputBuf.insert((len(OutputBuf) - backcount), "    ldr         r0, =CPU_CLOCK\n")
    OutputBuf.insert((len(OutputBuf) - backcount), "    str         r0, [r1, #(0x1e << 1)]\n")
    OutputBuf.insert((len(OutputBuf) - backcount), "\n")

def CheckEmptyItem(InputLineData, IsLastOutput = False):
    LastIndex = len(OutputBuf)
    if (IsLastOutput == False):
        PreIndexOffset = 2
    else:
        PreIndexOffset = 1
    if (OutputBuf[LastIndex - PreIndexOffset].find(str(InputLineData).rstrip()) != -1):
        for i in range(3):
            if OutputBuf[LastIndex - (i +1 )].find("//") != -1:
                del OutputBuf[LastIndex - (i + 1)]

def WriteUsbPllFunction():
    OutputBuf.append("#ifndef CONFIG_BOOT_SEQUENCE_FORCE_USB_UPGRADE_LOADER\n")
    OutputBuf.append("    //------------------------------------------------------------------------------------\n")
    OutputBuf.append("    // IP: USBPLL\n")
    OutputBuf.append("    //------------------------------------------------------------------------------------\n")
    OutputBuf.append("    bl          BootRom_InitPll_USB\n")
    OutputBuf.append("#endif\n")
    OutputBuf.append("\n")

def RegKeywordCheck(InputDataList):

    for InputData in InputDataList:
        if (InputData.find("keyword:") != -1):
            return InputData

    return None

###############################################################################################
# Main
# argv[0] = script path
# argv[1] = 0: normal arch, 1: big-little arch
# argv[2] = 0: w/ USB PLL setting, 1: w/o USB PLL setting
###############################################################################################
ScriptFileName = ""
ChipFolderPath = "./"
SupportCpuBL = ""
CallUsbSetting = "n"

# check parameters
if len(sys.argv) > 1:
    ChipFolderPath = sys.argv[1]
    for FileName in os.listdir(os.path.join(ChipFolderPath, "include/init_script")):
        if FileName.find("PLL") != -1:
            ScriptFileName = os.path.join(ChipFolderPath, os.path.join("include/init_script", FileName))
            print "ScriptFileName = " + ScriptFileName
            break

if len(sys.argv) >= 3:
    if (sys.argv[2] == "0"):
        SupportCpuBL = "n"
    else:
        SupportCpuBL = "y"

if len(sys.argv) >= 4:
    if (sys.argv[3] == "1"):
        CallUsbSetting = "y"


if len(ScriptFileName) == 0:
    ScriptFileName = raw_input("Please enter the script filename: ")
    if ScriptFileName == "":
        print "[ERROR] No Any Files Existed"
        sys.exit()

if len(SupportCpuBL) == 0:
    try:
        HasCpuBL
    except NameError:
        SupportCpuBL = "n"
    else:
        while True:
            SupportCpuBL = raw_input("Is support CPU big-little architecture(Y/N)? ")
            if SupportCpuBL.lower() == "":
                print "[ERROR] Invalid input value..."
                sys.exit()
            elif SupportCpuBL.lower() == "y" or SupportCpuBL.lower() == "n":
                SupportCpuBL = SupportCpuBL.lower()
                break

WriteStartHeader()
WriteFunctionStart(OutputFileFunctionName)

with open(ScriptFileName) as InputFileHandler:
    for InputLineData in InputFileHandler:
        InputDataPattern = re.compile("^\s+|\s* \s*|\s+$|\t")
        InputDataList = InputDataPattern.split(InputLineData)
        if InputDataList[0] == "wait":
            WriteDelay(InputDataList[1])
        elif InputDataList[0] == "wriu":
            if (FindArmPllSetting == True):
                WriteArmPll(InputLineData)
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
        elif (InputDataList[0].find("//") != -1) and (InputDataList[0].find("////") == -1) \
                and ((InputDataList[0].find("-----") != -1) or (InputLineData.lower().find("ip:") != -1)):
            InputLineData = InputLineData.replace("\t", " ")
            OutputBuf.append("    " + str(InputLineData).rstrip() + "\n")
            IsUsbSetting = CheckKeyWord(UsbKeyWordList, InputLineData)
            IsArmPllSetting = CheckKeyWord(ArmPllKeyWordList, InputLineData)
            # USB
            if (FindUsbSetting == False) and (IsUsbSetting == True) and (InputLineData.lower().find("miupll") == -1):
                OutputBuf.insert((len(OutputBuf) - 2), "#ifndef CONFIG_BOOT_SEQUENCE_FORCE_USB_UPGRADE_LOADER\n")
                FindUsbSetting = True
                if (FindArmPllSetting == True):
                    WriteArmPllEnd(3)
                FindArmPllSetting = False
            elif (FindUsbSetting == True) and (InputLineData.lower().find("ip:") != -1) \
                and (IsUsbSetting == False):
                OutputBuf.insert((len(OutputBuf) - 2), "#endif\n")
                FindUsbSetting = False
                if (FindArmPllSetting == True):
                    WriteArmPllEnd(3)
                FindArmPllSetting = False
            # ARMPLL
            elif (InputLineData.lower().find("ip:") != -1):
                if (IsArmPllSetting == True):
                    FindArmPllSetting = True
                else:
                    if (FindArmPllSetting == True):
                        WriteArmPllEnd(2)
                    FindArmPllSetting = False
            # Check empty
            CheckEmptyItem(InputLineData)

InputFileHandler.close()

CheckEmptyItem("//-----", True)
if (FindUsbSetting == True):
    OutputBuf.append("#endif\n")
elif (FindArmPllSetting == True):
    WriteArmPllEnd(0)

if (CallUsbSetting == "y"):
   WriteUsbPllFunction()

WriteFunctionEnd(OutputFileFunctionName)
OutputFileName = os.path.join(ChipFolderPath, OutputFileName)
OutputBuf = "".join(OutputBuf)
OutputFileHandler = open(OutputFileName, "w")
OutputFileHandler.write(OutputBuf)
OutputFileHandler.close()

print('\x1b[1;31m' + "Output file: " + OutputFileName + '\x1b[0m' + "\n")

