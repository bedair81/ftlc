// <linux/kcmp.h> and the kernel's System V structs, which <linux/sem.h>, <linux/shm.h> and <linux/msg.h> read.
#include <fcntl.h>
#include <linux/kcmp.h>
#include <linux/msg.h>
#include <linux/sem.h>
#include <linux/shm.h>
#include <stddef.h>
#include <sys/syscall.h>
#include <unistd.h>

#if !__has_include(<linux/kcmp.h>) || !__has_include(<asm/sembuf.h>) || !__has_include(<asm/ipcbuf.h>)
#error a header is not found
#endif

static_assert(KCMP_FILE == 0 && KCMP_EPOLL_TFD == 7 && sizeof(kcmp_epoll_slot) == 12);
static_assert(sizeof(ipc64_perm) == 48 && offsetof(ipc64_perm, mode) == 20 && offsetof(ipc64_perm, seq) == 24);
static_assert(sizeof(shmid64_ds) == 112 && offsetof(shmid64_ds, shm_nattch) == 88 && sizeof(msqid64_ds) == 120
              && offsetof(msqid64_ds, msg_qnum) == 80 && sizeof(shminfo64) == 72);
#if defined(__x86_64__)
static_assert(sizeof(semid64_ds) == 104 && offsetof(semid64_ds, sem_ctime) == 64
              && offsetof(semid64_ds, sem_nsems) == 80);
#else
static_assert(sizeof(semid64_ds) == 88 && offsetof(semid64_ds, sem_ctime) == 56
              && offsetof(semid64_ds, sem_nsems) == 64);
#endif

int main() {
    int a = open("/dev/null", O_RDONLY), b = dup(a);
    // kcmp is 312 on x86-64 and 272 on AArch64.
    long same = syscall(SYS_uname == 63 ? 312 : 272, getpid(), getpid(), KCMP_FILE, a, b);
    return same > 0;
}
