// <asm/termbits.h> has no struct termios here, so #ifdef does not see the requests that take one.
#include <asm/ioctls.h>
#include <asm/termbits.h>
#include <linux/termios.h>
#include <sys/ioctl.h>
#ifdef TCGETS
static struct termios settings;
#endif
#ifndef TCFLSH
#error a name is not visible to the preprocessor
#endif
int main(void) { return TCFLSH != 0x540B || TIOCM_OUT1 != 0x2000 || TIOCM_LOOP != 0x8000; }
