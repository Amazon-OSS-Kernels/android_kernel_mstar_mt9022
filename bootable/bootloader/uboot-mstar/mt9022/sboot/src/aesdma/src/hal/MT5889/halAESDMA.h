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


#ifndef _HAL_AESDMA_H_
#define _HAL_AESDMA_H_

#define CONFIG_SHA384 (1)
#define CONFIG_SUPPORT_AESIMI (1)
#define CONFIG_SUPPORT_AESEXT (1)
#define CONFIG_OPTEE_OPEN_SOURCE_RPMB_KEY (1)

#define MAGIC_BOOT1 0x31323637
#define MAGIC_BOOT2 0x32323637
#define MAGIC_BOOT3 0x33323637
#define MAGIC_BOOT4 0x34323637
#define MAGIC_CHUNK 0x4e554843

#define CONFIG_RIU_BASE_ADDRESS     0x1F000000
#define CONFIG_XIU_BASE_ADDRESS     0x1F600000
#define CONFIG_EMMC_BASE_ADDRESS    0x1FC00000

#ifndef TRUE
#define TRUE                        1
#endif

#ifndef FALSE
#define FALSE                       0
#endif

#ifndef U32
#define U32  unsigned int
#endif
#ifndef U16
#define U16  unsigned short
#endif
#ifndef U8
#define U8   unsigned char
#endif
#ifndef S32
#define S32  signed int
#endif
#ifndef S16
#define S16  signed short
#endif
#ifndef S8
#define S8   signed char
#endif
#ifndef NULL
#define NULL   (0)
#endif

#define REG(Reg_Addr)           (*(volatile unsigned short *)(Reg_Addr))
#define SECURE_DEBUG(reg_addr, val)      REG((reg_addr)) = (val)
#define SECURE_DEBUG_REG		(CONFIG_RIU_BASE_ADDRESS + (0x100518 << 1))
#define ROM_AUTHEN_REG          (CONFIG_RIU_BASE_ADDRESS + (0x0038E0 << 1))

#define ALIGN_8(_x_)                (((_x_) + 7) & ~7)
#define RIU     ((unsigned short volatile *) CONFIG_RIU_BASE_ADDRESS)
#define RIU8    ((unsigned char  volatile *) CONFIG_RIU_BASE_ADDRESS)
#define XIU     ((unsigned int   volatile *) CONFIG_XIU_BASE_ADDRESS)
#define XIU8    ((unsigned char  volatile *) CONFIG_XIU_BASE_ADDRESS)


#define MIU_BASE_ADDR     (0x101200)
#define DIDKEY_BASE_ADDR     (0x3800)
#define TZPC_PM_BASE_ADDR    (0x3900)
#define STR_PM_BASE_ADDR     (0x3A00)
#if defined(CONFIG_MSTAR_NS_UBOOT) || defined(CONFIG_MSTAR_BUILD_TEE_LOADER_DAT)
#define AESDMA_BASE_ADDR     (0x113D00)
#define SHARNG_BASE_ADDR     (0x113D00)
#define RSA_BASE_ADDR        (0x113D00)
#define DSCRMB67_BASE_ADDR   (0x173D00)
#else
#define AESDMA_BASE_ADDR     (0x123C00)
#define SHARNG_BASE_ADDR     (0x123C00)
#define RSA_BASE_ADDR        (0x123C00)
#define DSCRMB67_BASE_ADDR   (0x173D80)
#endif
#define DSCRMB4_BASE_ADDR    (0x122C00)
#define DMA_SECURE_BASE_ADDR (0x113D00)
#define MAILBOX_BASE_ADDR    (0x103380)
#define POR_STATUS_BASE_ADDR (0x100500)
#define AESDMACLK_BASE_ADDR  (0x100a00)
#define TZPC_NONPM_BASE_ADDR (0x123900)


#define MASK_SHA_ADDR_EXT                0x000FUL    //0x17[3:0], 0x57[3:0]
#define MASK_AESDMA_FILEIN_ADDR_EXT      0x000FUL    //0x16[3:0], 0x56[3:0]
#define MASK_AESDMA_FILEIN_NUM_EXT       0x00F0UL    //0x16[7:4], 0x56[7:4]
#define MASK_AESDMA_FILEOUT_SADDR_EXT    0x0F00UL    //0x16[11:8], 0x56[11:8]
#define MASK_AESDMA_FILEOUT_EADDR_EXT    0xF000UL    //0x16[15:12], 0x56[15:12]
#define AESDMA_FILEIN_ADDR_EXT_SHIFTBIT      (32)
#define AESDMA_FILEOUT_SADDR_EXT_SHIFTBIT    (AESDMA_FILEIN_ADDR_EXT_SHIFTBIT-8)


#define RSA_SIGNATURE_LEN                    (256)
#define SHA256_DIGEST_SIZE                   (32)
#define SHA384_DIGEST_SIZE                   (48)

