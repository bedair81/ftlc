// A program that does not include the headers keeps these names for itself.
#include <errno.h>
#include <stdio.h>
#if defined(SHT_INIT_ARRAY) || defined(TIOCGPTN) || defined(PR_SET_MM) || defined(MADV_COLD) || defined(SHM_EXEC) \
        || defined(SIGPOLL) || defined(MS_LAZYTIME) || defined(PTRACE_SEIZE) || defined(STATX_ALL) || defined(ADJ_TAI)
#error a name is visible without its header
#endif
struct timex { char tick; };
struct statx { char size; };
struct mount_attr { short a; };
typedef struct { int fd; } file_handle;
typedef char msglen_t;
enum { msg_cbytes = 1, SHMLBA = 2 };
enum { PTRACE_ATTACH = 3, SHT_INIT_ARRAY = 5, SHM_EXEC, FSCONFIG_SET_FLAG = 9 };
static int mount(struct timex* t) { return t->tick; }
static int umount(int a, int b) { return a + b; }
double getcpu(double load) { return load / 2; }
int statx(struct statx* s) { return s->size; }
const char* ptrace(void) { return "ptrace"; }
static int preadv64v2(msglen_t n) { return n; }
int main(void) {
    if (sizeof(msglen_t) != 1 || preadv64v2(1) != msg_cbytes || SHMLBA != 2) return 4;
    int tgkill = 1, acct = 2, vhangup = tgkill + acct;
    struct timex t = {4};
    struct statx s = {5};
    file_handle h = {6};
    if (sizeof(struct timex) != 1 || sizeof(struct mount_attr) != 2 || vhangup != 3) return 1;
    if (mount(&t) != 4 || umount(h.fd, 1) != 7 || getcpu(3) != 1.5 || statx(&s) != 5 || ptrace()[1] != 't') return 2;
    return PTRACE_ATTACH != 3 || SHT_INIT_ARRAY != 5 || SHM_EXEC != 6 || FSCONFIG_SET_FLAG != 9;
}
