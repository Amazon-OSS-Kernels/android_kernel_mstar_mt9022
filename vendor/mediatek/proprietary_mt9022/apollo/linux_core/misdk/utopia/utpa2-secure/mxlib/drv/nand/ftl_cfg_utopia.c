/*
 * Copyright 2008, Freescale Semiconductor, Inc
 * Andy Fleming
 *
 * Based vaguely on the Linux code
 *
 * See file CREDITS for list of people who contributed to this
 * project.
 *
 * This program is free software; you can redistribute it and/or
 * modify it under the terms of the GNU General Public License as
 * published by the Free Software Foundation; either version 2 of
 * the License, or (at your option) any later version.
 *
 * This program is distributed in the hope that it will be useful,
 * but WITHOUT ANY WARRANTY; without even the implied warranty of
 * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
 * GNU General Public License for more details.
 *
 * You should have received a copy of the GNU General Public License
 * along with this program; if not, write to the Free Software
 * Foundation, Inc., 59 Temple Place, Suite 330, Boston,
 * MA 02111-1307 USA
 */


#include "./inc/ftl/ftl_api.h"
#define FTL_INTERNAL_TEST       0

static U8* gpu8_DataBuf;
#if defined(FTL_INTERNAL_TEST) && FTL_INTERNAL_TEST
static U8* gpu8_TestWBuf, *gpu8_TestRBuf;
struct check_magic
{
    int test_offset;
    int test_size;
    int magic;
};
#endif
unsigned int FTL_STARTBLK = 0;
unsigned int FTL_BLKCNT = 0;

extern int nand_unfd_init(void);
int MDrv_FTL_Read(void *pBuf, unsigned int Cnt256B, unsigned int Adr256B)
{
    #if defined(MSTAR_FTL_ENABLE) && MSTAR_FTL_ENABLE
    U32 u32_Err;
    U32 u32_Adr512B;
    U32 u32_Cnt512B;
//    printf("[%s]Adr256 %Xh, Cnt256 %Xh\n",__func__, Adr256B, Cnt256B);        

    u32_Adr512B = Adr256B/2;
    if(Adr256B%2 && Cnt256B > 0)
    {
//        printf("[%s] 1 Adr512 %Xh, Adr256 %Xh, Cnt256 %Xh\n",__func__, u32_Adr512B, Adr256B, Cnt256B);        
        u32_Err = NFTL_ReadData((U8*)gpu8_DataBuf, 1, u32_Adr512B);
        if(u32_Err)
            return u32_Err;
        memcpy(pBuf, gpu8_DataBuf+256, 256);
        u32_Adr512B += 1;
        Cnt256B -= 1;
        Adr256B += 1;        
        pBuf =(void*)((unsigned long)pBuf + 256);
    }
    u32_Cnt512B = Cnt256B/2;
    if(u32_Cnt512B)
    {
//        printf("[%s] 2 Adr512 %Xh, Adr256 %Xh, Cnt256 %Xh, Cnt512 %Xh\n",__func__, u32_Adr512B, Adr256B, Cnt256B, u32_Cnt512B);
        
        u32_Err = NFTL_ReadData(pBuf, u32_Cnt512B, u32_Adr512B);
        if(u32_Err)
            return u32_Err;        
        pBuf =(void*)((unsigned long)pBuf + u32_Cnt512B*512);
        u32_Adr512B+=u32_Cnt512B;
        Cnt256B-= u32_Cnt512B*2;        
    }
    if(Cnt256B)
    {
//        printf("[%s] 3 Adr512 %Xh, Adr256 %Xh, Cnt256 %Xh\n",__func__, u32_Adr512B, Adr256B, Cnt256B);        
        u32_Err = NFTL_ReadData((U8*)gpu8_DataBuf, 1, u32_Adr512B);
        if(u32_Err)
            return u32_Err;        
        memcpy(pBuf, gpu8_DataBuf, 256);
    }
    #endif
    
    return 0;
}

