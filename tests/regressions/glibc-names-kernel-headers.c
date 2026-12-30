// Names that kernel headers share with <sys/mman.h>, <sys/auxv.h> and <sys/ioctl.h>, without those headers.
#include <asm/hwcap.h>
#include <linux/memfd.h>
#include <linux/perf_event.h>
#if !defined(MFD_HUGETLB) || !defined(MFD_NOEXEC_SEAL) || !defined(IOC_IN) || !defined(_IOC_SIZEMASK) \
    || !defined(_IOR) || !defined(MFD_HUGE_2MB)
#error a name is not visible to the preprocessor
#endif
#if defined(__aarch64__) && (!defined(HWCAP2_SVE2) || !defined(HWCAP2_CSSC))
#error a processor feature is not visible to the preprocessor
#endif
_Static_assert(MFD_HUGE_2MB == 21 << 26 && MFD_HUGE_16GB == 34u << 26 && MFD_HUGE_MASK == 63, "");
int main(void) { return _IOC(_IOC_READ, 'x', 3, 8) != _IOR('x', 3, long) || MFD_HUGETLB != 4; }
