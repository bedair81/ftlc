// The names, structs and macros of <linux/seccomp.h>, <linux/filter.h>, <linux/bpf_common.h> and <linux/audit.h>.
#include <errno.h>
#include <linux/audit.h>
#include <linux/filter.h>
#include <linux/seccomp.h>
#include <stddef.h>
#include <sys/ioctl.h>
#include <sys/prctl.h>
#include <sys/ptrace.h>
#include <sys/syscall.h>
#include <sys/wait.h>
#include <type_traits>
#include <unistd.h>

#if !defined(SECCOMP_RET_KILL_PROCESS) || !defined(BPF_LD) || !defined(AUDIT_ARCH_X86_64) || !defined(__AUDIT_ARCH_LE) \
    || !defined(EM_X86_64) || !defined(EM_FRV) || !defined(PR_SET_SECCOMP) || !defined(PR_GET_SECCOMP) \
    || !defined(PTRACE_SECCOMP_GET_FILTER)
#error a name is not visible to the preprocessor
#endif
#if !__has_include(<linux/seccomp.h>) || !__has_include(<linux/filter.h>) || !__has_include(<linux/bpf_common.h>) \
    || !__has_include(<linux/audit.h>)
#error a header is not found
#endif
#if SECCOMP_RET_ALLOW != 0x7fff0000 || SECCOMP_RET_KILL_PROCESS != 0x80000000
#error a name has another value in #if
#endif

static_assert(SECCOMP_MODE_DISABLED == 0 && SECCOMP_MODE_STRICT == 1 && SECCOMP_MODE_FILTER == 2);
static_assert(SECCOMP_SET_MODE_STRICT == 0 && SECCOMP_SET_MODE_FILTER == 1 && SECCOMP_GET_ACTION_AVAIL == 2
              && SECCOMP_GET_NOTIF_SIZES == 3);
static_assert(SECCOMP_FILTER_FLAG_TSYNC == 1 && SECCOMP_FILTER_FLAG_LOG == 2 && SECCOMP_FILTER_FLAG_SPEC_ALLOW == 4
              && SECCOMP_FILTER_FLAG_NEW_LISTENER == 8 && SECCOMP_FILTER_FLAG_TSYNC_ESRCH == 16);
static_assert(SECCOMP_RET_KILL_THREAD == 0 && SECCOMP_RET_TRAP == 0x30000 && SECCOMP_RET_ERRNO == 0x50000
              && SECCOMP_RET_USER_NOTIF == 0x7fc00000 && SECCOMP_RET_TRACE == 0x7ff00000
              && SECCOMP_RET_LOG == 0x7ffc0000 && SECCOMP_RET_ACTION_FULL == 0xffff0000 && SECCOMP_RET_DATA == 0xffff);
static_assert(std::is_same_v<decltype(SECCOMP_RET_DATA), unsigned>);
static_assert(SECCOMP_IOCTL_NOTIF_RECV == 0xc0502100 && SECCOMP_IOCTL_NOTIF_SEND == 0xc0182101
              && SECCOMP_IOR(2, __u64) == 0x80082102);
static_assert(sizeof(seccomp_data) == 64 && offsetof(seccomp_data, arch) == 4 && offsetof(seccomp_data, args) == 16);
static_assert(sizeof(seccomp_notif) == 80 && offsetof(seccomp_notif, data) == 16 && sizeof(seccomp_notif_resp) == 24
              && sizeof(seccomp_notif_sizes) == 6 && sizeof(seccomp_notif_addfd) == 24);
static_assert(sizeof(sock_filter) == 8 && offsetof(sock_filter, k) == 4 && sizeof(sock_fprog) == 16
              && offsetof(sock_fprog, filter) == 8);
static_assert(BPF_MAXINSNS == 4096 && BPF_MEMWORDS == 16 && BPF_LD == 0 && BPF_RET == 6 && BPF_MISC == 7 && BPF_W == 0
              && BPF_H == 8 && BPF_B == 16 && BPF_LEN == 0x80 && BPF_MSH == 0xa0 && BPF_XOR == 0xa0 && BPF_MOD == 0x90
              && BPF_JSET == 0x40 && BPF_X == 8 && BPF_A == 16 && BPF_TXA == 0x80);
static_assert(BPF_CLASS(BPF_JMP | BPF_JEQ | BPF_K) == BPF_JMP && BPF_OP(BPF_ALU | BPF_XOR) == BPF_XOR
              && BPF_SIZE(BPF_LD | BPF_H | BPF_ABS) == BPF_H && BPF_MODE(BPF_LD | BPF_H | BPF_ABS) == BPF_ABS
              && BPF_SRC(BPF_ALU | BPF_X) == BPF_X && BPF_RVAL(BPF_RET | BPF_A) == BPF_A
              && BPF_MISCOP(0x87) == BPF_TXA);
static_assert(AUDIT_ARCH_X86_64 == 0xc000003e && AUDIT_ARCH_I386 == 0x40000003 && AUDIT_ARCH_AARCH64 == 0xc00000b7
              && AUDIT_ARCH_ARM == 0x40000028 && AUDIT_SECCOMP == 1326 && AUDIT_FIRST_USER_MSG == 1100);
static_assert(AUDIT_WORD(70) == 2 && AUDIT_BIT(70) == 64 && sizeof(audit_status) == 44);
static_assert(std::is_same_v<decltype(SECCOMP_IOC_MAGIC), char> && SECCOMP_IOC_MAGIC == 33);
static_assert(EM_X86_64 == 62 && EM_CSKY == 252 && EM_S390_OLD == 0xa390);  // <linux/elf-em.h>

int main() {
    pid_t child = fork();
    if (child == 0) {
        long sys_seccomp = SYS_getppid == 110 ? 317 : 277;  // x86-64, AArch64
        sock_filter code[] = {
            BPF_STMT(BPF_LD | BPF_W | BPF_ABS, offsetof(seccomp_data, nr)),
            BPF_JUMP(BPF_JMP | BPF_JEQ | BPF_K, SYS_getppid, 0, 1),
            BPF_STMT(BPF_RET | BPF_K, SECCOMP_RET_ERRNO | (ENOTTY & SECCOMP_RET_DATA)),
            BPF_STMT(BPF_RET | BPF_K, SECCOMP_RET_ALLOW),
        };
        sock_fprog program{sizeof code / sizeof *code, code};
        // An emulator or a sandbox can refuse the filter.
        if (prctl(PR_SET_NO_NEW_PRIVS, 1, 0, 0, 0)
            || syscall(sys_seccomp, SECCOMP_SET_MODE_FILTER, SECCOMP_FILTER_FLAG_TSYNC, &program))
            _exit(0);
        _exit(syscall(SYS_getppid) == -1 && errno == ENOTTY && getpid() > 0 ? 0 : 1);
    }
    int status = -1;
    return waitpid(child, &status, 0) != child || status != 0;
}
