#ifndef _DTBO_H_
#define _DTBO_H_

typedef enum {
	DEVICE_DVFS = 0,
	DEVICE_DEFAULT,
	DEVICE_MAX,
}E_DEVICE_TYPE;


/*
    return 0 if success
    return otherwise if failed
*/
typedef int (*device_select_callback)(int* id, int* rev);


/*
    return 0 if success
    return otherwise if failed
*/
int dtbo_register_selector(E_DEVICE_TYPE t, device_select_callback cb);

#endif