#define RSA_A_BASE_ADDR                      (0x80)
#define RSA_E_BASE_ADDR                      (0x00)
#define RSA_N_BASE_ADDR                      (0x40)
#define RSA_Z_BASE_ADDR                      (0xC0)

#define AESDMA_USE_LOCAL_BUFFER              (1)
#define SECURE_WB_FIFO_OUT_ADDRESS           (SECURE_WB_FIFO_OUT_BUFFER)

#define SHARNG_CTRL_SHA_SEL_SHA256          0x0200
#define SHARNG_CTRL_SHA_SEL_SHA384          0x0400
#define SHARNG_CTRL_SHA_SEL_SM3             0x0200
#define SHARNG_CTRL_SHA_CLR                 0x0040
#define SHARNG_CTRL_SHA_MSG_BLOCK_NUM       0x0001
#define SHARNG_CTRL_SHA_FIRE_ONCE           0x0001
#define SHARNG_CTRL_SHA_READY               0x0001
#define SHARNG_CTRL_SHA_RST                 0x0080
#define SHARNG_CTRL_SHA_BUSY                0x0002

#define RSA_INT_CLR                         0x0002
#define RSA_CTRL_RSA_RST                    0x0001
#define RSA_IND32_START                     0x0001
#define RSA_IND32_CTRL_DIRECTION_WRITE      0x0002
#define RSA_IND32_CTRL_ADDR_AUTO_INC        0x0004
#define RSA_IND32_CTRL_ACCESS_AUTO_START    0x0008
#define RSA_EXP_START                       0x0001
#define RSA_STATUS_RSA_BUSY                 0x0001
#define RSA_SEL_HW_KEY                      0x0002
#define RSA_SEL_PUBLIC_KEY                  0x0004

#define DMA_SECURE_CTRL_AES_SECURE_PROTECT  0x0001
#define DMA_SECURE_CTRL_AES_SECRET_KEY_MASK 0x0060
#define DMA_SECURE_CTRL_AES_SECRET_KEY1     0x0020
#define DMA_SECURE_CTRL_AES_SECRET_KEY2     0x0040
#define DMA_SECURE_CTRL_WB2DMA_R_EN         0x0200
#define DMA_SECURE_CTRL_WB2DMA_W_EN         0x0100

#define AESDMA_CTRL_XIU_SEL_CA9             0x1000
#define AESDMA_CTRL_MIU_SEL_12M             0x8000
#define AESDMA_CTRL_SHA_FROM_IN             0x0100
#define AESDMA_CTRL_SHA_FROM_OUT            0x0200
#define AESDMA_CTRL_DMA_DONE                0x0001

#define REG_MIU4AESDMA_XTAL                 0x8000
#define REG_AESDMA_CLK_IMI_SET              0x4000
#define REG_AESDMA_DEGLITCH_MUX             0x1000
#define REG_AESDMA_FILE_RW_IMI              0x0030
#define REG_AESDMA_IMI_DISABLE_MASK         0x0002

#define AESDMA_CTRL_FILE_ST                 0x0001
#define AESDMA_CTRL_FOUT_EN                 0x0100
#define AESDMA_CTRL_CBC_MODE                0x2000
#define AESDMA_CTRL_CIPHER_DECRYPT          0x0200
#define AESDMA_CTRL_AES_EN                  0x0100
#define AESDMA_CTRL_USE_SECRET_KEY          0x1000
#define AESDMA_CTRL_RESERVE                 0x0200  // for  use efuse key1
#define AESDMA_CTRL_192KEY_EN               0x0400
#define AESDMA_CTRL_256KEY_EN               0x0080

#define REG_AESDMA_KSLOT_PARA_SRAM_INIT_DONE 0x2000
#define REG_AESDMA_KEY_SEL_MASK             0x0003
#define REG_AESDMA_UNIFORM_KEY              0x0001
#define REG_TZPC_NONPM_MSTAR_KEY_SEL_MASK   0x0030
#define REG_TZPC_NONPM_MSTAR_256KEY1        0x0010
#define REG_TZPC_NONPM_MSTAR_KEY0           0x0020
#define REG_TZPC_NONPM_MSTAR_KEY1           0x0030

#define XIU_STATUS_W_RDY                    0x0001
#define XIU_STATUS_W_ERR                    0x0008
#define XIU_STATUS_W_LEN                    0x00F0
#define XIU_STATUS_R_RDY                    0x0100
#define XIU_STATUS_R_ERR                    0x0800
#define XIU_STATUS_R_LEN                    0xF000

#define REG_USE_SECRET_KEY                  0x0800  // Disable reg_use_secret_key in normal bank

#define AESDMA_CLK_MASK                     0x1F00
#define AESDMA_CLK_DEGLITCH                 0x1000
#define AESDMA_MIU4AES_NONXTAL              0x8000

