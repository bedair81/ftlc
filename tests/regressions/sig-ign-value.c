// SIG_DFL, SIG_IGN and SIG_ERR have the values that the kernel and other programs use,
// so they can be read from raw data.
#include <signal.h>
#include <stdint.h>
#include <string.h>
#include <sys/syscall.h>
#include <unistd.h>

struct kernel_action {
    uintptr_t handler;
    unsigned long flags, restorer, mask;
};
static volatile int called;
static void handler(int sig) { called = sig; }
static void info_handler(int sig, siginfo_t* info, void* context) {
    called = info->si_signo == sig && context ? -sig : 0;
}

int main(void) {
    if ((uintptr_t)SIG_DFL != 0 || (uintptr_t)SIG_IGN != 1 || (uintptr_t)SIG_ERR != UINTPTR_MAX) return 1;

    uintptr_t raw = 1;
    void (*h)(int);
    memcpy(&h, &raw, sizeof h);
    if (h != SIG_IGN || h == SIG_DFL || h == handler) return 2;

    // Ignored through the library, seen by the kernel, and the other way round.
    struct kernel_action k;
    if (signal(SIGUSR1, SIG_IGN) != SIG_DFL || raise(SIGUSR1)) return 3;
    if (syscall(SYS_rt_sigaction, SIGUSR1, NULL, &k, 8) || k.handler != 1) return 4;
    memset(&k, 0, sizeof k);
    k.handler = (uintptr_t)SIG_IGN;
    if (syscall(SYS_rt_sigaction, SIGUSR2, &k, NULL, 8) || raise(SIGUSR2)) return 5;

    struct sigaction now;
    if (sigaction(SIGUSR1, NULL, &now) || now.sa_handler != SIG_IGN) return 6;
    if (signal(SIGUSR1, handler) != SIG_IGN || raise(SIGUSR1) || called != SIGUSR1) return 7;
    if (signal(SIGUSR1, SIG_DFL) != handler) return 8;

    // A handler that takes a siginfo_t is not mistaken for SIG_IGN.
    struct sigaction info = {.sa_sigaction = info_handler, .sa_flags = SA_SIGINFO};
    if (sigaction(SIGUSR1, &info, &now) || now.sa_handler != SIG_DFL || raise(SIGUSR1) || called != -SIGUSR1) return 9;
    now.sa_handler = SIG_IGN, now.sa_flags = SA_SIGINFO, called = 0;
    if (sigaction(SIGUSR1, &now, &info) || info.sa_sigaction != info_handler || raise(SIGUSR1) || called) return 10;
    if (sigaction(SIGUSR1, NULL, &now) || now.sa_handler != SIG_IGN) return 11;
    return signal(-1, handler) != SIG_ERR ? 12 : 0;
}
