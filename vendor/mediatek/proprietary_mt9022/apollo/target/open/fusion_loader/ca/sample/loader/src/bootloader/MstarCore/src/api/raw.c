#include <stdio.h>
#include <limits.h>
#include "u_common.h"
#include "x_bim.h"
#include "msdc_if.h"

#define UBOOT_PARTITION "MPOOL"
int raw_read(unsigned int addr, unsigned int offset, unsigned int len)
{
    uint32_t pid;
    if (Loader_GetPartIDByName((char*)UBOOT_PARTITION, &pid)) {
        return ERR_UENV_NO_PARTITION;
    }
    if (Loader_ReadMsdc(pid, offset, addr, len) != len)
        return ERR_UENV_NO_PARTITION;

	return 0;
}
