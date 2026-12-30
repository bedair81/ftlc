// The Linux names of the System V headers, <sys/timex.h>, <time.h>, <sys/uio.h>, <sys/epoll.h> and <sys/resource.h>.
#include <errno.h>
#include <signal.h>
#include <stddef.h>
#include <string.h>
#include <sys/epoll.h>
#include <sys/ipc.h>
#include <sys/msg.h>
#include <sys/resource.h>
#include <sys/sem.h>
#include <sys/shm.h>
#include <sys/timex.h>
#include <sys/uio.h>
#include <time.h>
#include <unistd.h>
#if !defined(SHM_EXEC) || !defined(SEM_STAT_ANY) || !defined(MSG_INFO) || !defined(ADJ_TAI) || !defined(RWF_APPEND)
#error a name is not visible to the preprocessor
#endif
static_assert(SHM_EXEC == 0100000 && SHM_STAT == 13 && SHM_INFO == 14 && SHM_STAT_ANY == 15);
static_assert(SEM_STAT == 18 && SEM_INFO == 19 && SEM_STAT_ANY == 20);
static_assert(MSG_STAT == 11 && MSG_INFO == 12 && MSG_STAT_ANY == 13 && MSG_COPY == 040000);
static_assert(sizeof(shminfo) == 72 && sizeof(shm_info) == 48 && offsetof(shm_info, shm_tot) == 8);
static_assert(sizeof(seminfo) == 40 && sizeof(msginfo) == 32 && offsetof(msginfo, msgseg) == 28);
static_assert(ADJ_TAI == 0x80 && ADJ_SETOFFSET == 0x100 && STA_NANO == 0x2000 && TIME_ERROR == 5);
static_assert(sizeof(timex) == 208 && offsetof(timex, status) == 40 && offsetof(timex, time) == 72);
static_assert(offsetof(timex, shift) == 112 && offsetof(timex, tai) == 160);
static_assert(sizeof(epoll_params) == 8 && EPIOCGPARAMS == 0x80088a02 && RWF_APPEND == 0x10);
static_assert(sizeof(rlimit64) == 16 && RLIM64_INFINITY == ~0ull);
static_assert(sizeof(msgqnum_t) == 8 && sizeof(msglen_t) == 8 && sizeof(shmatt_t) == 8);
struct Clock {
    operator timex() const { return {.modes = 0, .tick = 7}; }
};
int main() {
    timex t = Clock();
    if (t.tick != 7 || t.tai) return 1;
    t = {};
    if (adjtimex(&t) < 0 || t.tick <= 0) return 2;
    if (clock_adjtime(CLOCK_REALTIME, &t) < 0 || ntp_adjtime(&t) < 0 || clock_adjtime(-1, &t) != -1) return 3;
    ntptimeval now = {}, exact = {};
    if (ntp_gettime(&now) < 0 || ntp_gettimex(&exact) < 0 || now.time.tv_sec < 1000000000) return 18;
    if (exact.time.tv_sec - now.time.tv_sec > 60 || exact.maxerror < 0) return 19;
    timespec ts = {1, 0};
    errno = 0;
    if (clock_settime(CLOCK_MONOTONIC, &ts) != -1 || (errno != EINVAL && errno != EPERM)) return 4;
    char from[] = "hello", to[6] = {};
    iovec a = {from, 6}, b = {to, 6};
    ssize_t n = process_vm_readv(getpid(), &b, 1, &a, 1, 0);
    if (n == 6 ? strcmp(to, "hello") : errno != EPERM && errno != ENOSYS) return 5;
    from[0] = 'j';
    n = process_vm_writev(getpid(), &a, 1, &b, 1, 0);
    if (n == 6 ? strcmp(to, "jello") : errno != EPERM && errno != ENOSYS) return 6;
    int ep = epoll_create1(0), p[2];
    epoll_event event = {.events = EPOLLIN, .data = {.u64 = 0x123456789abc}}, got = {};
    sigset_t none;
    sigemptyset(&none);
    ts = {0, 1000};
    if (pipe(p) || epoll_ctl(ep, EPOLL_CTL_ADD, p[0], &event)) return 7;
    n = epoll_pwait2(ep, &got, 1, &ts, &none);
    if (n < 0 ? errno != ENOSYS : n) return 8;
    if (write(p[1], "x", 1) != 1 || (n == 0 && epoll_pwait2(ep, &got, 1, nullptr, nullptr) != 1)) return 9;
    if (n == 0 && got.data.u64 != 0x123456789abc) return 10;
    rlimit64 l = {}, same = {};
    if (prlimit64(0, RLIMIT_NOFILE, nullptr, &l) || !l.rlim_cur || prlimit64(0, RLIMIT_NOFILE, &l, &same)) return 11;
    rlim64_t soft = l.rlim_cur;
    if (getrlimit64(RLIMIT_NOFILE, &l) || l.rlim_cur != soft || setrlimit64(RLIMIT_NOFILE, &l)) return 20;
    if (same.rlim_cur != l.rlim_cur || same.rlim_max != l.rlim_max) return 12;
    int sem = semget(IPC_PRIVATE, 1, 0600);
    if (sem >= 0) {
        sembuf down = {0, -1, 0}, up = {0, 1, 0};
        if (semtimedop(sem, &up, 1, nullptr) || semtimedop(sem, &down, 1, &ts)) return 13;
        if (semtimedop(sem, &down, 1, &ts) != -1 || errno != EAGAIN) return 14;
        seminfo info = {};
        union { int val; semid_ds* buf; seminfo* info; } arg = {.info = &info};
        if (semctl(0, 0, SEM_INFO, arg) < 0 || !info.semmsl || semctl(sem, 0, IPC_RMID)) return 15;
    }
    msqid_ds queue = {};
    if (queue.msg_cbytes || SHMLBA != getpagesize() || sizeof SHMLBA != 4) return 21;
    if (preadv64v2(-1, &a, 1, 0, 0) != -1 || errno != EBADF || pwritev64v2(-1, &a, 1, 0, 0) != -1) return 22;
    shminfo limits = {};
    shm_info used = {};
    if (shmctl(0, IPC_INFO, reinterpret_cast<shmid_ds*>(&limits)) >= 0 && !limits.shmmni) return 16;
    if (shmctl(0, SHM_INFO, reinterpret_cast<shmid_ds*>(&used)) < 0 && errno != ENOSYS) return 17;
    msginfo queues = {};
    return msgctl(0, IPC_INFO, reinterpret_cast<msqid_ds*>(&queues)) >= 0 && !queues.msgmnb;
}
