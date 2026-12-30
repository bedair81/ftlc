// MIT License, see LICENSE
// Copyright (c) 2026 Rysana, Inc.

#pragma once

namespace Ftl {

#if defined(FTL_OS_LINUX)
// The macros of a kernel header that listed_header_ints cannot hold: those without parameters, then those with them.
// A library struct that only such a text names must be in the list of Filter::mark() (libimage.cpp) too, unless its
// name starts with __.
static constexpr struct { const char *header, *text, *fn; } kernel_header_macros[] = {
    {"linux/bpf_common.h",
        "",
        "BPF_CLASS(code) ((code) & 0x07)\nBPF_SIZE(code) ((code) & 0x18)\nBPF_MODE(code) ((code) & 0xe0)\n"
        "BPF_OP(code) ((code) & 0xf0)\nBPF_SRC(code) ((code) & 0x08)\n"},
    {"linux/filter.h",
        "",
        "BPF_RVAL(code) ((code) & 0x18)\nBPF_MISCOP(code) ((code) & 0xf8)\n"
        "BPF_STMT(code, k) { (unsigned short)(code), 0, 0, k }\n"
        "BPF_JUMP(code, k, jt, jf) { (unsigned short)(code), jt, jf, k }\n"},
    {"linux/seccomp.h",
        "SECCOMP_IOC_MAGIC '!'\n",
        "SECCOMP_IO(nr) _IO(SECCOMP_IOC_MAGIC, nr)\nSECCOMP_IOR(nr, type) _IOR(SECCOMP_IOC_MAGIC, nr, type)\n"
        "SECCOMP_IOW(nr, type) _IOW(SECCOMP_IOC_MAGIC, nr, type)\n"
        "SECCOMP_IOWR(nr, type) _IOWR(SECCOMP_IOC_MAGIC, nr, type)\n"},
    {"linux/audit.h",
        "__AUDIT_ARCH_64BIT 0x80000000\n__AUDIT_ARCH_LE 0x40000000\n__AUDIT_ARCH_CONVENTION_MASK 0x30000000\n"
        "__AUDIT_ARCH_CONVENTION_MIPS64_N32 0x20000000\n",
        "AUDIT_WORD(nr) ((__u32)((nr) / 32))\nAUDIT_BIT(nr) (1U << ((nr) - AUDIT_WORD(nr) * 32))\n"
        "AUDIT_FEATURE_TO_MASK(x) (1 << ((x) & 31))\n"
        "audit_feature_valid(x) ((x) >= 0 && (x) <= AUDIT_LAST_FEATURE)\n"},
};
#endif

}