int MDrv_FTL_Write(void *pBuf, unsigned int Cnt256B, unsigned int Adr256B)
{
    #if defined(MSTAR_FTL_ENABLE) && MSTAR_FTL_ENABLE
    U32 u32_Err;
    U32 u32_Adr512B;
    U32 u32_Cnt512B;
//    printf("[%s]Adr256 %Xh, Cnt256 %Xh\n",__func__, Adr256B, Cnt256B);        
    
    u32_Adr512B = Adr256B/2;
    if(Adr256B%2 && Cnt256B > 0)
    {
//        printf("[%s] 1 Adr512 %Xh, Adr256 %Xh, Cnt256 %Xh\n",__func__, u32_Adr512B, Adr256B, Cnt256B);
        u32_Err = NFTL_ReadData((U8*)gpu8_DataBuf, 1, u32_Adr512B);
        if(u32_Err)
            return u32_Err;
        memcpy(gpu8_DataBuf+256, pBuf, 256);
        
//        printf("[%s] 1.1 Adr512 %Xh, Adr256 %Xh, Cnt256 %Xh\n",__func__, u32_Adr512B, Adr256B, Cnt256B);
        u32_Err = NFTL_WriteData((U8*)gpu8_DataBuf, 1, u32_Adr512B);
        if(u32_Err)
            return u32_Err;
        
        u32_Adr512B += 1;
        Cnt256B -= 1;
        Adr256B += 1;
        pBuf =(void*)((unsigned long)pBuf + 256);
    }
    u32_Cnt512B = Cnt256B/2;
    if(u32_Cnt512B)
    {
//        printf("[%s] 2 Adr512 %Xh, Adr256 %Xh, Cnt256 %Xh, Cnt512 %Xh\n",__func__, u32_Adr512B, Adr256B, Cnt256B, u32_Cnt512B);
        
        u32_Err = NFTL_WriteData((U8*)pBuf, u32_Cnt512B, u32_Adr512B);
        if(u32_Err)
            return u32_Err;
        pBuf = (void*)((unsigned long)pBuf + u32_Cnt512B*512);
        u32_Adr512B+=u32_Cnt512B;
        Cnt256B-= u32_Cnt512B*2; 
    }

    if(Cnt256B)
    {
//        printf("[%s] 3 Adr512 %Xh, Adr256 %Xh, Cnt256 %Xh\n",__func__, u32_Adr512B, Adr256B, Cnt256B);
        u32_Err = NFTL_ReadData((U8*)gpu8_DataBuf, 1, u32_Adr512B);
        if(u32_Err)
            return u32_Err;
        memcpy(gpu8_DataBuf, pBuf, 256);
//        printf("[%s] 3.1 Adr512 %Xh, Adr256 %Xh, Cnt256 %Xh\n",__func__, u32_Adr512B, Adr256B, Cnt256B);        
        u32_Err = NFTL_WriteData((U8*)gpu8_DataBuf, 1, u32_Adr512B);
        if(u32_Err)
            return u32_Err;
        
    }
    #endif
    return 0;
}
U32 MDrv_FTL_GetSecureRangeSize(void)
{
    #if defined(MSTAR_FTL_ENABLE) && MSTAR_FTL_ENABLE
    return NFTL_GetDataCapacity()<<1;
    #else
    return 0;
    #endif
}

int MDrv_FTL_GetUID(U8 *pBuf)
{
    #if defined(MSTAR_FTL_ENABLE) && MSTAR_FTL_ENABLE
    //U32 u32_Err;
    NAND_DRIVER *pNandDrv = drvNAND_get_DrvContext_address();
    //HAL_Lock_FCIE();
    //u32_Err = NC_ReadUniqueID(pBuf);
    //HAL_UnLock_FCIE();
    //if(u32_Err)
	//{
		memset(pBuf, 0, 16);
        memcpy(pBuf, pNandDrv->au8_ID, pNandDrv->u8_IDByteCnt);
        return 16;
	//}
    
    //return 16;
    #else
    return 0;
    #endif
}

static __inline void ftl_dump_mem_line(unsigned char *buf, int cnt)
{
	int i;

	printf(" 0x%08lX: ", (unsigned long)buf);
	
	for (i= 0; i < cnt; i++)
		printf("%02X ", buf[i]);

	printf(" | ");

	for (i = 0; i < cnt; i++)
		printf("%c", (buf[i] >= 32 && buf[i] < 128) ? buf[i] : '.');

	printf("\n");
}

void ftl_dump_mem(unsigned char *buf, int cnt)
{
	int i;

	for (i= 0; i < cnt; i+= 16)
		ftl_dump_mem_line(buf + i, 16);
}

U32 ftl_DataCompare(U8 *pu8_buf0, U8 *pu8_buf1, U32 u32_byteCnt)
{
	U32 u32_i;
	U8  u8_ErrFlag=0;

	for (u32_i=0; u32_i < u32_byteCnt; u32_i++)
	{
		if (pu8_buf0[u32_i] != pu8_buf1[u32_i])
		{
			printf("error: i:%08X  buf0:%02X  buf1:%02X \n",
				u32_i, pu8_buf0[u32_i], pu8_buf1[u32_i]);
			
			u8_ErrFlag = 1;
			break;
		}
	}
    return u8_ErrFlag;
}

