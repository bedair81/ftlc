// part of header-reads.c
#include <asm/ioctl.h>
int request(void) { return _IOWR('d', 3, int); }
