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
    {"linux/wireless.h",
        "",
        "IW_IOCTL_IDX(cmd) ((cmd) - 0x8B00)\nIW_IS_SET(cmd) (!((cmd) & 0x1))\nIW_IS_GET(cmd) ((cmd) & 0x1)\n"
        "IW_EVENT_IDX(cmd) ((cmd) - 0x8C00)\n"
        "IW_EVENT_CAPA_BASE(cmd) ((cmd) >= 0x8BE0 ? (cmd) - 0x8BE0 + 0x60 : (cmd) - 0x8B00)\n"
        "IW_EVENT_CAPA_INDEX(cmd) (IW_EVENT_CAPA_BASE(cmd) >> 5)\n"
        "IW_EVENT_CAPA_MASK(cmd) (1 << (IW_EVENT_CAPA_BASE(cmd) & 0x1F))\n"
        "IW_EVENT_CAPA_SET(event_capa, cmd) (event_capa[IW_EVENT_CAPA_INDEX(cmd)] |= IW_EVENT_CAPA_MASK(cmd))\n"
        "IW_EVENT_CAPA_SET_KERNEL(event_capa) {event_capa[0] |= IW_EVENT_CAPA_K_0; event_capa[1] |= "
        "IW_EVENT_CAPA_K_1; }\nIW_HANDLER(id, func) [IW_IOCTL_IDX(id)] = func\n"},
    {"linux/msdos_fs.h",
        "MSDOS_DOT \".          \"\nMSDOS_DOTDOT \"..         \"\n",
        // The program itself defines le16_to_cpu and the like, as with the kernel's own header.
        "IS_FREE(n) (!*(n) || *(n) == 0xe5)\nCF_LE_W(v) le16_to_cpu(v)\nCF_LE_L(v) le32_to_cpu(v)\n"
        "CT_LE_W(v) cpu_to_le16(v)\nCT_LE_L(v) cpu_to_le32(v)\n"
        "IS_FSINFO(x) (le32_to_cpu((x)->signature1) == FAT_FSINFO_SIG1 && le32_to_cpu((x)->signature2) == "
        "FAT_FSINFO_SIG2)\n"},
    {"linux/blktrace_api.h",
        // The program itself defines u64, as with the kernel's own header.
        "BLK_TA_QUEUE (__BLK_TA_QUEUE | BLK_TC_ACT(BLK_TC_QUEUE))\n"
        "BLK_TA_BACKMERGE (__BLK_TA_BACKMERGE | BLK_TC_ACT(BLK_TC_QUEUE))\n"
        "BLK_TA_FRONTMERGE (__BLK_TA_FRONTMERGE | BLK_TC_ACT(BLK_TC_QUEUE))\n"
        "BLK_TA_GETRQ (__BLK_TA_GETRQ | BLK_TC_ACT(BLK_TC_QUEUE))\n"
        "BLK_TA_SLEEPRQ (__BLK_TA_SLEEPRQ | BLK_TC_ACT(BLK_TC_QUEUE))\n"
        "BLK_TA_REQUEUE (__BLK_TA_REQUEUE | BLK_TC_ACT(BLK_TC_REQUEUE))\n"
        "BLK_TA_ISSUE (__BLK_TA_ISSUE | BLK_TC_ACT(BLK_TC_ISSUE))\n"
        "BLK_TA_COMPLETE (__BLK_TA_COMPLETE | BLK_TC_ACT(BLK_TC_COMPLETE))\n"
        "BLK_TA_PLUG (__BLK_TA_PLUG | BLK_TC_ACT(BLK_TC_QUEUE))\n"
        "BLK_TA_UNPLUG_IO (__BLK_TA_UNPLUG_IO | BLK_TC_ACT(BLK_TC_QUEUE))\n"
        "BLK_TA_UNPLUG_TIMER (__BLK_TA_UNPLUG_TIMER | BLK_TC_ACT(BLK_TC_QUEUE))\n"
        "BLK_TA_INSERT (__BLK_TA_INSERT | BLK_TC_ACT(BLK_TC_QUEUE))\n"
        "BLK_TA_REMAP (__BLK_TA_REMAP | BLK_TC_ACT(BLK_TC_QUEUE))\n"
        "BLK_TA_ABORT (__BLK_TA_ABORT | BLK_TC_ACT(BLK_TC_QUEUE))\n"
        "BLK_TA_SPLIT (__BLK_TA_SPLIT)\nBLK_TA_BOUNCE (__BLK_TA_BOUNCE)\n"
        "BLK_TA_DRV_DATA (__BLK_TA_DRV_DATA | BLK_TC_ACT(BLK_TC_DRV_DATA))\n"
        "BLK_TA_ZONE_APPEND (__BLK_TA_COMPLETE | BLK_TC_ACT(BLK_TC_ZONE_APPEND))\n"
        "BLK_TA_ZONE_PLUG (__BLK_TA_ZONE_PLUG | BLK_TC_ACT(BLK_TC_QUEUE))\n"
        "BLK_TA_ZONE_UNPLUG (__BLK_TA_ZONE_UNPLUG | BLK_TC_ACT(BLK_TC_QUEUE))\n"
        "BLK_TN_PROCESS (__BLK_TN_PROCESS | BLK_TC_ACT(BLK_TC_NOTIFY))\n"
        "BLK_TN_TIMESTAMP (__BLK_TN_TIMESTAMP | BLK_TC_ACT(BLK_TC_NOTIFY))\n"
        "BLK_TN_MESSAGE (__BLK_TN_MESSAGE | BLK_TC_ACT(BLK_TC_NOTIFY))\n",
        "BLK_TC_ACT(act) ((u64)(act) << BLK_TC_SHIFT)\n"},
    {"linux/videodev2.h",
        "V4L2_TUNER_ADC V4L2_TUNER_SDR\nV4L2_COLORSPACE_ADOBERGB V4L2_COLORSPACE_OPRGB\n"
        "V4L2_XFER_FUNC_ADOBERGB V4L2_XFER_FUNC_OPRGB\n"
        "V4L2_MPEG_VBI_IVTV_MAGIC0 \"itv0\"\nV4L2_MPEG_VBI_IVTV_MAGIC1 \"ITV0\"\n",
        "v4l2_fourcc(a, b, c, d) ((__u32)(a) | ((__u32)(b) << 8) | ((__u32)(c) << 16) | ((__u32)(d) << 24))\n"
        "v4l2_fourcc_be(a, b, c, d) (v4l2_fourcc(a, b, c, d) | (1U << 31))\n"
        "V4L2_FIELD_IS_INTERLACED(f) ((f) == V4L2_FIELD_INTERLACED || (f) == V4L2_FIELD_INTERLACED_TB || (f) == "
        "V4L2_FIELD_INTERLACED_BT)\n"
        "V4L2_FIELD_IS_SEQUENTIAL(f) ((f) == V4L2_FIELD_SEQ_TB || (f) == V4L2_FIELD_SEQ_BT)\n"
        "V4L2_FIELD_HAS_BOTH(f) (V4L2_FIELD_IS_INTERLACED(f) || V4L2_FIELD_IS_SEQUENTIAL(f))\n"
        "V4L2_FIELD_HAS_TOP(f) ((f) == V4L2_FIELD_TOP || V4L2_FIELD_HAS_BOTH(f))\n"
        "V4L2_FIELD_HAS_BOTTOM(f) ((f) == V4L2_FIELD_BOTTOM || V4L2_FIELD_HAS_BOTH(f))\n"
        "V4L2_FIELD_HAS_T_OR_B(f) ((f) == V4L2_FIELD_BOTTOM || (f) == V4L2_FIELD_TOP || (f) == "
        "V4L2_FIELD_ALTERNATE)\n"
        "V4L2_TYPE_IS_MULTIPLANAR(type) ((type) == V4L2_BUF_TYPE_VIDEO_CAPTURE_MPLANE || (type) == "
        "V4L2_BUF_TYPE_VIDEO_OUTPUT_MPLANE)\n"
        "V4L2_TYPE_IS_OUTPUT(type) ((type) == V4L2_BUF_TYPE_VIDEO_OUTPUT || (type) == "
        "V4L2_BUF_TYPE_VIDEO_OUTPUT_MPLANE || (type) == V4L2_BUF_TYPE_VIDEO_OUTPUT_OVERLAY || (type) == "
        "V4L2_BUF_TYPE_VBI_OUTPUT || (type) == V4L2_BUF_TYPE_SLICED_VBI_OUTPUT || (type) == "
        "V4L2_BUF_TYPE_SDR_OUTPUT || (type) == V4L2_BUF_TYPE_META_OUTPUT)\n"
        "V4L2_TYPE_IS_VALID(type) ((type) >= V4L2_BUF_TYPE_VIDEO_CAPTURE && (type) <= "
        "V4L2_BUF_TYPE_META_OUTPUT)\n"
        "V4L2_TYPE_IS_CAPTURE(type) (V4L2_TYPE_IS_VALID(type) && !V4L2_TYPE_IS_OUTPUT(type))\n"
        "V4L2_MAP_COLORSPACE_DEFAULT(sd, hd) ((sd) ? V4L2_COLORSPACE_SMPTE170M : (hd) ? V4L2_COLORSPACE_REC709 "
        ": V4L2_COLORSPACE_SRGB)\n"
        "V4L2_MAP_XFER_FUNC_DEFAULT(c) ((c) == V4L2_COLORSPACE_OPRGB ? V4L2_XFER_FUNC_OPRGB : (c) == "
        "V4L2_COLORSPACE_SMPTE240M ? V4L2_XFER_FUNC_SMPTE240M : (c) == V4L2_COLORSPACE_DCI_P3 ? "
        "V4L2_XFER_FUNC_DCI_P3 : (c) == V4L2_COLORSPACE_RAW ? V4L2_XFER_FUNC_NONE : (c) == V4L2_COLORSPACE_SRGB "
        "|| (c) == V4L2_COLORSPACE_JPEG ? V4L2_XFER_FUNC_SRGB : V4L2_XFER_FUNC_709)\n"
        "V4L2_MAP_YCBCR_ENC_DEFAULT(c) ((c) == V4L2_COLORSPACE_REC709 || (c) == V4L2_COLORSPACE_DCI_P3 ? "
        "V4L2_YCBCR_ENC_709 : (c) == V4L2_COLORSPACE_BT2020 ? V4L2_YCBCR_ENC_BT2020 : (c) == "
        "V4L2_COLORSPACE_SMPTE240M ? V4L2_YCBCR_ENC_SMPTE240M : V4L2_YCBCR_ENC_601)\n"
        "V4L2_MAP_QUANTIZATION_DEFAULT(rgb, c, enc) ((rgb) || (c) == V4L2_COLORSPACE_JPEG ? "
        "V4L2_QUANTIZATION_FULL_RANGE : V4L2_QUANTIZATION_LIM_RANGE)\n"
        "V4L2_DV_BT_BLANKING_WIDTH(bt) ((bt)->hfrontporch + (bt)->hsync + (bt)->hbackporch)\n"
        "V4L2_DV_BT_FRAME_WIDTH(bt) ((bt)->width + V4L2_DV_BT_BLANKING_WIDTH(bt))\n"
        "V4L2_DV_BT_BLANKING_HEIGHT(bt) ((bt)->vfrontporch + (bt)->vsync + (bt)->vbackporch + ((bt)->interlaced "
        "? (bt)->il_vfrontporch + (bt)->il_vsync + (bt)->il_vbackporch : 0))\n"
        "V4L2_DV_BT_FRAME_HEIGHT(bt) ((bt)->height + V4L2_DV_BT_BLANKING_HEIGHT(bt))\n"},
};
#endif

}
