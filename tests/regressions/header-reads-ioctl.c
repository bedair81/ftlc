// part of header-reads.c
#include <asm/ioctl.h>
#if !defined(IOC_IN) || !defined(IOCSIZE_MASK)
#error a name is not visible
#endif
int request(void) { return _IOWR('d', 3, int); }
