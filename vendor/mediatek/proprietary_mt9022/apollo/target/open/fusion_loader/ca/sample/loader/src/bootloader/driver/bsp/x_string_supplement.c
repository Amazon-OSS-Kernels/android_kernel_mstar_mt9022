#include <string.h>


size_t
x_strlcpy(char *dst, const char *src, size_t siz)
{
	return snprintf(dst, siz, "%s", src);
}

char *
x_strchr(const char *_src, char _val)
{
	if (!_src)
		return NULL;

	while (*_src) {
		if(*_src == _val)
			return _src;
		_src ++;
	}

	return NULL;
}


