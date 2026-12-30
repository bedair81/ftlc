// MIT License, see LICENSE
// Copyright (c) 2026 Rysana, Inc.

#pragma once

#include "front/lexer.h"

namespace Ftl {

// Integer names that need their header, as gated_header_ints. An entry that starts with a space is a list of headers,
// which define the names after it up to the next list.
static constexpr HeaderInt listed_header_ints[] = {
    {" linux/elf-em.h ", 0}, {"EM_386", 3}, {"EM_68K", 4}, {"EM_AARCH64", 0xB7}, {"EM_ALPHA", 0x9026},
    {"EM_ARM", 0x28}, {"EM_BPF", 0xF7}, {"EM_IA_64", 0x32}, {"EM_LOONGARCH", 0x102}, {"EM_M32", 1}, {"EM_MIPS", 8},
    {"EM_NONE", 0}, {"EM_PARISC", 0xF}, {"EM_PPC", 0x14}, {"EM_PPC64", 0x15}, {"EM_RISCV", 0xF3}, {"EM_S390", 0x16},
    {"EM_SH", 0x2A}, {"EM_SPARC", 2}, {"EM_SPARCV9", 0x2B}, {"EM_X86_64", 0x3E},
#if defined(FTL_OS_LINUX)
    {" linux/fs.h sys/mount.h ", 0}, {"BLOCK_SIZE", 0x400}, {"BLOCK_SIZE_BITS", 0xA},
    {" linux/sched.h sched.h ", 0}, {"CLONE_DETACHED", 0x400000}, {"CLONE_NEWTIME", 0x80}, {"CSIGNAL", 0xFF},
    {"SCHED_EXT", 7}, {"SCHED_NORMAL", 0}, {"SCHED_RESET_ON_FORK", 0x40000000},
    // Values that #ifdef does not see, because the library lacks struct sched_attr, and a program that finds no
    // SCHED_DEADLINE often declares the struct itself.
    {" (no header) ", 0}, {"SCHED_DEADLINE", 6}, {"SCHED_FLAG_DL_OVERRUN", 4}, {"SCHED_FLAG_KEEP_ALL", 0x18},
    {"SCHED_FLAG_KEEP_PARAMS", 0x10}, {"SCHED_FLAG_KEEP_POLICY", 8}, {"SCHED_FLAG_RECLAIM", 2},
    {"SCHED_FLAG_RESET_ON_FORK", 1}, {"SCHED_FLAG_UTIL_CLAMP", 0x60}, {"SCHED_FLAG_UTIL_CLAMP_MAX", 0x40},
    {"SCHED_FLAG_UTIL_CLAMP_MIN", 0x20}, {"SCHED_GETATTR_FLAG_DL_DYNAMIC", 1},
    {" linux/fs.h sys/uio.h ", 0}, {"RWF_APPEND", 0x10}, {"RWF_ATOMIC", 0x40}, {"RWF_DONTCACHE", 0x80},
    {"RWF_DSYNC", 2}, {"RWF_HIPRI", 1}, {"RWF_NOAPPEND", 0x20}, {"RWF_NOSIGNAL", 0x100}, {"RWF_NOWAIT", 8},
    {"RWF_SYNC", 4},
    {" linux/fs.h signal.h stdio.h unistd.h ", 0}, {"SEEK_DATA", 3}, {"SEEK_HOLE", 4},
    {" fcntl.h linux/fs.h ", 0}, {"SYNC_FILE_RANGE_WRITE_AND_WAIT", 7},
#endif
};

}
