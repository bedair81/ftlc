// Names that a glibc header and a kernel header define are visible after glibc's. header-lists.cpp has the other half.
#include <elf.h>
#include <linux/sched.h>
#include <sched.h>
#include <sys/uio.h>
#include <unistd.h>
#if !defined(RWF_NOSIGNAL) || !defined(CLONE_NEWTIME) || !defined(SEEK_HOLE)
#error a name is not visible
#endif
#if defined(BLOCK_SIZE)
#error a name is visible without its header
#endif
static_assert(EM_386 == 3 && EM_X86_64 == 62 && RWF_APPEND == 0x10 && SEEK_HOLE == 4);
// The library lacks struct sched_attr, so #ifdef does not see the name that programs test for.
#ifndef SCHED_DEADLINE
struct sched_attr {
    unsigned size;
};
#endif
int main() { return sched_attr{SCHED_FLAG_KEEP_ALL}.size - 0x18; }
