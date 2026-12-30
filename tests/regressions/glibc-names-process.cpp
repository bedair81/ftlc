// getcpu, tgkill, setres*id, setfs*id, execveat, acct, vhangup and ptrace, and the fields of siginfo_t.
#include <errno.h>
#include <fcntl.h>
#include <sched.h>
#include <signal.h>
#include <stddef.h>
#include <sys/fsuid.h>
#include <sys/ptrace.h>
#include <sys/wait.h>
#include <unistd.h>
#if !defined(SIGPOLL) || !defined(BUS_MCEERR_AR) || !defined(PTRACE_SEIZE) || !defined(PT_ATTACH)
#error a name is not visible to the preprocessor
#endif
static_assert(SIGPOLL == SIGIO && SYS_USER_DISPATCH == 2 && BUS_MCEERR_AR == 4 && CLONE_NEWTIME == 0x80);
static_assert(SCHED_ATTR_SIZE_VER0 == 48 && SCHED_ATTR_SIZE_VER1 == 56);
static_assert(PTRACE_TRACEME == 0 && PTRACE_PEEKTEXT == 1 && PTRACE_POKEDATA == 5 && PTRACE_CONT == 7);
static_assert(PTRACE_ATTACH == 16 && PTRACE_DETACH == 17 && PTRACE_SYSCALL == 24 && PTRACE_SETOPTIONS == 0x4200);
static_assert(PTRACE_GETEVENTMSG == 0x4201 && PTRACE_SETSIGINFO == 0x4203 && PTRACE_SEIZE == 0x4206);
static_assert(PTRACE_GET_SYSCALL_INFO == 0x420e && PTRACE_O_EXITKILL == 1 << 20 && PTRACE_EVENT_STOP == 128);
static_assert(sizeof(__ptrace_syscall_info) == 88 && offsetof(__ptrace_syscall_info, seccomp.ret_data) == 80);
static_assert(sizeof(siginfo_t) == 128 && offsetof(siginfo_t, si_addr) == 16 && offsetof(siginfo_t, si_addr_lsb) == 24);
static_assert(offsetof(siginfo_t, si_call_addr) == 16 && offsetof(siginfo_t, si_syscall) == 24);
static_assert(offsetof(siginfo_t, si_arch) == 28 && offsetof(siginfo_t, si_upper) == 40);
#if defined(__x86_64__)
static_assert(PTRACE_GETREGS == 12);
#else
static_assert(PTRACE_PEEKMTETAGS == 33);
#endif
volatile sig_atomic_t seen;
void on_signal(int sig, siginfo_t* info, void*) {
    seen = info->si_pid == getpid() && info->si_code == SI_TKILL ? sig : -1;
}
int wait_for(pid_t pid) {
    int status = 0;
    while (waitpid(pid, &status, 0) < 0 && errno == EINTR) {}
    return status;
}
int main() {
    unsigned cpu = ~0u, node = ~0u;
    if (getcpu(&cpu, &node) || cpu == ~0u || node == ~0u || getcpu(nullptr, nullptr)) return 1;
    struct sigaction a = {};
    a.sa_flags = SA_SIGINFO, a.sa_sigaction = on_signal;
    if (sigaction(SIGPOLL, &a, nullptr) || tgkill(getpid(), gettid(), SIGPOLL) || seen != SIGIO) return 2;
    errno = 0;
    if (tgkill(getpid(), gettid(), 1000) != -1 || errno != EINVAL) return 3;
    if (setresuid(-1, geteuid(), -1) || setresgid(-1, getegid(), -1)) return 4;
    if (setfsuid(geteuid()) != int(geteuid()) || setfsgid(getegid()) != int(getegid())) return 5;
    errno = 0;
    if (acct("/nonexistent/file") != -1 || !errno) return 6;
    pid_t pid = fork();
    if (!pid) {
        setsid();
        if (vhangup() && errno != EPERM) _exit(9);
        char* args[] = {const_cast<char*>("sh"), const_cast<char*>("-c"), const_cast<char*>("exit 7"), nullptr};
        char* env[] = {nullptr};
        int fd = open("/bin/sh", O_PATH);
        execveat(AT_FDCWD, "/nonexistent/file", args, env, 0);
        if (errno != ENOENT) _exit(8);
        execveat(fd, "", args, env, AT_EMPTY_PATH);
        _exit(errno == ENOSYS ? 7 : 9);
    }
    int status = wait_for(pid);
    if (!WIFEXITED(status) || WEXITSTATUS(status) != 7) return 7;
    static long word = 0x1122334455667788;
    errno = 0;
    if (ptrace(PTRACE_PEEKDATA, 0x7ffffff0, &word, nullptr) != -1 || !errno) return 8;
    pid = fork();
    if (!pid) {
        word = -1;
        if (ptrace(PTRACE_TRACEME, 0, nullptr, nullptr)) _exit(errno == EPERM || errno == ENOSYS ? 3 : 4);
        raise(SIGSTOP);
        _exit(word == 42 ? 5 : 6);
    }
    status = wait_for(pid);
    if (WIFEXITED(status)) return WEXITSTATUS(status) == 3 ? 0 : 9;
    errno = 5;
    if (ptrace(PTRACE_PEEKDATA, pid, &word, nullptr) != -1 || errno != 0) return 10;
    if (ptrace(PTRACE_POKEDATA, pid, &word, 42L) || ptrace(PTRACE_PEEKTEXT, pid, &word, 0) != 42) return 11;
    siginfo_t info;
    if (ptrace(PTRACE_GETSIGINFO, pid, nullptr, &info) || info.si_signo != SIGSTOP) return 12;
    if (ptrace(PTRACE_CONT, pid, nullptr, 0L)) return 13;
    status = wait_for(pid);
    return !WIFEXITED(status) || WEXITSTATUS(status) != 5;
}
