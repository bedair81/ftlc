// Names that a kernel header and a glibc header define are visible after the kernel's.
// header-lists-glibc.cpp has the other half.
#include <linux/elf-em.h>
#include <linux/fs.h>
#include <linux/sched.h>
#if !defined(RWF_APPEND) || !defined(SYNC_FILE_RANGE_WRITE_AND_WAIT) || !defined(BLOCK_SIZE) || !defined(SEEK_DATA)
#error a name of <linux/fs.h> is not visible
#endif
#if !defined(EM_X86_64) || !defined(EM_RISCV) || !defined(SCHED_RESET_ON_FORK) || !defined(CLONE_NEWTIME)
#error a name of <linux/elf-em.h> or <linux/sched.h> is not visible
#endif
#if defined(IFF_UP) || defined(ABS_X) || defined(SO_PASSCRED)
#error a name is visible without its header
#endif
static_assert(RWF_APPEND == 0x10 && SYNC_FILE_RANGE_WRITE_AND_WAIT == 7 && BLOCK_SIZE == 1024 && SEEK_DATA == 3);
static_assert(EM_386 == 3 && EM_X86_64 == 62 && EM_AARCH64 == 183 && SCHED_RESET_ON_FORK == 0x40000000);
int main() {
    switch (int machine = 62; machine) {
        case EM_X86_64: return 0;
        case EM_386: case EM_AARCH64: return 1;
    }
    return 2;
}
