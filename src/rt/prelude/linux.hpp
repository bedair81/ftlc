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

//@section-cr linux/prctl.h
struct prctl_mm_map {
  __u64 start_code, end_code, start_data, end_data, start_brk, brk, start_stack;
  __u64 arg_start, arg_end, env_start, env_end, *auxv;
  __u32 auxv_size, exe_fd;
};
