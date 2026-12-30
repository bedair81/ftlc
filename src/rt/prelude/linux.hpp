// MIT License, see LICENSE
// Copyright (c) 2026 Rysana, Inc.

//@section-cr sys/fsuid.h
int setfsuid(unsigned uid) { return (int)__builtin_syscall(__FTL_NR_ARCH(122, 151), (long)(int)uid); }
int setfsgid(unsigned gid) { return (int)__builtin_syscall(__FTL_NR_ARCH(123, 152), (long)(int)gid); }

//@section-cr sys/ptrace.h
enum __ptrace_request {
  PTRACE_TRACEME, PTRACE_PEEKTEXT, PTRACE_PEEKDATA, PTRACE_PEEKUSER, PTRACE_POKETEXT, PTRACE_POKEDATA, PTRACE_POKEUSER,
  PTRACE_CONT, PTRACE_KILL, PTRACE_SINGLESTEP, PTRACE_ATTACH = 16, PTRACE_DETACH, PTRACE_SYSCALL = 24,
  PTRACE_SYSEMU = 31, PTRACE_SYSEMU_SINGLESTEP,
#if defined(__x86_64__)
  PTRACE_GETREGS = 12, PTRACE_SETREGS, PTRACE_GETFPREGS, PTRACE_SETFPREGS, PTRACE_GETFPXREGS = 18, PTRACE_SETFPXREGS,
  PTRACE_GET_THREAD_AREA = 25, PTRACE_SET_THREAD_AREA, PTRACE_ARCH_PRCTL = 30, PTRACE_SINGLEBLOCK = 33,
#else
  PTRACE_PEEKMTETAGS, PTRACE_POKEMTETAGS,
#endif
  PTRACE_SETOPTIONS = 0x4200, PTRACE_GETEVENTMSG, PTRACE_GETSIGINFO, PTRACE_SETSIGINFO, PTRACE_GETREGSET,
  PTRACE_SETREGSET, PTRACE_SEIZE, PTRACE_INTERRUPT, PTRACE_LISTEN, PTRACE_PEEKSIGINFO, PTRACE_GETSIGMASK,
  PTRACE_SETSIGMASK, PTRACE_SECCOMP_GET_FILTER, PTRACE_SECCOMP_GET_METADATA, PTRACE_GET_SYSCALL_INFO,
  PTRACE_GET_RSEQ_CONFIGURATION, PTRACE_SET_SYSCALL_USER_DISPATCH_CONFIG, PTRACE_GET_SYSCALL_USER_DISPATCH_CONFIG
};
enum __ptrace_setoptions {
  PTRACE_O_TRACESYSGOOD = 1, PTRACE_O_TRACEFORK = 2, PTRACE_O_TRACEVFORK = 4, PTRACE_O_TRACECLONE = 8,
  PTRACE_O_TRACEEXEC = 16, PTRACE_O_TRACEVFORKDONE = 32, PTRACE_O_TRACEEXIT = 64, PTRACE_O_TRACESECCOMP = 128,
  PTRACE_O_EXITKILL = 0x100000, PTRACE_O_SUSPEND_SECCOMP = 0x200000, PTRACE_O_MASK = 0x3000ff
};
enum __ptrace_eventcodes {
  PTRACE_EVENT_FORK = 1, PTRACE_EVENT_VFORK, PTRACE_EVENT_CLONE, PTRACE_EVENT_EXEC, PTRACE_EVENT_VFORK_DONE,
  PTRACE_EVENT_EXIT, PTRACE_EVENT_SECCOMP, PTRACE_EVENT_STOP = 128
};
enum __ptrace_get_syscall_info_op {
  PTRACE_SYSCALL_INFO_NONE, PTRACE_SYSCALL_INFO_ENTRY, PTRACE_SYSCALL_INFO_EXIT, PTRACE_SYSCALL_INFO_SECCOMP
};
enum __ptrace_peeksiginfo_flags { PTRACE_PEEKSIGINFO_SHARED = 1 };
struct __ptrace_peeksiginfo_args { unsigned long off; unsigned flags; int nr; };
struct __ptrace_seccomp_metadata { unsigned long filter_off, flags; };
struct __ptrace_syscall_info {
  unsigned char op;
  unsigned arch;
  unsigned long instruction_pointer, stack_pointer;
  union {
    struct { unsigned long nr, args[6]; } entry;
    struct { long rval; unsigned char is_error; } exit;
    struct { unsigned long nr, args[6]; unsigned ret_data; } seccomp;
  };
};
struct __ptrace_rseq_configuration { unsigned long rseq_abi_pointer; unsigned rseq_abi_size, signature, flags, pad; };
struct __ptrace_sud_config { unsigned long mode, selector, offset, len; };

