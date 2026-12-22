#include "generic_drivers/common.h"

// TODO: cleanup + generic driver default hooks (hal_wait etc)

// fallback implementations for compiler-emitted calls; overridden by mcu_utils if linked
__attribute__((weak, optimize("no-tree-loop-distribute-patterns")))
void *memcpy (void *dest, const void *src, size_t len) {

	char *d = dest;
	const char *s = src;

	while (len--) *d++ = *s++;
	return dest;
}

//- - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - -

// fallback implementations for compiler-emitted calls; overridden by mcu_utils if linked
__attribute__((weak, optimize("no-tree-loop-distribute-patterns")))
void *memset (void *dest, int val, size_t len) {

	unsigned char *ptr = dest;

	while (len-- > 0) *ptr++ = val;
	return dest;
}
