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
    {"linux/futex.h",
        "",
        "FUTEX_OP(op, oparg, cmp, cmparg) ((((op) & 0xf) << 28) | (((cmp) & 0xf) << 24) | (((oparg) & 0xfff) << "
        "12) | ((cmparg) & 0xfff))\n"},
    {"linux/utsname.h",
        "__OLD_UTS_LEN 8\n__NEW_UTS_LEN 64\n",
        ""},
    {"linux/limits.h",
        // Not in listed_header_ints, whose names do not expand in the text and stay visible after #undef.
        "PIPE_BUF 4096\n",
        ""},
    {"linux/fs.h",
        "PROCFS_IOCTL_MAGIC 'f'\n",
        ""},
    {"linux/fscrypt.h",
        "FSCRYPT_KEY_DESC_PREFIX \"fscrypt:\"\nFS_KEY_DESC_PREFIX FSCRYPT_KEY_DESC_PREFIX\n"
        "fscrypt_policy fscrypt_policy_v1\n",
        ""},
    {"sound/asound.h",
        "SNDRV_CTL_NAME_NONE \"\"\nSNDRV_CTL_NAME_PLAYBACK \"Playback \"\nSNDRV_CTL_NAME_CAPTURE \"Capture \"\n"
        "SNDRV_CTL_NAME_IEC958_NONE \"\"\nSNDRV_CTL_NAME_IEC958_SWITCH \"Switch\"\n"
        "SNDRV_CTL_NAME_IEC958_VOLUME \"Volume\"\nSNDRV_CTL_NAME_IEC958_DEFAULT \"Default\"\n"
        "SNDRV_CTL_NAME_IEC958_MASK \"Mask\"\nSNDRV_CTL_NAME_IEC958_CON_MASK \"Con Mask\"\n"
        "SNDRV_CTL_NAME_IEC958_PRO_MASK \"Pro Mask\"\nSNDRV_CTL_NAME_IEC958_PCM_STREAM \"PCM Stream\"\n"
        "__snd_pcm_mmap_status snd_pcm_mmap_status\n__snd_pcm_mmap_control snd_pcm_mmap_control\n"
        "__snd_pcm_sync_ptr snd_pcm_sync_ptr\n__snd_timespec timespec\n"
        "__SNDRV_PCM_IOCTL_SYNC_PTR _IOWR('A', 0x23, struct __snd_pcm_sync_ptr)\n"
        "__SNDRV_PCM_IOCTL_SYNC_PTR64 _IOWR('A', 0x23, struct __snd_pcm_sync_ptr64)\n",
        "SNDRV_PROTOCOL_VERSION(major, minor, subminor) (((major) << 16) | ((minor) << 8) | (subminor))\n"
        "SNDRV_PROTOCOL_MAJOR(version) (((version) >> 16) & 0xffff)\n"
        "SNDRV_PROTOCOL_MINOR(version) (((version) >> 8) & 0xff)\n"
        "SNDRV_PROTOCOL_MICRO(version) ((version) & 0xff)\n"
        "SNDRV_PROTOCOL_INCOMPATIBLE(kversion, uversion) (((kversion) >> 8 & 0xffffff) != ((uversion) >> 8 & "
        "0xffffff))\n"
        "SNDRV_CTL_NAME_IEC958(expl, direction, what) \"IEC958 \" expl SNDRV_CTL_NAME_##direction "
        "SNDRV_CTL_NAME_IEC958_##what\n"},
};
#endif

}