int MDrv_FTL_Init(void)
{
    #if defined(MSTAR_FTL_ENABLE) && MSTAR_FTL_ENABLE
    static int init_flag = 0;
   
    FTL_STARTBLK = 0xD0;
    FTL_BLKCNT = 28;        //minimun block count is 28

    if(init_flag == 0)
    {
        nand_unfd_init();
        #if 1
        if(NC_Get_WP_RangeNStart(&FTL_STARTBLK, &FTL_BLKCNT))
        {
            printf("Error NAND SecureRange is not Set\n");
            return 1;
        }
        printf("Start blk %Xh, blk cnt %Xh\n", FTL_STARTBLK, FTL_BLKCNT);
        #endif
    }
    //FTL_STARTBLK = 0xD0;
    //FTL_BLKCNT = 28;        //minimun block count is 28
    
    if(NFTL_Init(FTL_STARTBLK, FTL_BLKCNT))
        return 1;

    printf("FTL size %Xh 256B\n", MDrv_FTL_GetSecureRangeSize());
    
    if(init_flag == 0)
    {
        gpu8_DataBuf = (U8*)FMALLOC(512);
        #if defined(FTL_INTERNAL_TEST) && FTL_INTERNAL_TEST
        gpu8_TestRBuf = (U8*)FMALLOC(16384);
        gpu8_TestWBuf = (U8*)FMALLOC(16384);
        #endif
        init_flag = 1;
        #if defined(FTL_INTERNAL_TEST) && FTL_INTERNAL_TEST
        {
            int i,j;
            int size = MDrv_FTL_GetSecureRangeSize();
            int test_offset, test_size;
            struct check_magic *cm;
            U32 u32_Err;
            for(j = 0; j < 4; j ++)
            {
                for(i = 0; i < 4096; i ++)
                {
                    gpu8_TestWBuf[j*4096+i] = ((j*17-3)+i)& 0xFF;
                }
            }
            
            printf("FTL size %Xh 256B\n", size);
            //check last write pattern
            u32_Err = MDrv_FTL_Read((gpu8_TestRBuf), 1, 0);
            if(u32_Err)
                return u32_Err;
            cm = (struct check_magic *)gpu8_TestRBuf;
            if(cm->magic == 0x3697)
            {
                test_offset = cm->test_offset;
                test_size = cm->test_size;
                printf("have initial data test_offset %Xh, test_size %Xh\n",test_offset, test_size);
                
                u32_Err = MDrv_FTL_Read((gpu8_TestRBuf), test_size, test_offset);
                if(u32_Err)
                    return u32_Err;
                if(ftl_DataCompare((gpu8_TestWBuf), (gpu8_TestRBuf), test_size *256))
                {
                    ftl_dbg(0,1, "last compare memory error\n");
                }                
            }
            #if 1            
            //for(i = 0; i < 16; i ++)
            i = 0;
            while(1)
            {
                printf("Run %Xh\n", i);
                test_offset = (i*23+19)%size;
                test_size = (((i*13+17)%64 + test_offset) > size )? (size - test_offset) : (i*13+17)%64;
                if((test_offset%2!=0) && (test_size%2 !=0) )
                    test_size --;
                if(test_offset == 0)
                {
                    test_offset =1;
                    if(test_size)
                        test_size --;
                }
                cm = (struct check_magic *)gpu8_TestRBuf;
                cm->magic = 0x3697;
                cm->test_offset = test_offset;
                cm->test_size = test_size;
                u32_Err = MDrv_FTL_Write((gpu8_TestRBuf), 1, 0);
                if(u32_Err)
                    return u32_Err;
                
                printf("Write Block %Xh, size %Xh\n", test_offset, test_size);
                u32_Err = MDrv_FTL_Write((gpu8_TestWBuf), test_size, test_offset);
                if(u32_Err)
                    return u32_Err;
                printf("Read Block %Xh, size %Xh\n", test_offset, test_size);
                u32_Err = MDrv_FTL_Read((gpu8_TestRBuf), test_size, test_offset);
                if(u32_Err)
                    return u32_Err;

                if(ftl_DataCompare((gpu8_TestWBuf), (gpu8_TestRBuf), test_size *256))
//                if(memcmp((gpu8_TestWBuf+(i*17+19)), (gpu8_TestRBuf), ((i*23+19)%size) *256))
                {
                    ftl_dbg(0,1, "compare memory error\n");
                    break;
                }
                printf("compare OK\n");
                nand_hw_timer_delay(DELAY_1s_in_us);
                i ++;
            }
            #else
            
            u32_Err = MDrv_FTL_Write((gpu8_TestWBuf), 2, 1);
            if(u32_Err)
                return u32_Err;
            u32_Err = MDrv_FTL_Read((gpu8_TestRBuf), 2, 1);
            if(u32_Err)
                return u32_Err;
            
            if(memcmp(gpu8_TestWBuf, (gpu8_TestRBuf), 2))
            {
                ftl_dbg(0,1, "compare memory error\n");
            }
            printf("wBuf\n");
            ftl_dump_mem(gpu8_TestWBuf, 0x200);
            printf("rBuf\n");        
            ftl_dump_mem(gpu8_TestRBuf, 0x200);
            #endif
        }
        #endif
        
    }
    #endif
    return 0;
}


//===========================================
void NFTL_Sleep(U32 u32_us)
{
    while(u32_us > 20000)
    {
        MsOS_DelayTaskUs(20000);
        u32_us -= 20000;
    }
    MsOS_DelayTaskUs(u32_us);
}

void *FMALLOC(unsigned int ByteCnt)
{
    void *p;
    p = malloc(ByteCnt+UNFD_CACHE_LINE-1);
    if(NULL==p)
    {
        ftl_dbg(FTL_DBG_LV_ERR,1,"size: %Xh \n", ByteCnt);
        NFTL_Die();
        return NULL;
    }
    p = (void*)(((unsigned long)p+(UNFD_CACHE_LINE-1)) & ~(UNFD_CACHE_LINE-1));
    return p;
}

void FFREE(void *p)
{
}



