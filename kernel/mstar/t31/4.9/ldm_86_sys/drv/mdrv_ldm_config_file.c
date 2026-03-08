/******************************************************************************
 *
 * This file is provided under a dual license.  When you use or
 * distribute this software, you may choose to be licensed under
 * version 2.1 of the GNU Lesser General Public License
 * ("LGPLv2 License") or a proprietary license agreement with
 * MediaTek Inc.
 *
 * LGPLv2.1 License
 *
 * Copyright(C) 2019 MediaTek Inc.
 *
 * This program is free software; you can redistribute it and/or modify
 * it under the terms of version 2.1 of the GNU Lesser General Public
 * License as published by the Free Software Foundation.
 *
 * This program is distributed in the hope that it will be useful, but
 * WITHOUT ANY WARRANTY; without even the implied warranty of
 * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.
 * See https://www.gnu.org/licenses/old-licenses/lgpl-2.1.html for more
 * details.
 *
 * Mediatek proprietary license
 *
 * MediaTek Inc. (C) 2019. All rights reserved.
 * Copyright Statement:
 * This software/firmware and related documentation ("MediaTek Software") are
 * protected under relevant copyright laws. The information contained herein is
 * confidential and proprietary to MediaTek Inc. and/or its licensors. Without
 * the prior written permission of MediaTek inc. and/or its licensors, any
 * reproduction, modification, use or disclosure of MediaTek Software, and
 * information contained herein, in whole or in part, shall be strictly
 * prohibited.
 * BY OPENING THIS FILE, RECEIVER HEREBY UNEQUIVOCALLY ACKNOWLEDGES AND AGREES
 * THAT THE SOFTWARE/FIRMWARE AND ITS DOCUMENTATIONS ("MEDIATEK SOFTWARE")
 * RECEIVED FROM MEDIATEK AND/OR ITS REPRESENTATIVES ARE PROVIDED TO RECEIVER
 * ON AN "AS-IS" BASIS ONLY. MEDIATEK EXPRESSLY DISCLAIMS ANY AND ALL
 * WARRANTIES, EXPRESS OR IMPLIED, INCLUDING BUT NOT LIMITED TO THE IMPLIED
 * WARRANTIES OF MERCHANTABILITY, FITNESS FOR A PARTICULAR PURPOSE OR
 * NONINFRINGEMENT. NEITHER DOES MEDIATEK PROVIDE ANY WARRANTY WHATSOEVER WITH
 * RESPECT TO THE SOFTWARE OF ANY THIRD PARTY WHICH MAY BE USED BY,
 * INCORPORATED IN, OR SUPPLIED WITH THE MEDIATEK SOFTWARE, AND RECEIVER AGREES
 * TO LOOK ONLY TO SUCH THIRD PARTY FOR ANY WARRANTY CLAIM RELATING THERETO.
 * RECEIVER EXPRESSLY ACKNOWLEDGES THAT IT IS RECEIVER'S SOLE RESPONSIBILITY TO
 * OBTAIN FROM ANY THIRD PARTY ALL PROPER LICENSES CONTAINED IN MEDIATEK
 * SOFTWARE. MEDIATEK SHALL ALSO NOT BE RESPONSIBLE FOR ANY MEDIATEK SOFTWARE
 * RELEASES MADE TO RECEIVER'S SPECIFICATION OR TO CONFORM TO A PARTICULAR
 * STANDARD OR OPEN FORUM. RECEIVER'S SOLE AND EXCLUSIVE REMEDY AND MEDIATEK'S
 * ENTIRE AND CUMULATIVE LIABILITY WITH RESPECT TO THE MEDIATEK SOFTWARE
 * RELEASED HEREUNDER WILL BE, AT MEDIATEK'S OPTION, TO REVISE OR REPLACE THE
 * MEDIATEK SOFTWARE AT ISSUE, OR REFUND ANY SOFTWARE LICENSE FEES OR SERVICE
 * CHARGE PAID BY RECEIVER TO MEDIATEK FOR SUCH MEDIATEK SOFTWARE AT ISSUE.
 * The following software/firmware and/or related documentation ("MediaTek
 * Software") have been modified by MediaTek Inc. All revisions are subject to
 * any receiver's applicable license agreements with MediaTek Inc.
 *
 *****************************************************************************/

#include <linux/string.h>
#include <linux/namei.h>
#include <linux/syscalls.h>
#include <linux/file.h>
#include <linux/vmalloc.h>
#include "mdrv_mstypes.h"
#include "mdrv_ldm_sys.h"
#include "mdrv_ldm_stdlib.h"
#include "mdrv_ldm_config_file.h"


#define COMPENSATION_BIN    "Compensation.bin"
#define EDGE2D_BIN          "Edge2D.bin"
#define BACKLIGHTGAMMA_BIN  "BacklightGamma.bin"
#define LDM_INI             "ldm.ini"
#define EDGE2D_OLED_BIN          "Edge2D_Oled.bin"
#define OLED_INI             "oled.ini"
#define MAX_PATH_LEN        256
#ifndef SIZEOF
#define SIZEOF(a)           (sizeof(a)/sizeof(a[0]))
#endif
static char* ld_config_paths[] = {
    "/vendor/tvconfig/config/ldm/",
    "/tvconfig/config/ldm/",
    "/config/ldm/",
};

