#if defined(CONFIG_MSTAR_ROM_BOOT_WITH_EMMC_FLASH)
#include "../mmc/inc/common/eMMC.h"
#include "../part_emmc.h"
#endif

#include "../../include/autoconf.h"
#include "../../../u-boot-2011.06/MstarApp/include/MsTrustZone.h"
#include "../MMAPInfo.h"
#define EMMC_BLOCK_SIZE (512)

#if defined (CONFIG_TEE_LOADER)
#define UBOOTOFFSET 0x2400
#else
#define UBOOTOFFSET 0x400
#endif

int ns_find_mbootbak(void)
{
    U8* part_name1 ="MBOOTBAK";
    U8* part_name2 ="MBOOT";
    U8 u8_i           = 0;
    U8 u8_j           = 0;
    U8 u8found_part   = 0;
    U32 u32RAM_START  = 0 ;
    U32 u32RAM_END    = 0;
    U32 u32RAM_SIZE   = 0;
    U8  u8len_name    = 7; //length of string MBOOTBAK
    emmc_partition_t mpart;

    // iterate to find  MBOOTBAK partition
    for(u8_i=0; u8_i<= EMMC_RESERVED_FOR_MAP_V2;u8_i++)//CustomizeID=0
    {
        if(eMMC_ReadData_MIU((U8*)&mpart, EMMC_BLOCK_SIZE, u8_i))
            break; // emmc read fail

        u8found_part = 1;

        for (u8_j=0; u8_j<u8len_name; u8_j++)
        {
            if (mpart.name[u8_j]!=part_name1[u8_j])
            {
                u8found_part = 0;
                break;
            }
        }

        if (u8found_part)
        {
            //Load chunker size=0x400, 0x2400 is chunkder+customer keybank
            eMMC_ReadData_MIU(CONFIG_UBOOT_LOADADDR-UBOOTOFFSET, UBOOTOFFSET, mpart.start_block);

            //Authenticate Chunk header
            if(MDrv_AESDMA_SecureMain_SHA384(CONFIG_UBOOT_LOADADDR-UBOOTOFFSET , 0x2F0, CONFIG_UBOOT_LOADADDR-UBOOTOFFSET+0x300, 0x0) == 0)
            {
                //*(volatile unsigned int*)(0x1F201300) = 'C';
                return 0;
            }

            u32RAM_START = *((U32 *)(CONFIG_UBOOT_LOADADDR-UBOOTOFFSET+4));
            u32RAM_END   = *((U32 *)(CONFIG_UBOOT_LOADADDR-UBOOTOFFSET+8));
            u32RAM_SIZE  = u32RAM_END - u32RAM_START;

            //Load uboot nad SECURITY INFO Size 0x110
#if defined (CONFIG_TEE_LOADER)
            eMMC_ReadData_MIU(CONFIG_UBOOT_LOADADDR, u32RAM_SIZE+0x110, mpart.start_block+0x12);
#else
            eMMC_ReadData_MIU(CONFIG_UBOOT_LOADADDR, u32RAM_SIZE+0x110, mpart.start_block+0x2);
#endif

            //Authenticate Chunk header
            if(MDrv_AESDMA_SecureMain_SHA384(CONFIG_UBOOT_LOADADDR, u32RAM_SIZE, CONFIG_UBOOT_LOADADDR+u32RAM_SIZE+0x10, 0x0) == 0)
            {
                //*(volatile unsigned int*)(0x1F201300) = 'M';
                return 0;
            }

            break;
        }
    }

    if (u8found_part) //try find MBOOT partition and copy from MBOOTBAK to MBOOT
    {
        u8len_name = 4; // length of string MBOOT

        // iterate to find specific partition
        for(u8_i=0; u8_i<= EMMC_RESERVED_FOR_MAP_V2; u8_i++)//CustomizeID=0
        {
            if(eMMC_ReadData_MIU((U8*)&mpart, EMMC_BLOCK_SIZE, u8_i))
                break; // emmc read fail

            u8found_part = 1;

            for (u8_j=0; u8_j<u8len_name; u8_j++)
            {
                if (mpart.name[u8_j]!=part_name2[u8_j])
                {
                    u8found_part = 0;
                    break;
                }
            }

            if (u8found_part)
            {
                //*(volatile unsigned int*)(0x1F201300) = 'F';
                eMMC_WriteData_MIU(CONFIG_UBOOT_LOADADDR-UBOOTOFFSET, u32RAM_SIZE+0x110+UBOOTOFFSET, mpart.start_block);
                return 1;
            }
        }
    }

    return 0;
}
