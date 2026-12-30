// MIT License, see LICENSE
// Copyright (c) 2026 Rysana, Inc.

#pragma once

#include "front/lexer.h"

namespace Ftl {

// The headers that a system header reads. With such a row the header shows the names of those headers too, so a gate
// lists only the headers that define a name. These have no row, so a gate with the header that they read must list them
// too:
//   <signal.h> reads <unistd.h> only with _GNU_SOURCE. In C, read() without <unistd.h> would be no error anymore.
//   <sys/auxv.h> reads <elf.h>, which has the names of <link.h> too here
//   <sys/ioctl.h> reads <linux/sockios.h>, which has AF_VSOCK too here
//   <sys/termios.h> reads <termios.h>, which has _POSIX_VDISABLE too here
static constexpr struct { StringView header, includes; } header_reads[] = {
    {"asm/ioctls.h", "linux/ioctl.h"},
    {"asm/termios.h", "asm/ioctls.h"},
    {"link.h", "elf.h"},
    {"linux/input.h", "sys/ioctl.h"},
    {"linux/ioctl.h", "asm/ioctl.h"},
    {"linux/joystick.h", "linux/input.h"},
    {"linux/perf_event.h", "linux/ioctl.h"},
    {"linux/random.h", "linux/ioctl.h"},
    {"linux/termios.h", "asm/termios.h"},
    {"linux/uinput.h", "linux/input.h"},
    {"sys/epoll.h", "sys/ioctl.h"},
    {"sys/ioctl.h", "asm/ioctls.h"},
#if defined(FTL_OS_LINUX)
    // As in the headers of a Linux system.
    {"argp.h", "stdio.h"},
    {"arpa/nameser.h", "sys/param.h"},
    {"asm/msgbuf.h", "asm/ipcbuf.h"},
    {"asm/sembuf.h", "asm/ipcbuf.h"},
    {"asm/shmbuf.h", "asm/ipcbuf.h"},
    {"climits", "limits.h"},
    {"csignal", "signal.h"},
    {"cstdio", "stdio.h"},
    {"ctime", "time.h"},
    {"dirent.h", "linux/limits.h"},
    {"fcntl.h", "linux/falloc.h"},
    {"fts.h", "sys/stat.h"},
    {"ftw.h", "sys/stat.h"},
    {"limits.h", "linux/limits.h"},
    {"linux/aio_abi.h", "linux/fs.h"},
    {"linux/audit.h", "linux/elf-em.h"},
    {"linux/bpf.h", "linux/bpf_common.h"},
    {"linux/errqueue.h", "linux/time_types.h"},
    {"linux/filter.h", "linux/bpf_common.h"},
    {"linux/fs.h", "linux/fscrypt.h linux/ioctl.h linux/limits.h linux/mount.h"},
    {"linux/fscrypt.h", "linux/ioctl.h"},
    {"linux/if_tun.h", "linux/filter.h"},
    {"linux/io_uring.h", "linux/fs.h linux/io_uring/zcrx.h linux/time_types.h"},
    {"linux/ipc.h", "asm/ipcbuf.h"},
    {"linux/msdos_fs.h", "linux/magic.h"},
    {"linux/msg.h", "asm/msgbuf.h linux/ipc.h"},
    {"linux/sem.h", "asm/sembuf.h linux/ipc.h"},
    {"linux/shm.h", "asm/shmbuf.h linux/ipc.h"},
    {"linux/taskstats.h", "linux/time_types.h"},
    {"linux/time.h", "linux/time_types.h"},
    {"linux/usbdevice_fs.h", "linux/magic.h"},
    {"linux/videodev2.h", "linux/ioctl.h linux/v4l2-common.h sys/time.h"},
    {"linux/wireless.h", "linux/if.h"},
    {"malloc.h", "stdio.h"},
    {"mqueue.h", "fcntl.h"},
    {"ndbm.h", "stdio.h time.h"},
    {"pthread.h", "sched.h time.h"},
    {"resolv.h", "stdio.h sys/param.h"},
    {"sound/asound.h", "stdlib.h time.h"},
    {"spawn.h", "sched.h"},
    {"stdio_ext.h", "stdio.h"},
    {"sys/fcntl.h", "fcntl.h"},
    {"sys/file.h", "fcntl.h"},
    {"sys/mount.h", "linux/mount.h sys/ioctl.h"},
    {"sys/mtio.h", "sys/ioctl.h"},
    {"sys/param.h", "linux/limits.h signal.h"},
    {"sys/pidfd.h", "fcntl.h sys/ioctl.h"},
    {"sys/prctl.h", "linux/prctl.h"},
    {"sys/signal.h", "signal.h"},
    {"sys/stat.h", "linux/stat.h"},
    {"sys/timerfd.h", "time.h"},
    {"sys/unistd.h", "unistd.h"},
    {"sys/wait.h", "signal.h"},
    {"threads.h", "time.h"},
    {"wait.h", "sys/wait.h"},
#endif
};

}
