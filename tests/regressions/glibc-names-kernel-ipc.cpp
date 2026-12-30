// <linux/timex.h> and the kernel's System V headers have the structs of the calls, but leave the names of the functions
// free. The kernel's shminfo has int members.
#include <linux/msg.h>
#include <linux/sem.h>
#include <linux/shm.h>
#include <linux/timex.h>
// Some of the kernel's names are missing, so #ifdef does not see the others either.
#ifdef ADJ_SETOFFSET
static __kernel_timex now;
#endif
#ifdef SEM_INFO
static semun argument;
#endif
#if defined(MSG_INFO) || defined(SHM_HUGETLB)
static int limits = MSGMNI + SHMMNI;
#endif
static_assert(sizeof(timex) == 208 && sizeof(shminfo) == 20 && sizeof(shm_info) == 48 && sizeof(seminfo) == 40);
static_assert(sizeof(msginfo) == 32);
static int clock_adjtime(const timex& t) { return t.modes; }
static int semtimedop(const seminfo& s) { return s.semmni; }
int main() {
    timex t = {};
    t.modes = 1;
    return clock_adjtime(t) != 1 || semtimedop({0, 2}) != 2;
}