//@section-cr sys/ptrace.h
// A section of its own: __FTL_NR_ARCH does not work in a section with an #if.
long ptrace(enum __ptrace_request req, ...) {
  va_list ap;
  va_start(ap, req);
  long pid = va_arg(ap, int), addr = va_arg(ap, long), data = va_arg(ap, long), word;
  va_end(ap);
  int peek = req == PTRACE_PEEKTEXT || req == PTRACE_PEEKDATA || req == PTRACE_PEEKUSER;
  long r = __ftl_sysret(__builtin_syscall(__FTL_NR_ARCH(101, 117), (long)req, pid, addr, peek ? (long)&word : data));
  return peek && r >= 0 ? errno = 0, word : r;
}

//@section-cr linux/stat.h
struct statx_timestamp { __s64 tv_sec; __u32 tv_nsec; __s32 __reserved; };
struct statx {
  __u32 stx_mask, stx_blksize;
  __u64 stx_attributes;
  __u32 stx_nlink, stx_uid, stx_gid;
  __u16 stx_mode, __spare0[1];
  __u64 stx_ino, stx_size, stx_blocks, stx_attributes_mask;
  struct statx_timestamp stx_atime, stx_btime, stx_ctime, stx_mtime;
  __u32 stx_rdev_major, stx_rdev_minor, stx_dev_major, stx_dev_minor;
  __u64 stx_mnt_id;
  __u32 stx_dio_mem_align, stx_dio_offset_align;
  __u64 stx_subvol;
  __u32 stx_atomic_write_unit_min, stx_atomic_write_unit_max, stx_atomic_write_segments_max, stx_dio_read_offset_align;
  __u32 stx_atomic_write_unit_max_opt, __spare2[1];
  __u64 __spare3[8];
};

//@section-cr sys/stat.h
int statx(int dir, const char* path, int flags, unsigned mask, struct statx* st) {
  return (int)__ftl_sysret(__builtin_syscall(__FTL_NR_ARCH(332, 291), dir, (long)path, flags, mask, (long)st));
}

//@section-cr fcntl.h
struct file_handle { unsigned handle_bytes; int handle_type; unsigned char f_handle[0]; };
int name_to_handle_at(int dir, const char* path, struct file_handle* h, int* mount_id, int flags) {
  return (int)__ftl_sysret(__builtin_syscall(__FTL_NR_ARCH(303, 264), dir, (long)path, (long)h, (long)mount_id, flags));
}
int open_by_handle_at(int mount_fd, struct file_handle* h, int flags) {
  return (int)__ftl_sysret(__builtin_syscall(__FTL_NR_ARCH(304, 265), mount_fd, (long)h, flags));
}
int posix_fadvise64(int fd, long off, long len, int advice) { return posix_fadvise(fd, off, len, advice); }
int posix_fallocate64(int fd, long off, long len) { return posix_fallocate(fd, off, len); }
int fallocate64(int fd, int mode, long off, long len) { return fallocate(fd, mode, off, len); }
int creat64(const char* path, unsigned mode) { return creat(path, mode); }
struct flock64 { short l_type, l_whence; long l_start, l_len; int l_pid; };
int fcntl64(int fd, int cmd, ...) {
  va_list ap;
  va_start(ap, cmd);
  long arg = va_arg(ap, long);
  va_end(ap);
  return fcntl(fd, cmd, arg);
}

//@section-cr fcntl.h unistd.h
int lockf64(int fd, int cmd, long len) { return lockf(fd, cmd, len); }

//@section-cr linux/mount.h
enum fsconfig_command {
  FSCONFIG_SET_FLAG, FSCONFIG_SET_STRING, FSCONFIG_SET_BINARY, FSCONFIG_SET_PATH, FSCONFIG_SET_PATH_EMPTY,
  FSCONFIG_SET_FD, FSCONFIG_CMD_CREATE, FSCONFIG_CMD_RECONFIGURE, FSCONFIG_CMD_CREATE_EXCL
};
struct mount_attr { __u64 attr_set, attr_clr, propagation, userns_fd; };
struct mnt_id_req {
  __u32 size;
  union { __u32 mnt_ns_fd, mnt_fd; };
  __u64 mnt_id, param, mnt_ns_id;
};
struct statmount {
  __u32 size, mnt_opts;
  __u64 mask;
  __u32 sb_dev_major, sb_dev_minor;
  __u64 sb_magic;
  __u32 sb_flags, fs_type;
  __u64 mnt_id, mnt_parent_id;
  __u32 mnt_id_old, mnt_parent_id_old;
  __u64 mnt_attr, mnt_propagation, mnt_peer_group, mnt_master, propagate_from;
  __u32 mnt_root, mnt_point;
  __u64 mnt_ns_id;
  __u32 fs_subtype, sb_source, opt_num, opt_array, opt_sec_num, opt_sec_array;
  __u64 supported_mask;
  __u32 mnt_uidmap_num, mnt_uidmap, mnt_gidmap_num, mnt_gidmap;
  __u64 __spare2[43];
  char str[];
};