static ConfigFile_t stLdConfig[6] = {
    {
    .size = 0,
    .p    = NULL,
    .name = COMPENSATION_BIN,
    },
    {
    .size = 0,
    .p    = NULL,
    .name = EDGE2D_BIN,
    },
    {
    .size = 0,
    .p    = NULL,
    .name = BACKLIGHTGAMMA_BIN,
    },
    {
    .size = 0,
    .p    = NULL,
    .name = LDM_INI,
    },
    {
    .size = 0,
    .p    = NULL,
    .name = EDGE2D_OLED_BIN,
    },
    {
    .size = 0,
    .p    = NULL,
    .name = OLED_INI,
    },
};

bool MDrv_LD_PrepareConfigFile(ST_DRV_LD_CUS_PATH *pstCusPath)
{
    int i;
    char configPath[MAX_PATH_LEN];
    memset(configPath,0,MAX_PATH_LEN);
    if(pstCusPath == NULL)
    {
        LD_ERROR("Config path error:null\n");
        return false;
    }
    if(strlen(pstCusPath->aCusPathU))
    {
        if(is_path_exist((const char*)pstCusPath->aCusPathU))
        {
            strncpy(configPath,pstCusPath->aCusPathU,MAX_PATH_LEN-1);
            configPath[sizeof(configPath) - 1] = '\0';
        }
        else
        {
            LD_ERROR("Config path error aCusPathU:%s not exists\n",pstCusPath->aCusPathU);
            return false;
        }
    }
    else if(strlen(pstCusPath->aCusPath))
    {
        if(is_path_exist((const char*)pstCusPath->aCusPath))
        {
            strncpy(configPath,pstCusPath->aCusPath,MAX_PATH_LEN-1);
            configPath[sizeof(configPath) - 1] = '\0';
        }
        else
        {
            LD_ERROR("Config path error aCusPath:%s not exists\n",pstCusPath->aCusPathU);
            return false;
        }
    }
    else
    {
        for(i = 0; i < SIZEOF(ld_config_paths); i++)
        {
            if(is_path_exist(ld_config_paths[i]))
            {
                LD_INFO(" trace! find configPath path:%s \n",ld_config_paths[i]);
                strncpy(configPath,ld_config_paths[i],MAX_PATH_LEN-1);
                configPath[sizeof(configPath) - 1] = '\0';
                break;
            }
            else
            {
                LD_INFO(" trace! skip configPath path:%s \n",ld_config_paths[i]);
            }
        }
    }

    if(strlen(configPath) == 0)
    {
        LD_ERROR("Config path error:null\n");
        return false;
    }

    LD_INFO(" trace! using configPath path:%s \n",configPath);

    for(i = 0; i < SIZEOF(stLdConfig);i++)
    {
        int fd;
        int ret;
        int n;
        char path[MAX_PATH_LEN]={0};
        n = snprintf(path,MAX_PATH_LEN-1,"%s/%s",configPath,stLdConfig[i].name);
        if (n < 0 || n >= sizeof(path))
        {
            /* Handle snprintf() error */
            LD_ERROR("configPath unknown error");
            return false;
        }
        if(stLdConfig[i].p != NULL)
        {
            vfree(stLdConfig[i].p);
            stLdConfig[i].p = NULL;
        }
        fd = open(path,O_RDONLY);
        if(fd < 0)
        {
            LD_ERROR("path error:%s,%s\n",path,strerror(errno));
            return false;
        }
        ret = lseek(fd,0,SEEK_END);
        if(ret <= 0)
        {
            LD_ERROR("file size error:%s,%s,size %d\n",path,strerror(errno),ret);
            return false;
        }
        stLdConfig[i].size = ret;
        stLdConfig[i].p = vmalloc(stLdConfig[i].size);
        if(stLdConfig[i].p == NULL)
        {
            LD_ERROR("vmalloc error\n");

            close(fd);
            return false;
        }

        ret = 0;
        lseek(fd,0,SEEK_SET);
        do{
            int readSize;
            readSize = read(fd,stLdConfig[i].p+ret,stLdConfig[i].size-ret);
            if(readSize < 0)
            {
                LD_ERROR("read error:%s\n",strerror(errno));
                close(fd);
                vfree(stLdConfig[i].p);
                stLdConfig[i].p = NULL;
                return false;
            }
            ret += readSize;
        }while(ret < stLdConfig[i].size);

        close(fd);
    }
    return true;
}

ConfigFile_t *MDrv_LD_GetConfigFile(const char*configName)
{
    int i;
    if(configName == NULL)
    {
        LD_ERROR("configName is null\n");
        return NULL;
    }
    for(i = 0; i < SIZEOF(stLdConfig);i++)
    {
        if(strcmp(configName,stLdConfig[i].name) == 0)
        {
            return &stLdConfig[i];
        }
    }
    LD_ERROR("config %s not found\n",configName);
    return NULL;
}

EXPORT_SYMBOL(MDrv_LD_GetConfigFile);

