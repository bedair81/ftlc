// The options of <sys/prctl.h> and its struct prctl_mm_map.
#include <errno.h>
#include <stddef.h>
#include <sys/prctl.h>
#ifndef _BITUL
#define _BITUL(x) (1UL << (x))  // The kernel header uses it without a definition.
#endif
#ifndef PR_SET_SYSCALL_USER_DISPATCH
#error a name is not visible to the preprocessor
#endif
static_assert(PR_GET_SECCOMP == 21 && PR_SET_SECCOMP == 22 && PR_CAPBSET_READ == 23 && PR_CAPBSET_DROP == 24);
static_assert(PR_SET_SECUREBITS == 28 && PR_SET_MM == 35 && PR_SET_MM_MAP == 14 && PR_GET_MDWE == 66);
static_assert(PR_GET_AUXV == 0x41555856 && PR_GET_SHADOW_STACK_STATUS == 74 && PR_LOCK_SHADOW_STACK_STATUS == 76);
static_assert(PR_SHADOW_STACK_ENABLE == 1 && PR_SET_SYSCALL_USER_DISPATCH == 59 && PR_SYS_DISPATCH_OFF == 0);
static_assert(PR_SYS_DISPATCH_EXCLUSIVE_ON == 1 && PR_SYS_DISPATCH_INCLUSIVE_ON == 2);
static_assert(SYSCALL_DISPATCH_FILTER_ALLOW == 0 && SYSCALL_DISPATCH_FILTER_BLOCK == 1);
static_assert(PR_CFI_ENABLE == 1 && PR_CFI_DISABLE == 2 && PR_CFI_LOCK == 4);
static_assert(sizeof(prctl_mm_map) == 104 && offsetof(prctl_mm_map, brk) == 40 && offsetof(prctl_mm_map, auxv) == 88);
static_assert(offsetof(struct prctl_mm_map, exe_fd) == 100);
int main() {
    if (prctl(PR_CAPBSET_READ, 0) < 0 || (prctl(PR_GET_SECCOMP) < 0 && errno != EINVAL)) return 1;
    unsigned size = 0;
    prctl(PR_SET_MM, PR_SET_MM_MAP_SIZE, &size, 0, 0);
    return size != 0 && size != sizeof(prctl_mm_map);
}