//@section-cr sys/mount.h
int fsopen(const char* type, unsigned flags) { return (int)__ftl_sysret(__builtin_syscall(430, (long)type, flags)); }
int fsconfig(int fd, unsigned cmd, const char* key, const void* value, int aux) {
  return (int)__ftl_sysret(__builtin_syscall(431, fd, cmd, (long)key, (long)value, aux));
}
int fsmount(int fd, unsigned flags, unsigned attrs) {
  return (int)__ftl_sysret(__builtin_syscall(432, fd, flags, attrs));
}
int fspick(int dir, const char* path, unsigned flags) {
  return (int)__ftl_sysret(__builtin_syscall(433, dir, (long)path, flags));
}
int move_mount(int from_dir, const char* from, int to_dir, const char* to, unsigned flags) {
  return (int)__ftl_sysret(__builtin_syscall(429, from_dir, (long)from, to_dir, (long)to, flags));
}
int open_tree(int dir, const char* path, unsigned flags) {
  return (int)__ftl_sysret(__builtin_syscall(428, dir, (long)path, flags));
}
int mount_setattr(int dir, const char* path, unsigned flags, struct mount_attr* a, unsigned long n) {
  return (int)__ftl_sysret(__builtin_syscall(442, dir, (long)path, flags, (long)a, (long)n));
}

//@section-cr sys/swap.h
int swapon(const char* path, int flags) {
  return (int)__ftl_sysret(__builtin_syscall(__FTL_NR_ARCH(167, 224), (long)path, flags));
}
int swapoff(const char* path) { return (int)__ftl_sysret(__builtin_syscall(__FTL_NR_ARCH(168, 225), (long)path)); }

//@section-cr sys/mman.h
int mlock2(const void* a, unsigned long n, unsigned flags) {
  return (int)__ftl_sysret(__builtin_syscall(__FTL_NR_ARCH(325, 284), (long)a, (long)n, flags));
}
int mlockall(int flags) { return (int)__ftl_sysret(__builtin_syscall(__FTL_NR_ARCH(151, 230), flags)); }
int munlockall(void) { return (int)__ftl_sysret(__builtin_syscall(__FTL_NR_ARCH(152, 231))); }
int pkey_alloc(unsigned flags, unsigned rights) {
  return (int)__ftl_sysret(__builtin_syscall(__FTL_NR_ARCH(330, 289), flags, rights));
}
int pkey_free(int key) { return (int)__ftl_sysret(__builtin_syscall(__FTL_NR_ARCH(331, 290), key)); }
int pkey_mprotect(void* a, unsigned long n, int prot, int key) {
  if (key == -1) return mprotect(a, n, prot);
  return (int)__ftl_sysret(__builtin_syscall(__FTL_NR_ARCH(329, 288), (long)a, (long)n, prot, key));
}
int mseal(void* a, unsigned long n, unsigned long flags) {
  return (int)__ftl_sysret(__builtin_syscall(462, (long)a, (long)n, (long)flags));
}
int remap_file_pages(void* a, unsigned long n, int prot, unsigned long page, int flags) {
  return (int)__ftl_sysret(__builtin_syscall(__FTL_NR_ARCH(216, 234), (long)a, (long)n, prot, (long)page, flags));
}
long process_madvise(int pidfd, const struct iovec* v, unsigned long n, int advice, unsigned flags) {
  return __ftl_sysret(__builtin_syscall(440, pidfd, (long)v, (long)n, advice, flags));
}
int process_mrelease(int pidfd, unsigned flags) { return (int)__ftl_sysret(__builtin_syscall(448, pidfd, flags)); }

