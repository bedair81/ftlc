// The unions of struct ifreq and struct ifconf by name, struct msgbuf and the 64-bit file names.
#include <errno.h>
#include <fcntl.h>
#include <net/if.h>
#include <stddef.h>
#include <stdlib.h>
#include <string.h>
#include <sys/ioctl.h>
#include <sys/ipc.h>
#include <sys/msg.h>
#include <sys/socket.h>
#include <sys/stat.h>
#include <unistd.h>
static_assert(sizeof(ifreq) == 40 && offsetof(ifreq, ifr_ifru) == 16 && offsetof(ifreq, ifr_ifrn) == 0);
static_assert(offsetof(ifreq, ifr_ifru.ifru_ivalue) == 16 && sizeof(ifreq::ifr_ifru) == 24);
static_assert(sizeof(ifconf) == 16 && offsetof(ifconf, ifc_ifcu) == 8);
static_assert(offsetof(msgbuf, mtext) == 8 && sizeof(msgbuf) == 16);

int main() {
    ifreq loopback{};
    strcpy(loopback.ifr_ifrn.ifrn_name, "lo");
    if (strcmp(loopback.ifr_name, "lo") != 0) return 1;
    loopback.ifr_ifru.ifru_ivalue = 41;
    if (loopback.ifr_ifindex != 41 || loopback.ifr_metric != 41) return 2;
    loopback.ifr_flags = 9;
    if (loopback.ifr_ifru.ifru_flags != 9) return 3;
    ifconf list{};
    list.ifc_req = &loopback;
    if (list.ifc_ifcu.ifcu_req != &loopback) return 4;

    char path[] = "/tmp/glibc-names-XXXXXX";
    int fd = mkstemp(path);
    struct stat st;
    if (fd < 0 || unlink(path)) return 5;
    if (posix_fallocate64(fd, 0, 100) || fstat(fd, &st) || st.st_size != 100) return 6;
    if (fallocate64(fd, 0, 100, 60) == 0 && (fstat(fd, &st) || st.st_size != 160)) return 7;
    if (posix_fadvise64(fd, 0, 0, POSIX_FADV_DONTNEED) != 0) return 8;
    if (posix_fadvise64(-1, 0, 0, POSIX_FADV_NORMAL) != EBADF) return 9;
    flock64 lock = {.l_type = F_RDLCK, .l_whence = SEEK_SET, .l_start = 0, .l_len = 0, .l_pid = 0};
    if (fcntl64(fd, F_GETLK64, &lock) || lock.l_type != F_UNLCK || lockf64(fd, F_TEST, 0)) return 11;
    if (creat64("/nonexistent/file", 0600) != -1) return 12;

    int queue = msgget(IPC_PRIVATE, IPC_CREAT | 0600);
    if (queue < 0) return 0;  // A sandbox can refuse it.
    msgbuf out{3, {'x'}}, in{};
    bool good = msgsnd(queue, &out, 1, 0) == 0 && msgrcv(queue, &in, 1, 3, 0) == 1 && in.mtype == 3
        && in.mtext[0] == 'x';
    return msgctl(queue, IPC_RMID, nullptr) != 0 || !good ? 10 : 0;
}
