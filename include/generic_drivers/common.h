#ifndef _GENERIC_DRIVERS_COMMON_H_
#define _GENERIC_DRIVERS_COMMON_H_

#include <stdint.h>
#include <stddef.h>

// TODO: cleanup + generic driver default hooks (hal_wait etc)

void *memcpy (void *dest, const void *src, size_t len);

void *memset (void *dest, int val, size_t len);


#endif /* _GENERIC_DRIVERS_COMMON_H_ */