//@section-cr sys/uio.h
long process_vm_readv(int pid, const struct iovec* to, unsigned long nto, const struct iovec* from,
                      unsigned long nfrom, unsigned long flags) {
  return __ftl_sysret(__builtin_syscall(__FTL_NR_ARCH(310, 270), pid, (long)to, (long)nto, (long)from, (long)nfrom,
      (long)flags));
}
long process_vm_writev(int pid, const struct iovec* from, unsigned long nfrom, const struct iovec* to,
                       unsigned long nto, unsigned long flags) {
  return __ftl_sysret(__builtin_syscall(__FTL_NR_ARCH(311, 271), pid, (long)from, (long)nfrom, (long)to, (long)nto,
      (long)flags));
}

//@section-cr linux/prctl.h
struct prctl_mm_map {
  __u64 start_code, end_code, start_data, end_data, start_brk, brk, start_stack;
  __u64 arg_start, arg_end, env_start, env_end, *auxv;
  __u32 auxv_size, exe_fd;
};

//@section-cr linux/timex.h sys/timex.h time.h
struct timex {
  unsigned modes;
  long offset, freq, maxerror, esterror;
  int status;
  long constant, precision, tolerance;
  struct timeval time;
  long tick, ppsfreq, jitter;
  int shift;
  long stabil, jitcnt, calcnt, errcnt, stbcnt;
  int tai;
  int : 32, : 32, : 32, : 32, : 32, : 32, : 32, : 32, : 32, : 32, : 32;
};

//@section-cr time.h
int clock_adjtime(int id, struct timex* t) {
  return (int)__ftl_sysret(__builtin_syscall(__FTL_NR_ARCH(305, 266), id, (long)t));
}

//@section-cr sys/timex.h
int adjtimex(struct timex* t) { return (int)__ftl_sysret(__builtin_syscall(__FTL_NR_ARCH(159, 171), (long)t)); }
int ntp_adjtime(struct timex* t) { return adjtimex(t); }
struct ntptimeval {
  struct timeval time;
  long maxerror, esterror, tai, __glibc_reserved1, __glibc_reserved2, __glibc_reserved3, __glibc_reserved4;
};
int ntp_gettime(struct ntptimeval* n) {
  struct timex t;
  t.modes = 0;
  int state = adjtimex(&t);
  if (state < 0) return state;
  memset(n, 0, sizeof *n);
  n->time = t.time, n->maxerror = t.maxerror, n->esterror = t.esterror, n->tai = t.tai;
  return state;
}
int ntp_gettimex(struct ntptimeval* n) { return ntp_gettime(n); }

//@section-cr sys/resource.h
typedef unsigned long rlim64_t;
struct rlimit64 { rlim64_t rlim_cur, rlim_max; };
int prlimit64(int pid, int resource, const struct rlimit64* limit, struct rlimit64* old) {
  return (int)__ftl_sysret(__builtin_syscall(__FTL_NR_prlimit64, pid, resource, (long)limit, (long)old));
}
int getrlimit64(int resource, struct rlimit64* limit) { return prlimit64(0, resource, 0, limit); }
int setrlimit64(int resource, const struct rlimit64* limit) { return prlimit64(0, resource, limit, 0); }

//@section-cr sys/epoll.h
struct epoll_params {
  unsigned busy_poll_usecs;
  unsigned short busy_poll_budget;
  unsigned char prefer_busy_poll, __pad;
};
int epoll_pwait2(int ep, struct epoll_event* evs, int n, const struct timespec* timeout, const sigset_t* mask) {
  return (int)__ftl_sysret(__builtin_syscall(441, ep, (long)evs, n, (long)timeout, (long)mask, 8));
}

//@section-cr linux/msg.h sys/msg.h
struct msgbuf { long mtype; char mtext[1]; };
struct msginfo { int msgpool, msgmap, msgmax, msgmnb, msgmni, msgssz, msgtql; unsigned short msgseg; };

//@section-cr linux/sem.h sys/sem.h
struct seminfo { int semmap, semmni, semmns, semmnu, semmsl, semopm, semume, semusz, semvmx, semaem; };

//@section-cr sys/sem.h
int semtimedop(int id, struct sembuf* ops, unsigned long n, const struct timespec* timeout) {
  return (int)__ftl_sysret(__builtin_syscall(__FTL_NR_ARCH(220, 192), id, (long)ops, (long)n, (long)timeout));
}

//@section-cr linux/shm.h sys/shm.h
struct shm_info { int used_ids; unsigned long shm_tot, shm_rss, shm_swp, swap_attempts, swap_successes; };

//@section-cr linux/shm.h
struct __ftl_kernel_shminfo { int shmmax, shmmin, shmmni, shmseg, shmall; };

//@section-cr sys/shm.h
struct shminfo { unsigned long shmmax, shmmin, shmmni, shmseg, shmall, __unused1, __unused2, __unused3, __unused4; };
