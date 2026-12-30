// The terminal, file and socket requests of <sys/ioctl.h>, some of which also come from the kernel's own headers.
#include <sys/ioctl.h>
#include <fcntl.h>
#include <unistd.h>
#if !defined(TIOCGPTPEER) || !defined(SIOCGIFMAP) || !defined(FIONCLEX) \
        || !defined(SIOCGIFCONF) || !defined(TIOCGEXCL)
#error a name is not visible to the preprocessor
#endif
static_assert(FIONCLEX == 0x5450 && FIOQSIZE == 0x5460 && TIOCINQ == 0x541B && TIOCVHANGUP == 0x5437);
static_assert(TCGETS == 0x5401 && TCSETSF == 0x5404 && TCGETA == 0x5405 && TCSETAF == 0x5408 && TCFLSH == 0x540B);
static_assert(TIOCGPTN == 0x80045430 && TIOCSPTLCK == 0x40045431 && TIOCGDEV == 0x80045432 && TIOCGPTPEER == 0x5441);
static_assert(TIOCSIG == 0x40045436 && TIOCGEXCL == 0x80045440 && TIOCGRS485 == 0x542E && TIOCSTI == 0x5412);
static_assert(SIOCADDRT == 0x890B && SIOCGIFMAP == 0x8970 && SIOCSIFVLAN == 0x8983 && SIOCGMIIPHY == 0x8947);
static_assert(SIOCETHTOOL == 0x8946 && SIOCGIFCONF == 0x8912);
static_assert(SIOCBONDENSLAVE == 0x8990 && SIOCBRADDBR == 0x89a0 && SIOCDEVPRIVATE == 0x89F0 && SIOCSARP == 0x8955);
static_assert(_IOC_SIZEMASK == 16383 && _IOC_NRMASK == 255 && _IOC_TYPEMASK == 255 && _IOC_DIRMASK == 3);
static_assert(((TIOCGPTN >> _IOC_SIZESHIFT) & _IOC_SIZEMASK) == sizeof(unsigned));
const char* name(unsigned long request) {
    switch (request) {
#define NAME(x) \
    case x: return #x;
        NAME(TIOCGPTN) NAME(TIOCSPTLCK) NAME(TCGETS) NAME(SIOCADDRT) NAME(SIOCPROTOPRIVATE)
    }
    return "";
}
int main() {
    int p[2], n = 0;
    if (pipe(p) || write(p[1], "abc", 3) != 3 || ioctl(p[0], TIOCINQ, &n) || n != 3) return 1;
    if (ioctl(p[0], FIOCLEX) || fcntl(p[0], F_GETFD) != FD_CLOEXEC) return 2;
    if (ioctl(p[0], FIONCLEX) || fcntl(p[0], F_GETFD) != 0) return 3;
    int m = open("/dev/ptmx", O_RDWR | O_NOCTTY);
    if (m >= 0) {
        int lock = 0, index = -1;
        if (ioctl(m, TIOCSPTLCK, &lock) || ioctl(m, TIOCGPTN, &index) || index < 0) return 4;
    }
    return name(0x80045430)[7] != 'N' || name(0x890B)[0] != 'S' || *name(1);
}