#define REG_DMAKEY_INDEX_MASK               0x00FF
#define KSLOT_INDEX_HW_UNIFORMKEY           0x0001
#define KSLOT_INDEX_HW_EFUSE256KEY0         0x0001
#define KSLOT_INDEX_HW_EFUSE256KEY1         0x0002
#define MASTER_256KEY0_VALID_STATUS         0x0001
#define MASTER_256KEY1_VALID_STATUS         0x0002
#define MASTER_KEY0_VALID_STATUS            0x0004
#define MASTER_KEY1_VALID_STATUS            0x0008

typedef enum
{
    E_SYS_QUERY_MOBF_KEY_SAVED,
    E_SYS_QUERY_MOBF_ENABLED,
    E_SYS_QUERY_TRNG_KEY_SAVED,
} E_SYS_QUERY;


void HAL_AESDMA_DisableXIUSelectCA9(void);
void HAL_AESDMA_WB2DMADisable(void);
void HAL_AESDMA_ShaFromOutput(void);
void HAL_AESDMA_ShaFromInput(void);
void HAL_AESDMA_SetXIULength(U32 u32Size);
void HAL_AESDMA_UseHwKey(void);
void HAL_AESDMA_CipherDecrypt(void);
void HAL_AESDMA_Disable(void);
void HAL_AESDMA_FileOutEnable(U8 u8FileOutEnable);
void HAL_AESDMA_SetFileinAddr(unsigned long ulongaddr);
void HAL_AESDMA_Start(U8 u8AESDMAStart);
U16 HAL_AESDMA_GetStatus(void);
void HAL_RSA_ClearInt(void);
void HAL_RSA_Reset(void);
void HAL_RSA_Ind32Ctrl(U8 u8dirction);
void HAL_RSA_LoadSiganature(U32 *ptr_Sign);
void HAL_RSA_LoadKeyE(U32 *ptr_E);
void HAL_RSA_LoadKeyN(U32 *ptr_N);
void HAL_RSA_SetKeyLength(U16 u16keylen);
void HAL_RSA_SetKeyType(U8 u8hwkey, U8 u8pubkey);
void HAL_RSA_ExponetialStart(void);
U16 HAL_RSA_GetStatus(void);
void HAL_RSA_FileOutStart(void);
void HAL_RSA_SetFileOutAddr(U32 u32offset);
U32 HAL_RSA_FileOut(void);
void HAL_SHA_Reset(void);
void HAL_SHA_SetLength(U32 u32Size);
void HAL_SHA_SelMode(U8 u8sha256);
U16 HAL_SHA_GetStatus(void);
void HAL_SHA_Clear(void);
void HAL_SHA_Out(unsigned long ulongBuf);


void HAL_SHA_Clear_Reset(void);
#define AESDMA_ENGINE_ECB (0x8100)
#define AESDMA_ENGINE_CBC (0xA100)

void HAL_AESDMA_Reset(void);
void HAL_AESDMA_SetEngine(U32 engine);
void HAL_AESDMA_SetDecrypt(U32 decrypt);
void HAL_AESDMA_SetKey(U32* key);
#if defined(CONFIG_SUPPORT_AESEXT) && (CONFIG_SUPPORT_AESEXT == 1)
void HAL_AESDMA_SetIV(U32* iv);
void HAL_AESDMA_WB2DMAEnable(void);
#endif
void HAL_AESDMA_SetFileInAddr(unsigned long addr);
void HAL_AESDMA_SetFileOutAddr(unsigned long addr);
void HAL_AESDMA_SetFileSize(U32 len);
U32 HAL_AESDMA_IsFinished(void);
unsigned int HAL_SYS_Query(E_SYS_QUERY query, unsigned int* result);
void HAL_AESDMA_EnableRNGKey(void);
void HAL_AESDMA_DisableRNGKey(void);
void HAL_AESDMA_ClearRNGKey(void);
void HAL_SHA_SetByPassTable(U8 bEnable);
void HAL_SHA_SetAddress(unsigned long u32Addr);
void HAL_SHA_Start(void);
void HAL_AESDMA_SetKeyIndex(E_AESDMA_KEYTYPE keytype, U32* key);
void HAL_AESDMA_Start_FileOutEn(U8 u8AESDMAStart);

unsigned short HAL_AESDMA_TRNG(void);
void HAL_AESDMA_DisableHwKey(void);

#if (defined(CONFIG_SHA384) && (CONFIG_SHA384 == 1))
void HAL_SHA_Out_SHA384(unsigned long ulongBuf);
#endif

#if (defined(CONFIG_SUPPORT_AESIMI) && (CONFIG_SUPPORT_AESIMI == 1))
U32 HAL_AESDMA_CapAESIMI(void);
void HAL_AESDMA_CLKtoIMI(void);
void HAL_AESDMA_CLKtoMIU(void);
void HAL_AESDMA_FileRWIMI(U8 u8IsIMI, unsigned long ulongaddr);
#endif
#endif
