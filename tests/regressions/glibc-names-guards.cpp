// The library lacks a struct, a function or macros that belong to these names, so they work as values, but #ifdef does
// not see them. A program that declares those itself in that case still compiles.
#include <asm/termbits.h>
#include <elf.h>
#include <linux/ethtool.h>
#include <linux/if_bridge.h>
#include <linux/if_ppp.h>
#include <linux/if_slip.h>
#include <linux/ptrace.h>
#include <linux/serial.h>
#include <linux/time_types.h>
#include <linux/tiocl.h>
#include <sched.h>
#include <sys/ioctl.h>
#include <sys/mman.h>
#include <sys/prctl.h>
#include <sys/ptrace.h>
#include <sys/rseq.h>
#ifndef SHF_COMPRESSED
struct Elf64_Chdr {
    Elf64_Word ch_type, ch_reserved;
    Elf64_Xword ch_size, ch_addralign;
};
#endif
#ifndef SHT_RELR
typedef Elf64_Xword Elf64_Relr;
#endif
#ifndef DT_SYMINFO
struct Elf64_Syminfo {
    Elf64_Half si_boundto, si_flags;
};
#endif
static_assert(sizeof(Elf64_Chdr) == 24 && sizeof(Elf64_Relr) == 8 && sizeof(Elf64_Syminfo) == 4);
static_assert(SHF_COMPRESSED == 0x800 && SHT_RELR == 19);
#ifdef TCGETS2
static termios2 speed;
#endif
#if defined(TIOCGSERIAL) || defined(TIOCGRS485)
static serial_struct serial;
#endif
#ifdef TIOCLINUX
static int shift = TIOCL_GETSHIFTSTATE;
#endif
#if defined(SIOCGIFBR) || defined(SIOCBRADDIF)
static __bridge_info bridge;
#endif
#ifdef N_PPP
static int unit = PPPIOCGUNIT;
#endif
#ifdef N_SLIP
static int mode = SL_MODE_SLIP;
#endif
#ifdef SIOCGSTAMPNS_NEW
static __kernel_timespec stamp;
#endif
#ifdef SIOCETHTOOL
static ethtool_value value;
#endif
static_assert(TCGETS2 == 0x802C542A && TIOCGSERIAL == 0x541E && SIOCETHTOOL == 0x8946);
#ifndef PR_SET_SECCOMP
struct sock_filter {
    unsigned short code;
};
#endif
#if defined(PR_RSEQ_SLICE_EXTENSION) || defined(PR_RSEQ_SLICE_EXTENSION_SET)
static struct rseq area;
#endif
#ifndef PR_SET_SECUREBITS
#define SECBIT_NOROOT 1
#endif
static_assert(sizeof(sock_filter) == 2 && SECBIT_NOROOT == 1 && PR_SET_SECCOMP == 22 && PR_SET_SECUREBITS == 28);
#ifdef PTRACE_GET_SYSCALL_INFO
static ptrace_syscall_info info;
#endif
#if defined(PTRACE_PEEKSIGINFO) || defined(PTRACE_SECCOMP_GET_METADATA)
static ptrace_peeksiginfo_args which;
static seccomp_metadata metadata;
#endif
#ifdef PT_ARCH_PRCTL
static int request = ARCH_GET_FS;
#endif
#if !defined(PTRACE_GETREGSET) && !defined(PT_GETREGS)
struct user_regs_struct {
    unsigned long pc;
};
#endif
static_assert(sizeof(user_regs_struct) == 8 && PTRACE_GETREGSET == 0x4204);
#ifndef SCHED_ATTR_SIZE_VER0
struct sched_attr {
    unsigned size;
};
#endif
static_assert(sched_attr{SCHED_ATTR_SIZE_VER0}.size == 48);
#ifndef PKEY_DISABLE_ACCESS
static int pkey_set(int, unsigned) { return 0; }
#endif
static_assert(PKEY_DISABLE_ACCESS == 1);
int main() { return pkey_set(0, 0); }
