// files: header-reads-ioctl.c
// A system header brings the names of the headers that it reads.
#include <linux/uinput.h>
#include <malloc.h>
#include <sys/wait.h>
#if !defined(EVIOCGNAME) || !defined(_IOWR) || !defined(_IOC_NRMASK) || !defined(SIOCGIFCONF)
#error a name is not visible
#endif
#if defined(AF_VSOCK) || defined(S_ISREG)
#error a name is visible without its header
#endif
int request(void);
int main(void) {
    ucontext_t c = {0};
    return printf("%d\n", (int)c.uc_stack.ss_size) != 2 || request() != 0xc0046403 || _IOC_SIZEMASK != 16383;
}
