#ifndef _LZHS_H
#define _LZHS_H

#include <stdint.h>

#ifndef UNLIKELY
#define UNLIKELY(x)  __builtin_expect (!!(x), 0)
#endif

struct lzhs_header {
	uint32_t uncompressedSize, compressedSize;
	uint8_t checksum, spare[7];
};

#endif
