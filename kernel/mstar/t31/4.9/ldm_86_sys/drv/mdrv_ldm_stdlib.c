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
#include <linux/version.h>

static long errno = 0;
long get_errno(void)
{
    return errno;
}
int atoi(const char *str)
{
    int i = 0;
    if(sscanf(str, "%i", &i) != 1)
    {
        return 0;
    }
    return i;
}
bool is_path_exist(const char *path)
{
    struct path stPath;
    int s32Error;

    if (!path || !*path)
        return false;

    s32Error = kern_path(path, LOOKUP_FOLLOW, &stPath);
    if (s32Error)
        return false;

    path_put(&stPath);
    return true;
}

long read(unsigned int fd, char *buf, size_t count)
{
    mm_segment_t stFs = get_fs();
    struct file * pstFilp;
    long cnt;
    set_fs(KERNEL_DS);
    errno = 0;
    pstFilp = fget(fd);
    if(pstFilp==NULL)
        return -1;
    cnt = vfs_read(pstFilp, buf, count, &pstFilp->f_pos);
    fput(pstFilp);
    set_fs(stFs);
    if(cnt < 0)
    {
        printk(KERN_INFO"read file fail:%d:%ld\n",fd,cnt);
        errno = cnt;
        cnt = -1;
    }
    return cnt;
}
long write(unsigned int fd, const char *buf, size_t count)
{
    mm_segment_t stFs = get_fs();
    struct file * pstFilp;
    long cnt;
    set_fs(KERNEL_DS);
    errno = 0;
    pstFilp = fget(fd);
    if(pstFilp==NULL)
        return -1;
    cnt = vfs_write(pstFilp, buf, count, &pstFilp->f_pos);
    fput(pstFilp);
    set_fs(stFs);
    if(cnt < 0)
    {
        printk(KERN_INFO"write file fail:%d:%ld\n",fd,cnt);
        errno = cnt;
        cnt = -1;
    }
    return cnt;
}

long open(const char *filename, int flags)
{
    long fd;
    mm_segment_t stFs;
    errno = 0;
    if(!is_path_exist(filename))
    {
        errno = -ENOENT;
        return -1;
    }
    stFs = get_fs();
    set_fs(KERNEL_DS);
#if LINUX_VERSION_CODE >= KERNEL_VERSION(4,19,0)
    fd = ksys_open(filename,flags,0644);
#else
    fd = sys_open(filename,flags,0644);
#endif
    if(fd < 0)
    {
        printk(KERN_INFO"Open file fail:%s:%ld\n",filename,fd);
        errno = fd;
        fd = -1;
    }
    set_fs(stFs);
    return fd;
}
off_t lseek(unsigned int fd, off_t offset, unsigned int whence)
{
    mm_segment_t stFs = get_fs();
    struct file * pstFilp;
    long ret;
    set_fs(KERNEL_DS);
    errno = 0;
    pstFilp = fget(fd);
    if(pstFilp==NULL)
        return -1;
    ret = pstFilp->f_op->llseek(pstFilp,offset,whence);
    fput(pstFilp);
    set_fs(stFs);
    if(ret < 0)
    {
        printk(KERN_INFO"lseek file fail:%d:%ld\n",fd,ret);
        errno = ret;
        ret = -1;
    }
    return ret;
}

long close(unsigned int fd)
{
    mm_segment_t stFs = get_fs();
    long ret;
    set_fs(KERNEL_DS);
    errno = 0;
#if LINUX_VERSION_CODE >= KERNEL_VERSION(4,19,0)
    ret = ksys_close(fd);
#else
    ret = sys_close(fd);
#endif
    set_fs(stFs);
    if(ret < 0)
    {
        printk(KERN_INFO"close file fail:%d:%ld\n",fd,ret);
        errno = ret;
        ret = -1;
    }
    return ret;
}

long ioctl(unsigned int fd, unsigned int cmd, unsigned long arg)
{
    mm_segment_t stFs = get_fs();
    long ret;
    set_fs(KERNEL_DS);
    errno = 0;
#if LINUX_VERSION_CODE >= KERNEL_VERSION(4,19,0)
    ret = ksys_ioctl(fd,cmd,arg);
#else
    ret = sys_ioctl(fd,cmd,arg);
#endif
    set_fs(stFs);
    if(ret < 0)
    {
        errno = ret;
        ret = -1;
    }
    return ret;
}
char * strerror(int err)
{
    static char buf[32];
    int n;
    n = snprintf(buf,32,"kernel errno:%d\n",err);
    if(n<0)
        printk(KERN_INFO"char size error\n");
    return buf;
}
