// Names that a header has because it reads another one: <signal.h>, <stdio.h>, <time.h>, <sys/stat.h> and <fcntl.h>.
// TIOCSER_TEMT is <termios.h>'s own.
#include <csignal>
#include <cstdio>
#include <ftw.h>
#include <mqueue.h>
#include <sys/timerfd.h>
#include <termios.h>
#if !defined(BUS_MCEERR_AR) || !defined(SEEK_HOLE) || !defined(ADJ_TAI) || !defined(MOD_CLKA) || !defined(TIOCSER_TEMT)
#error a name is not visible to the preprocessor
#endif
#if defined(TIME_ERROR) || defined(TIOCGPTN) || defined(IOC_IN)
#error a name is visible without its header
#endif
static_assert(BUS_MCEERR_AR == 4 && SEEK_HOLE == 4 && ADJ_TAI == 0x80 && STA_NANO == 0x2000 && TIOCSER_TEMT == 1);
static_assert(sizeof(struct statx) == 256 && sizeof(file_handle) == 8 && sizeof(timex) == 208);
int main() {
    timex t = {};
    return clock_adjtime(CLOCK_REALTIME, &t) < 0 || posix_fadvise64(-1, 0, 0, 0) == 0;
}
