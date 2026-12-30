// MIT License, see LICENSE
// Copyright (c) 2026 Rysana, Inc.

//@section-cr linux/seccomp.h
struct seccomp_data { int nr; __u32 arch; __u64 instruction_pointer, args[6]; };
struct seccomp_notif_sizes { __u16 seccomp_notif, seccomp_notif_resp, seccomp_data; };
struct seccomp_notif { __u64 id; __u32 pid, flags; struct seccomp_data data; };
struct seccomp_notif_resp { __u64 id; __s64 val; __s32 error; __u32 flags; };
struct seccomp_notif_addfd { __u64 id; __u32 flags, srcfd, newfd, newfd_flags; };

//@section-cr linux/filter.h
struct sock_filter { __u16 code; __u8 jt, jf; __u32 k; };
struct sock_fprog { unsigned short len; struct sock_filter* filter; };

//@section-cr linux/audit.h
enum {
  Audit_equal, Audit_not_equal, Audit_bitmask, Audit_bittest, Audit_lt, Audit_gt, Audit_le, Audit_ge, Audit_bad
};
enum audit_nlgrps { AUDIT_NLGRP_NONE, AUDIT_NLGRP_READLOG, __AUDIT_NLGRP_MAX };
struct audit_status {
  __u32 mask, enabled, failure, pid, rate_limit, backlog_limit, lost, backlog;
  union { __u32 version, feature_bitmap; };
  __u32 backlog_wait_time, backlog_wait_time_actual;
};
struct audit_features { __u32 vers, mask, features, lock; };
struct audit_tty_status { __u32 enabled, log_passwd; };
struct audit_rule_data {
  __u32 flags, action, field_count, mask[64], fields[64], values[64], fieldflags[64], buflen;
  char buf[];
};

//@section-cr linux/time_types.h
struct __kernel_timespec { __kernel_time64_t tv_sec; long long tv_nsec; };
struct __kernel_itimerspec { struct __kernel_timespec it_interval, it_value; };
struct __kernel_old_timeval { __kernel_long_t tv_sec, tv_usec; };
struct __kernel_old_timespec { __kernel_old_time_t tv_sec; __kernel_long_t tv_nsec; };
struct __kernel_old_itimerval { struct __kernel_old_timeval it_interval, it_value; };
struct __kernel_sock_timeval { __s64 tv_sec, tv_usec; };

//@section-cr linux/io_uring/zcrx.h
struct io_uring_zcrx_rqe { __u64 off; __u32 len, __pad; };
struct io_uring_zcrx_cqe { __u64 off, __pad; };
struct io_uring_zcrx_offsets { __u32 head, tail, rqes, __resv2; __u64 __resv[2]; };
enum io_uring_zcrx_area_flags { IORING_ZCRX_AREA_DMABUF = 1 };
struct io_uring_zcrx_area_reg { __u64 addr, len, rq_area_token; __u32 flags, dmabuf_fd; __u64 __resv2[2]; };
enum zcrx_reg_flags { ZCRX_REG_IMPORT = 1, ZCRX_REG_NODEV };
enum zcrx_features { ZCRX_FEATURE_RX_PAGE_SIZE = 1, ZCRX_FEATURE_EVENT };
enum zcrx_event_type { ZCRX_EVENT_ALLOC_FAIL, ZCRX_EVENT_COPY, __ZCRX_EVENT_TYPE_LAST };
enum zcrx_event_desc_flags { ZCRX_EVENT_DESC_FLAG_STATS = 1 };
struct zcrx_stats { __u64 copy_count, copy_bytes; };
struct zcrx_event_desc { __u64 user_data; __u32 type_mask, flags; __u64 stats_offset, __resv2[9]; };
struct io_uring_zcrx_ifq_reg {
  __u32 if_idx, if_rxq, rq_entries, flags;
  __u64 area_ptr, region_ptr;
  struct io_uring_zcrx_offsets offsets;
  __u32 zcrx_id, rx_buf_len;
  __u64 event_desc, __resv[2];
};
enum zcrx_ctrl_op {
  ZCRX_CTRL_FLUSH_RQ, ZCRX_CTRL_EXPORT, ZCRX_CTRL_ARM_EVENT, ZCRX_CTRL_ADD_AREA, __ZCRX_CTRL_LAST
};
struct zcrx_ctrl_flush_rq { __u64 __resv[6]; };
struct zcrx_ctrl_export { __u32 zcrx_fd, __resv1[11]; };
struct zcrx_ctrl_arm_event { __u32 event_type, __resv[11]; };
struct zcrx_ctrl_add_area { __u64 area_ptr, __resv[5]; };
struct zcrx_ctrl {
  __u32 zcrx_id, op;
  __u64 __resv[2];
  union {
    struct zcrx_ctrl_export zc_export;
    struct zcrx_ctrl_flush_rq zc_flush;
    struct zcrx_ctrl_arm_event zc_arm_event;
    struct zcrx_ctrl_add_area zc_area;
  };
};

//@section-cr linux/io_uring.h
struct io_uring_sqe {
  __u8 opcode, flags;
  __u16 ioprio;
  __s32 fd;
  union { __u64 off, addr2; struct { __u32 cmd_op, __pad1; }; };
  union { __u64 addr, splice_off_in; struct { __u32 level, optname; }; };
  __u32 len;
  union {
    __u32 rw_flags, fsync_flags;
    __u16 poll_events;
    __u32 poll32_events, sync_range_flags, msg_flags, timeout_flags, accept_flags, cancel_flags, open_flags;
    __u32 statx_flags, fadvise_advice, splice_flags, rename_flags, unlink_flags, hardlink_flags, xattr_flags;
    __u32 msg_ring_flags, uring_cmd_flags, waitid_flags, futex_flags, install_fd_flags, nop_flags, pipe_flags;
  };
  __u64 user_data;
  union { __ftl_packed __u16 buf_index, buf_group; };
  __u16 personality;
  union {
    __s32 splice_fd_in;
    __u32 file_index, zcrx_ifq_idx, optlen;
    struct { __u16 addr_len, __pad3[1]; };
    struct { __u8 write_stream, __pad4[3]; };
  };
  union {
    struct { __u64 addr3, __pad2[1]; };
    struct { __u64 attr_ptr, attr_type_mask; };
    __u64 optval;
    __u8 cmd[0];
  };
};
struct io_uring_attr_pi { __u16 flags, app_tag; __u32 len; __u64 addr, seed, rsvd; };
enum io_uring_sqe_flags_bit {
  IOSQE_FIXED_FILE_BIT, IOSQE_IO_DRAIN_BIT, IOSQE_IO_LINK_BIT, IOSQE_IO_HARDLINK_BIT, IOSQE_ASYNC_BIT,
  IOSQE_BUFFER_SELECT_BIT, IOSQE_CQE_SKIP_SUCCESS_BIT
};
enum io_uring_op {
  IORING_OP_NOP, IORING_OP_READV, IORING_OP_WRITEV, IORING_OP_FSYNC, IORING_OP_READ_FIXED, IORING_OP_WRITE_FIXED,
  IORING_OP_POLL_ADD, IORING_OP_POLL_REMOVE, IORING_OP_SYNC_FILE_RANGE, IORING_OP_SENDMSG, IORING_OP_RECVMSG,
  IORING_OP_TIMEOUT, IORING_OP_TIMEOUT_REMOVE, IORING_OP_ACCEPT, IORING_OP_ASYNC_CANCEL, IORING_OP_LINK_TIMEOUT,
  IORING_OP_CONNECT, IORING_OP_FALLOCATE, IORING_OP_OPENAT, IORING_OP_CLOSE, IORING_OP_FILES_UPDATE, IORING_OP_STATX,
  IORING_OP_READ, IORING_OP_WRITE, IORING_OP_FADVISE, IORING_OP_MADVISE, IORING_OP_SEND, IORING_OP_RECV,
  IORING_OP_OPENAT2, IORING_OP_EPOLL_CTL, IORING_OP_SPLICE, IORING_OP_PROVIDE_BUFFERS, IORING_OP_REMOVE_BUFFERS,
  IORING_OP_TEE, IORING_OP_SHUTDOWN, IORING_OP_RENAMEAT, IORING_OP_UNLINKAT, IORING_OP_MKDIRAT, IORING_OP_SYMLINKAT,
  IORING_OP_LINKAT, IORING_OP_MSG_RING, IORING_OP_FSETXATTR, IORING_OP_SETXATTR, IORING_OP_FGETXATTR,
  IORING_OP_GETXATTR, IORING_OP_SOCKET, IORING_OP_URING_CMD, IORING_OP_SEND_ZC, IORING_OP_SENDMSG_ZC,
  IORING_OP_READ_MULTISHOT, IORING_OP_WAITID, IORING_OP_FUTEX_WAIT, IORING_OP_FUTEX_WAKE, IORING_OP_FUTEX_WAITV,
  IORING_OP_FIXED_FD_INSTALL, IORING_OP_FTRUNCATE, IORING_OP_BIND, IORING_OP_LISTEN, IORING_OP_RECV_ZC,
  IORING_OP_EPOLL_WAIT, IORING_OP_READV_FIXED, IORING_OP_WRITEV_FIXED, IORING_OP_PIPE, IORING_OP_NOP128,
  IORING_OP_URING_CMD128, IORING_OP_LAST
};
enum io_uring_msg_ring_flags { IORING_MSG_DATA, IORING_MSG_SEND_FD };
struct io_uring_cqe { __u64 user_data; __s32 res; __u32 flags; __u64 big_cqe[]; };
struct io_sqring_offsets {
  __u32 head, tail, ring_mask, ring_entries, flags, dropped, array, resv1;
  __u64 user_addr;
};
struct io_cqring_offsets {
  __u32 head, tail, ring_mask, ring_entries, overflow, cqes, flags, resv1;
  __u64 user_addr;
};
struct io_uring_params {
  __u32 sq_entries, cq_entries, flags, sq_thread_cpu, sq_thread_idle, features, wq_fd, resv[3];
  struct io_sqring_offsets sq_off;
  struct io_cqring_offsets cq_off;
};
enum io_uring_register_op {
  IORING_REGISTER_BUFFERS, IORING_UNREGISTER_BUFFERS, IORING_REGISTER_FILES, IORING_UNREGISTER_FILES,
  IORING_REGISTER_EVENTFD, IORING_UNREGISTER_EVENTFD, IORING_REGISTER_FILES_UPDATE, IORING_REGISTER_EVENTFD_ASYNC,
  IORING_REGISTER_PROBE, IORING_REGISTER_PERSONALITY, IORING_UNREGISTER_PERSONALITY, IORING_REGISTER_RESTRICTIONS,
  IORING_REGISTER_ENABLE_RINGS, IORING_REGISTER_FILES2, IORING_REGISTER_FILES_UPDATE2, IORING_REGISTER_BUFFERS2,
  IORING_REGISTER_BUFFERS_UPDATE, IORING_REGISTER_IOWQ_AFF, IORING_UNREGISTER_IOWQ_AFF,
  IORING_REGISTER_IOWQ_MAX_WORKERS, IORING_REGISTER_RING_FDS, IORING_UNREGISTER_RING_FDS, IORING_REGISTER_PBUF_RING,
  IORING_UNREGISTER_PBUF_RING, IORING_REGISTER_SYNC_CANCEL, IORING_REGISTER_FILE_ALLOC_RANGE,
  IORING_REGISTER_PBUF_STATUS, IORING_REGISTER_NAPI, IORING_UNREGISTER_NAPI, IORING_REGISTER_CLOCK,
  IORING_REGISTER_CLONE_BUFFERS, IORING_REGISTER_SEND_MSG_RING, IORING_REGISTER_ZCRX_IFQ,
  IORING_REGISTER_RESIZE_RINGS, IORING_REGISTER_MEM_REGION, IORING_REGISTER_QUERY, IORING_REGISTER_ZCRX_CTRL,
  IORING_REGISTER_BPF_FILTER, IORING_REGISTER_LAST, IORING_REGISTER_USE_REGISTERED_RING = 0x80000000
};
enum io_wq_type { IO_WQ_BOUND, IO_WQ_UNBOUND };
struct io_uring_files_update { __u32 offset, resv; __aligned_u64 fds; };
enum { IORING_MEM_REGION_TYPE_USER = 1 };
struct io_uring_region_desc { __u64 user_addr, size; __u32 flags, id; __u64 mmap_offset, __resv[4]; };
enum { IORING_MEM_REGION_REG_WAIT_ARG = 1 };
struct io_uring_mem_region_reg { __u64 region_uptr, flags, __resv[2]; };
struct io_uring_rsrc_register { __u32 nr, flags; __u64 resv2; __aligned_u64 data, tags; };
struct io_uring_rsrc_update { __u32 offset, resv; __aligned_u64 data; };
struct io_uring_rsrc_update2 { __u32 offset, flags; __aligned_u64 data, tags; __u32 nr, resv2; };
enum io_uring_rsrc_reg_flags { IORING_RSRC_UPDATE_EXTENDED = 2 };
enum io_uring_regbuf_type {
  IO_REGBUF_TYPE_EMPTY, IO_REGBUF_TYPE_UADDR, IO_REGBUF_TYPE_DMABUF, __IO_REGBUF_TYPE_MAX
};
struct io_uring_regbuf_desc {
  __u32 type, flags;
  __u64 size, uaddr;
  __s32 dmabuf_fd, target_fd;
  __u64 __resv[6];
};
struct io_uring_probe_op { __u8 op, resv; __u16 flags; __u32 resv2; };
struct io_uring_probe { __u8 last_op, ops_len; __u16 resv; __u32 resv2[3]; struct io_uring_probe_op ops[]; };
struct io_uring_restriction {
  __u16 opcode;
  union { __u8 register_op, sqe_op, sqe_flags; };
  __u8 resv;
  __u32 resv2[3];
};
struct io_uring_task_restriction {
  __u16 flags, nr_res;
  __u32 resv[3];
  struct io_uring_restriction restrictions[0];
};
struct io_uring_clock_register { __u32 clockid, __resv[3]; };
enum { IORING_REGISTER_SRC_REGISTERED = 1, IORING_REGISTER_DST_REPLACE };
struct io_uring_clone_buffers { __u32 src_fd, flags, src_off, dst_off, nr, pad[3]; };
struct io_uring_buf { __u64 addr; __u32 len; __u16 bid, resv; };
struct io_uring_buf_ring {
  union { struct { __u64 resv1; __u32 resv2; __u16 resv3, tail; }; struct io_uring_buf bufs[0]; };
};
enum io_uring_register_pbuf_ring_flags { IOU_PBUF_RING_MMAP = 1, IOU_PBUF_RING_INC };
struct io_uring_buf_reg { __u64 ring_addr; __u32 ring_entries; __u16 bgid, flags; __u32 min_left, resv[5]; };
struct io_uring_buf_status { __u32 buf_group, head, resv[8]; };
enum io_uring_napi_op {
  IO_URING_NAPI_REGISTER_OP, IO_URING_NAPI_STATIC_ADD_ID, IO_URING_NAPI_STATIC_DEL_ID
};
enum io_uring_napi_tracking_strategy {
  IO_URING_NAPI_TRACKING_DYNAMIC, IO_URING_NAPI_TRACKING_STATIC, IO_URING_NAPI_TRACKING_INACTIVE = 255
};
struct io_uring_napi { __u32 busy_poll_to; __u8 prefer_busy_poll, opcode, pad[2]; __u32 op_param, resv; };
enum io_uring_register_restriction_op {
  IORING_RESTRICTION_REGISTER_OP, IORING_RESTRICTION_SQE_OP, IORING_RESTRICTION_SQE_FLAGS_ALLOWED,
  IORING_RESTRICTION_SQE_FLAGS_REQUIRED, IORING_RESTRICTION_LAST
};
enum { IORING_REG_WAIT_TS = 1 };
struct io_uring_reg_wait {
  struct __kernel_timespec ts;
  __u32 min_wait_usec, flags;
  __u64 sigmask;
  __u32 sigmask_sz, pad[3];
  __u64 pad2[2];
};
struct io_uring_getevents_arg { __u64 sigmask; __u32 sigmask_sz, min_wait_usec; __u64 ts; };
struct io_uring_sync_cancel_reg {
  __u64 addr;
  __s32 fd;
  __u32 flags;
  struct __kernel_timespec timeout;
  __u8 opcode, pad[7];
  __u64 pad2[3];
};
struct io_uring_file_index_range { __u32 off, len; __u64 resv; };
struct io_uring_recvmsg_out { __u32 namelen, controllen, payloadlen, flags; };
enum io_uring_socket_op {
  SOCKET_URING_OP_SIOCINQ, SOCKET_URING_OP_SIOCOUTQ, SOCKET_URING_OP_GETSOCKOPT, SOCKET_URING_OP_SETSOCKOPT,
  SOCKET_URING_OP_TX_TIMESTAMP, SOCKET_URING_OP_GETSOCKNAME
};
struct io_timespec { __u64 tv_sec, tv_nsec; };

//@section-cr linux/userfaultfd.h
struct uffd_msg {
  __ftl_packed __u8 event, reserved1;
  __u16 reserved2;
  __u32 reserved3;
  union {
    struct { __u64 flags, address; union { __u32 ptid; } feat; } pagefault;
    struct { __u32 ufd; } fork;
    struct { __u64 from, to, len; } remap;
    struct { __u64 start, end; } remove;
    struct { __u64 reserved1, reserved2, reserved3; } reserved;
  } arg;
};
struct uffdio_api { __u64 api, features, ioctls; };
struct uffdio_range { __u64 start, len; };
struct uffdio_register { struct uffdio_range range; __u64 mode, ioctls; };
struct uffdio_copy { __u64 dst, src, len, mode; __s64 copy; };
struct uffdio_zeropage { struct uffdio_range range; __u64 mode; __s64 zeropage; };
struct uffdio_writeprotect { struct uffdio_range range; __u64 mode; };
struct uffdio_continue { struct uffdio_range range; __u64 mode; __s64 mapped; };
struct uffdio_poison { struct uffdio_range range; __u64 mode; __s64 updated; };
struct uffdio_rwprotect { struct uffdio_range range; __u64 mode; };
struct uffdio_move { __u64 dst, src, len, mode; __s64 move; };
struct uffdio_set_mode { __u64 enable, disable; };

//@section-cr linux/sched.h
struct clone_args {
  __aligned_u64 flags, pidfd, child_tid, parent_tid, exit_signal, stack, stack_size, tls, set_tid, set_tid_size;
  __aligned_u64 cgroup;
};

//@section-cr linux/futex.h
struct futex_waitv { __u64 val, uaddr; __u32 flags, __reserved; };
struct robust_list { struct robust_list* next; };
struct robust_list_head { struct robust_list list; long futex_offset; struct robust_list* list_op_pending; };

//@section-cr linux/utsname.h
struct oldold_utsname { char sysname[9], nodename[9], release[9], version[9], machine[9]; };
struct old_utsname { char sysname[65], nodename[65], release[65], version[65], machine[65]; };
struct new_utsname {
  char sysname[65], nodename[65], release[65], version[65], machine[65], domainname[65];
};

//@section-cr linux/fs.h
enum procfs_ino { PROCFS_ROOT_INO = 1 };
struct file_clone_range { __s64 src_fd; __u64 src_offset, src_length, dest_offset; };
struct fstrim_range { __u64 start, len, minlen; };
struct fsuuid2 { __u8 len, uuid[16]; };
struct fs_sysfs_path { __u8 len, name[128]; };
struct logical_block_metadata_cap {
  __u32 lbmd_flags;
  __u16 lbmd_interval;
  __u8 lbmd_size, lbmd_opaque_size, lbmd_opaque_offset, lbmd_pi_size, lbmd_pi_offset, lbmd_guard_tag_type;
  __u8 lbmd_app_tag_size, lbmd_ref_tag_size, lbmd_storage_tag_size, pad;
};
struct file_dedupe_range_info {
  __s64 dest_fd;
  __u64 dest_offset, bytes_deduped;
  __s32 status;
  __u32 reserved;
};
struct file_dedupe_range {
  __u64 src_offset, src_length;
  __u16 dest_count, reserved1;
  __u32 reserved2;
  struct file_dedupe_range_info info[];
};
struct files_stat_struct { unsigned long nr_files, nr_free_files, max_files; };
struct inodes_stat_t { long nr_inodes, nr_unused, dummy[5]; };
struct fsxattr {
  __u32 fsx_xflags, fsx_extsize, fsx_nextents, fsx_projid, fsx_cowextsize;
  unsigned char fsx_pad[8];
};
struct file_attr { __u64 fa_xflags; __u32 fa_extsize, fa_nextents, fa_projid, fa_cowextsize; };
typedef int __kernel_rwf_t;
struct page_region { __u64 start, end, categories; };
struct pm_scan_arg {
  __u64 size, flags, start, end, walk_end, vec, vec_len, max_pages, category_inverted, category_mask;
  __u64 category_anyof_mask, return_mask;
};
enum procmap_query_flags {
  PROCMAP_QUERY_VMA_READABLE = 1, PROCMAP_QUERY_VMA_WRITABLE, PROCMAP_QUERY_VMA_EXECUTABLE = 4,
  PROCMAP_QUERY_VMA_SHARED = 8, PROCMAP_QUERY_COVERING_OR_NEXT_VMA = 16, PROCMAP_QUERY_FILE_BACKED_VMA = 32
};
struct procmap_query {
  __u64 size, query_flags, query_addr, vma_start, vma_end, vma_flags, vma_page_size, vma_offset, inode;
  __u32 dev_major, dev_minor, vma_name_size, build_id_size;
  __u64 vma_name_addr, build_id_addr;
};

//@section-cr linux/fscrypt.h
struct fscrypt_policy_v1 {
  __u8 version, contents_encryption_mode, filenames_encryption_mode, flags, master_key_descriptor[8];
};
struct fscrypt_key { __u32 mode; __u8 raw[64]; __u32 size; };
struct fscrypt_policy_v2 {
  __u8 version, contents_encryption_mode, filenames_encryption_mode, flags, log2_data_unit_size, __reserved[3];
  __u8 master_key_identifier[16];
};
struct fscrypt_get_policy_ex_arg {
  __u64 policy_size;
  union { __u8 version; struct fscrypt_policy_v1 v1; struct fscrypt_policy_v2 v2; } policy;
};
struct fscrypt_key_specifier {
  __u32 type, __reserved;
  union { __u8 __reserved[32], descriptor[8], identifier[16]; } u;
};
struct fscrypt_provisioning_key_payload { __u32 type, flags; __u8 raw[]; };
struct fscrypt_add_key_arg {
  struct fscrypt_key_specifier key_spec;
  __u32 raw_size, key_id, flags, __reserved[7];
  __u8 raw[];
};
struct fscrypt_remove_key_arg { struct fscrypt_key_specifier key_spec; __u32 removal_status_flags, __reserved[5]; };
struct fscrypt_get_key_status_arg {
  struct fscrypt_key_specifier key_spec;
  __u32 __reserved[6], status, status_flags, user_count, __out_reserved[13];
};

//@section-cr sound/asound.h
struct snd_aes_iec958 { unsigned char status[24], subcode[147], pad, dig_subframe[4]; };
struct snd_cea_861_aud_if { unsigned char db1_ct_cc, db2_sf_ss, db3, db4_ca, db5_dminh_lsv; };
enum {
  SNDRV_HWDEP_IFACE_OPL2, SNDRV_HWDEP_IFACE_OPL3, SNDRV_HWDEP_IFACE_OPL4, SNDRV_HWDEP_IFACE_SB16CSP,
  SNDRV_HWDEP_IFACE_EMU10K1, SNDRV_HWDEP_IFACE_YSS225, SNDRV_HWDEP_IFACE_ICS2115, SNDRV_HWDEP_IFACE_SSCAPE,
  SNDRV_HWDEP_IFACE_VX, SNDRV_HWDEP_IFACE_MIXART, SNDRV_HWDEP_IFACE_USX2Y, SNDRV_HWDEP_IFACE_EMUX_WAVETABLE,
  SNDRV_HWDEP_IFACE_BLUETOOTH, SNDRV_HWDEP_IFACE_USX2Y_PCM, SNDRV_HWDEP_IFACE_PCXHR, SNDRV_HWDEP_IFACE_SB_RC,
  SNDRV_HWDEP_IFACE_HDA, SNDRV_HWDEP_IFACE_USB_STREAM, SNDRV_HWDEP_IFACE_FW_DICE, SNDRV_HWDEP_IFACE_FW_FIREWORKS,
  SNDRV_HWDEP_IFACE_FW_BEBOB, SNDRV_HWDEP_IFACE_FW_OXFW, SNDRV_HWDEP_IFACE_FW_DIGI00X, SNDRV_HWDEP_IFACE_FW_TASCAM,
  SNDRV_HWDEP_IFACE_LINE6, SNDRV_HWDEP_IFACE_FW_MOTU, SNDRV_HWDEP_IFACE_FW_FIREFACE, SNDRV_HWDEP_IFACE_CAIAQ,
  SNDRV_HWDEP_IFACE_LAST = 27
};
struct snd_hwdep_info {
  unsigned device;
  int card;
  unsigned char id[64], name[80];
  int iface;
  unsigned char reserved[64];
};
struct snd_hwdep_dsp_status {
  unsigned version;
  unsigned char id[32];
  unsigned num_dsps, dsp_loaded, chip_ready;
  unsigned char reserved[16];
};
struct snd_hwdep_dsp_image {
  unsigned index;
  unsigned char name[64], *image;
  size_t length;
  unsigned long driver_data;
};
typedef unsigned long snd_pcm_uframes_t;
typedef long snd_pcm_sframes_t;
enum {
  SNDRV_PCM_CLASS_GENERIC, SNDRV_PCM_CLASS_MULTI, SNDRV_PCM_CLASS_MODEM, SNDRV_PCM_CLASS_DIGITIZER,
  SNDRV_PCM_CLASS_LAST = 3
};
enum { SNDRV_PCM_SUBCLASS_GENERIC_MIX, SNDRV_PCM_SUBCLASS_MULTI_MIX, SNDRV_PCM_SUBCLASS_LAST = 1 };
enum { SNDRV_PCM_STREAM_PLAYBACK, SNDRV_PCM_STREAM_CAPTURE, SNDRV_PCM_STREAM_LAST = 1 };
typedef int snd_pcm_access_t;
typedef int snd_pcm_format_t;
typedef int snd_pcm_subformat_t;
typedef int snd_pcm_state_t;
enum {
  SNDRV_PCM_MMAP_OFFSET_DATA, SNDRV_PCM_MMAP_OFFSET_STATUS_OLD = 0x80000000,
  SNDRV_PCM_MMAP_OFFSET_CONTROL_OLD = 0x81000000, SNDRV_PCM_MMAP_OFFSET_STATUS_NEW = 0x82000000,
  SNDRV_PCM_MMAP_OFFSET_CONTROL_NEW = 0x83000000, SNDRV_PCM_MMAP_OFFSET_STATUS = 0x80000000,
  SNDRV_PCM_MMAP_OFFSET_CONTROL = 0x81000000
};
union snd_pcm_sync_id { unsigned char id[16]; unsigned short id16[8]; unsigned id32[4]; };
struct snd_pcm_info {
  unsigned device, subdevice;
  int stream, card;
  unsigned char id[64], name[80], subname[32];
  int dev_class, dev_subclass;
  unsigned subdevices_count, subdevices_avail;
  unsigned char pad1[16], reserved[64];
};
typedef int snd_pcm_hw_param_t;
struct snd_interval { unsigned min, max, openmin : 1, openmax : 1, integer : 1, empty : 1; };
struct snd_mask { __u32 bits[8]; };
struct snd_pcm_hw_params {
  unsigned flags;
  struct snd_mask masks[3], mres[5];
  struct snd_interval intervals[12], ires[9];
  unsigned rmask, cmask, info, msbits, rate_num, rate_den;
  snd_pcm_uframes_t fifo_size;
  unsigned char sync[16], reserved[48];
};
enum { SNDRV_PCM_TSTAMP_NONE, SNDRV_PCM_TSTAMP_ENABLE, SNDRV_PCM_TSTAMP_LAST = 1 };
struct snd_pcm_sw_params {
  int tstamp_mode;
  unsigned period_step, sleep_min;
  snd_pcm_uframes_t avail_min, xfer_align, start_threshold, stop_threshold, silence_threshold, silence_size;
  snd_pcm_uframes_t boundary;
  unsigned proto, tstamp_type;
  unsigned char reserved[56];
};
struct snd_pcm_channel_info { unsigned channel; __kernel_off_t offset; unsigned first, step; };
enum {
  SNDRV_PCM_AUDIO_TSTAMP_TYPE_COMPAT, SNDRV_PCM_AUDIO_TSTAMP_TYPE_DEFAULT, SNDRV_PCM_AUDIO_TSTAMP_TYPE_LINK,
  SNDRV_PCM_AUDIO_TSTAMP_TYPE_LINK_ABSOLUTE, SNDRV_PCM_AUDIO_TSTAMP_TYPE_LINK_ESTIMATED,
  SNDRV_PCM_AUDIO_TSTAMP_TYPE_LINK_SYNCHRONIZED, SNDRV_PCM_AUDIO_TSTAMP_TYPE_LAST = 5
};
typedef struct { unsigned char pad[4]; } __time_pad;
struct snd_pcm_status {
  snd_pcm_state_t state;
  __time_pad pad1;
  struct timespec trigger_tstamp, tstamp;
  snd_pcm_uframes_t appl_ptr, hw_ptr;
  snd_pcm_sframes_t delay;
  snd_pcm_uframes_t avail, avail_max, overrange;
  snd_pcm_state_t suspended_state;
  __u32 audio_tstamp_data;
  struct timespec audio_tstamp, driver_tstamp;
  __u32 audio_tstamp_accuracy;
  unsigned char reserved[20];
};
struct __snd_timespec64 { __s64 tv_sec, tv_nsec; };
struct snd_pcm_mmap_status {
  snd_pcm_state_t state;
  int pad1;
  snd_pcm_uframes_t hw_ptr;
  struct timespec tstamp;
  snd_pcm_state_t suspended_state;
  struct timespec audio_tstamp;
};
struct snd_pcm_mmap_control { snd_pcm_uframes_t appl_ptr, avail_min; };
struct snd_pcm_sync_ptr {
  unsigned flags;
  union { struct snd_pcm_mmap_status status; unsigned char reserved[64]; } s;
  union { struct snd_pcm_mmap_control control; unsigned char reserved[64]; } c;
};
struct __snd_pcm_mmap_status64 {
  snd_pcm_state_t state;
  __u32 pad1;
  snd_pcm_uframes_t hw_ptr;
  struct __snd_timespec64 tstamp;
  snd_pcm_state_t suspended_state;
  __u32 pad3;
  struct __snd_timespec64 audio_tstamp;
};
struct __snd_pcm_mmap_control64 { snd_pcm_uframes_t appl_ptr, avail_min; };
struct __snd_pcm_sync_ptr64 {
  __u32 flags, pad1;
  union { struct __snd_pcm_mmap_status64 status; unsigned char reserved[64]; } s;
  union { struct __snd_pcm_mmap_control64 control; unsigned char reserved[64]; } c;
};
struct snd_xferi { snd_pcm_sframes_t result; void* buf; snd_pcm_uframes_t frames; };
struct snd_xfern { snd_pcm_sframes_t result; void** bufs; snd_pcm_uframes_t frames; };
enum {
  SNDRV_PCM_TSTAMP_TYPE_GETTIMEOFDAY, SNDRV_PCM_TSTAMP_TYPE_MONOTONIC, SNDRV_PCM_TSTAMP_TYPE_MONOTONIC_RAW,
  SNDRV_PCM_TSTAMP_TYPE_LAST = 2
};
enum {
  SNDRV_CHMAP_UNKNOWN, SNDRV_CHMAP_NA, SNDRV_CHMAP_MONO, SNDRV_CHMAP_FL, SNDRV_CHMAP_FR, SNDRV_CHMAP_RL,
  SNDRV_CHMAP_RR, SNDRV_CHMAP_FC, SNDRV_CHMAP_LFE, SNDRV_CHMAP_SL, SNDRV_CHMAP_SR, SNDRV_CHMAP_RC, SNDRV_CHMAP_FLC,
  SNDRV_CHMAP_FRC, SNDRV_CHMAP_RLC, SNDRV_CHMAP_RRC, SNDRV_CHMAP_FLW, SNDRV_CHMAP_FRW, SNDRV_CHMAP_FLH,
  SNDRV_CHMAP_FCH, SNDRV_CHMAP_FRH, SNDRV_CHMAP_TC, SNDRV_CHMAP_TFL, SNDRV_CHMAP_TFR, SNDRV_CHMAP_TFC,
  SNDRV_CHMAP_TRL, SNDRV_CHMAP_TRR, SNDRV_CHMAP_TRC, SNDRV_CHMAP_TFLC, SNDRV_CHMAP_TFRC, SNDRV_CHMAP_TSL,
  SNDRV_CHMAP_TSR, SNDRV_CHMAP_LLFE, SNDRV_CHMAP_RLFE, SNDRV_CHMAP_BC, SNDRV_CHMAP_BLC, SNDRV_CHMAP_BRC,
  SNDRV_CHMAP_LAST = 36
};
enum { SNDRV_RAWMIDI_STREAM_OUTPUT, SNDRV_RAWMIDI_STREAM_INPUT, SNDRV_RAWMIDI_STREAM_LAST = 1 };
struct snd_rawmidi_info {
  unsigned device, subdevice;
  int stream, card;
  unsigned flags;
  unsigned char id[64], name[80], subname[32];
  unsigned subdevices_count, subdevices_avail;
  int tied_device;
  unsigned char reserved[60];
};
struct snd_rawmidi_framing_tstamp {
  __ftl_packed __u8 frame_type, length, reserved[2];
  __u32 tv_nsec;
  __u64 tv_sec;
  __u8 data[16];
};
struct snd_rawmidi_params {
  int stream;
  size_t buffer_size, avail_min;
  unsigned no_active_sensing : 1, mode;
  unsigned char reserved[12];
};
struct snd_rawmidi_status {
  int stream;
  __time_pad pad1;
  struct timespec tstamp;
  size_t avail, xruns;
  unsigned char reserved[16];
};
struct snd_ump_endpoint_info {
  __ftl_packed int card, device;
  unsigned flags, protocol_caps, protocol, num_blocks;
  unsigned short version, family_id, model_id;
  unsigned manufacturer_id;
  unsigned char sw_revision[4];
  unsigned short padding;
  unsigned char name[128], product_id[128], reserved[32];
};
struct snd_ump_block_info {
  __ftl_packed int card, device;
  unsigned char block_id, direction, active, first_group, num_groups, midi_ci_version, sysex8_streams, ui_hint;
  unsigned flags;
  unsigned char name[128], reserved[32];
};
enum {
  SNDRV_TIMER_CLASS_NONE = -1, SNDRV_TIMER_CLASS_SLAVE, SNDRV_TIMER_CLASS_GLOBAL, SNDRV_TIMER_CLASS_CARD,
  SNDRV_TIMER_CLASS_PCM, SNDRV_TIMER_CLASS_LAST = 3
};
enum {
  SNDRV_TIMER_SCLASS_NONE, SNDRV_TIMER_SCLASS_APPLICATION, SNDRV_TIMER_SCLASS_SEQUENCER,
  SNDRV_TIMER_SCLASS_OSS_SEQUENCER, SNDRV_TIMER_SCLASS_LAST = 3
};
struct snd_timer_id { int dev_class, dev_sclass, card, device, subdevice; };
struct snd_timer_ginfo {
  struct snd_timer_id tid;
  unsigned flags;
  int card;
  unsigned char id[64], name[80];
  unsigned long reserved0, resolution, resolution_min, resolution_max;
  unsigned clients;
  unsigned char reserved[32];
};
struct snd_timer_gparams {
  struct snd_timer_id tid;
  unsigned long period_num, period_den;
  unsigned char reserved[32];
};
struct snd_timer_gstatus {
  struct snd_timer_id tid;
  unsigned long resolution, resolution_num, resolution_den;
  unsigned char reserved[32];
};
struct snd_timer_select { struct snd_timer_id id; unsigned char reserved[32]; };
struct snd_timer_info {
  unsigned flags;
  int card;
  unsigned char id[64], name[80];
  unsigned long reserved0, resolution;
  unsigned char reserved[64];
};
struct snd_timer_params {
  unsigned flags, ticks, queue_size, reserved0, filter;
  unsigned char reserved[60];
};
struct snd_timer_status {
  struct timespec tstamp;
  unsigned resolution, lost, overrun, queue;
  unsigned char reserved[64];
};
struct snd_timer_uinfo { __u64 resolution; int fd; unsigned id; unsigned char reserved[16]; };
struct snd_timer_read { unsigned resolution, ticks; };
enum {
  SNDRV_TIMER_EVENT_RESOLUTION, SNDRV_TIMER_EVENT_TICK, SNDRV_TIMER_EVENT_START, SNDRV_TIMER_EVENT_STOP,
  SNDRV_TIMER_EVENT_CONTINUE, SNDRV_TIMER_EVENT_PAUSE, SNDRV_TIMER_EVENT_EARLY, SNDRV_TIMER_EVENT_SUSPEND,
  SNDRV_TIMER_EVENT_RESUME, SNDRV_TIMER_EVENT_MSTART = 12, SNDRV_TIMER_EVENT_MSTOP, SNDRV_TIMER_EVENT_MCONTINUE,
  SNDRV_TIMER_EVENT_MPAUSE, SNDRV_TIMER_EVENT_MSUSPEND = 17, SNDRV_TIMER_EVENT_MRESUME
};
struct snd_timer_tread {
  int event;
  __time_pad pad1;
  struct timespec tstamp;
  unsigned val;
  __time_pad pad2;
};
struct snd_ctl_card_info {
  int card, pad;
  unsigned char id[16], driver[16], name[32], longname[80], reserved_[16], mixername[80], components[128];
};
enum { SND_CTL_CARD_BTYPE_COMPONENTS = 1 };
struct snd_ctl_card_bytes { __u32 type, data_allocated, data_len, reserved; __u64 data; };
typedef int snd_ctl_elem_type_t;
typedef int snd_ctl_elem_iface_t;
struct snd_ctl_elem_id {
  unsigned numid;
  snd_ctl_elem_iface_t iface;
  unsigned device, subdevice;
  unsigned char name[44];
  unsigned index;
};
struct snd_ctl_elem_list {
  unsigned offset, space, used, count;
  struct snd_ctl_elem_id* pids;
  unsigned char reserved[50];
};
struct snd_ctl_elem_info {
  struct snd_ctl_elem_id id;
  snd_ctl_elem_type_t type;
  unsigned access, count;
  __kernel_pid_t owner;
  union {
    struct { long min, max, step; } integer;
    struct { long long min, max, step; } integer64;
    struct { unsigned items, item; char name[64]; __u64 names_ptr; unsigned names_length; } enumerated;
    unsigned char reserved[128];
  } value;
  unsigned char reserved[64];
};
struct snd_ctl_elem_value {
  struct snd_ctl_elem_id id;
  unsigned indirect : 1;
  union {
    union { long value[128], *value_ptr; } integer;
    union { long long value[64], *value_ptr; } integer64;
    union { unsigned item[128], *item_ptr; } enumerated;
    union { unsigned char data[512], *data_ptr; } bytes;
    struct snd_aes_iec958 iec958;
  } value;
  unsigned char reserved[128];
};
struct snd_ctl_tlv { unsigned numid, length, tlv[]; };
enum sndrv_ctl_event_type { SNDRV_CTL_EVENT_ELEM, SNDRV_CTL_EVENT_LAST = 0 };
struct snd_ctl_event {
  int type;
  union { struct { unsigned mask; struct snd_ctl_elem_id id; } elem; unsigned char data8[60]; } data;
};

//@section-cr linux/kcmp.h
enum kcmp_type {
  KCMP_FILE, KCMP_VM, KCMP_FILES, KCMP_FS, KCMP_SIGHAND, KCMP_IO, KCMP_SYSVSEM, KCMP_EPOLL_TFD, KCMP_TYPES
};
struct kcmp_epoll_slot { __u32 efd, tfd, toff; };

//@section-cr asm/ipcbuf.h
struct ipc64_perm {
  __kernel_key_t key;
  __kernel_uid32_t uid;
  __kernel_gid32_t gid;
  __kernel_uid32_t cuid;
  __kernel_gid32_t cgid;
  __kernel_mode_t mode;
  unsigned char __pad1[0];
  unsigned short seq, __pad2;
  __kernel_ulong_t __unused1, __unused2;
};

//@section-cr asm/sembuf.h
#if defined(__x86_64__)
struct semid64_ds {
  struct ipc64_perm sem_perm;
  long sem_otime;
  unsigned long __unused1;
  long sem_ctime;
  unsigned long __unused2, sem_nsems, __unused3, __unused4;
};
#else
struct semid64_ds {
  struct ipc64_perm sem_perm;
  long sem_otime, sem_ctime;
  unsigned long sem_nsems, __unused3, __unused4;
};
#endif

//@section-cr asm/shmbuf.h
struct shmid64_ds {
  struct ipc64_perm shm_perm;
  __kernel_size_t shm_segsz;
  long shm_atime, shm_dtime, shm_ctime;
  __kernel_pid_t shm_cpid, shm_lpid;
  unsigned long shm_nattch, __unused4, __unused5;
};
struct shminfo64 {
  unsigned long shmmax, shmmin, shmmni, shmseg, shmall, __unused1, __unused2, __unused3, __unused4;
};

//@section-cr asm/msgbuf.h
struct msqid64_ds {
  struct ipc64_perm msg_perm;
  long msg_stime, msg_rtime, msg_ctime;
  union { unsigned long msg_cbytes, __msg_cbytes; }; // <sys/msg.h> defines the first as the second
  unsigned long msg_qnum, msg_qbytes;
  __kernel_pid_t msg_lspid, msg_lrpid;
  unsigned long __unused4, __unused5;
};

//@section-cr linux/msdos_fs.h
struct __fat_dirent { long d_ino; __kernel_off_t d_off; unsigned short d_reclen; char d_name[256]; };
struct fat_boot_sector {
  __u8 ignored[3], system_id[8], sector_size[2], sec_per_clus;
  __le16 reserved;
  __u8 fats, dir_entries[2], sectors[2], media;
  __le16 fat_length, secs_track, heads;
  __le32 hidden, total_sect;
  union {
    struct { __u8 drive_number, state, signature, vol_id[4], vol_label[11], fs_type[8]; } fat16;
    struct {
      __le32 length;
      __le16 flags;
      __u8 version[2];
      __le32 root_cluster;
      __le16 info_sector, backup_boot, reserved2[6];
      __u8 drive_number, state, signature, vol_id[4], vol_label[11], fs_type[8];
    } fat32;
  };
};
struct fat_boot_fsinfo {
  __le32 signature1, reserved1[120], signature2, free_clusters, next_cluster, reserved2[4];
};
struct msdos_dir_entry {
  __u8 name[11], attr, lcase, ctime_cs;
  __le16 ctime, cdate, adate, starthi, time, date, start;
  __le32 size;
};
struct msdos_dir_slot {
  __u8 id, name0_4[10], attr, reserved, alias_checksum, name5_10[12];
  __le16 start;
  __u8 name11_12[4];
};

//@section-cr linux/wireless.h
struct iw_param { __s32 value; __u8 fixed, disabled; __u16 flags; };
struct iw_point { void* pointer; __u16 length, flags; };
struct iw_freq { __s32 m; __s16 e; __u8 i, flags; };
struct iw_quality { __u8 qual, level, noise, updated; };
struct iw_discarded { __u32 nwid, code, fragment, retries, misc; };
struct iw_missed { __u32 beacon; };
struct iw_thrspy { struct sockaddr addr; struct iw_quality qual, low, high; };
struct iw_scan_req {
  __u8 scan_type, essid_len, num_channels, flags;
  struct sockaddr bssid;
  __u8 essid[32];
  __u32 min_channel_time, max_channel_time;
  struct iw_freq channel_list[32];
};
struct iw_encode_ext {
  __u32 ext_flags;
  __u8 tx_seq[8], rx_seq[8];
  struct sockaddr addr;
  __u16 alg, key_len;
  __u8 key[];
};
struct iw_mlme { __u16 cmd, reason_code; struct sockaddr addr; };
struct iw_pmksa { __u32 cmd; struct sockaddr bssid; __u8 pmkid[16]; };
struct iw_michaelmicfailure { __u32 flags; struct sockaddr src_addr; __u8 tsc[8]; };
struct iw_pmkid_cand { __u32 flags, index; struct sockaddr bssid; };
struct iw_statistics {
  __u16 status;
  struct iw_quality qual;
  struct iw_discarded discard;
  struct iw_missed miss;
};
union iwreq_data {
  char name[16];
  struct iw_point essid;
  struct iw_param nwid;
  struct iw_freq freq;
  struct iw_param sens, bitrate, txpower, rts, frag;
  __u32 mode;
  struct iw_param retry;
  struct iw_point encoding;
  struct iw_param power;
  struct iw_quality qual;
  struct sockaddr ap_addr, addr;
  struct iw_param param;
  struct iw_point data;
};
struct iwreq {
  union { char ifr_name[16]; union { char ifrn_name[16]; } ifr_ifrn; };
  union iwreq_data u;
};
struct iw_range {
  __u32 throughput, min_nwid, max_nwid;
  __u16 old_num_channels;
  __u8 old_num_frequency, scan_capa;
  __u32 event_capa[6];
  __s32 sensitivity;
  struct iw_quality max_qual, avg_qual;
  __u8 num_bitrates;
  __s32 bitrate[32], min_rts, max_rts, min_frag, max_frag, min_pmp, max_pmp, min_pmt, max_pmt;
  __u16 pmp_flags, pmt_flags, pm_capa, encoding_size[8];
  __u8 num_encoding_sizes, max_encoding_tokens, encoding_login_index;
  __u16 txpower_capa;
  __u8 num_txpower;
  __s32 txpower[8];
  __u8 we_version_compiled, we_version_source;
  __u16 retry_capa, retry_flags, r_time_flags;
  __s32 min_retry, max_retry, min_r_time, max_r_time;
  __u16 num_channels;
  __u8 num_frequency;
  struct iw_freq freq[32];
  __u32 enc_capa;
};
struct iw_priv_args { __u32 cmd; __u16 set_args, get_args; char name[16]; };
struct iw_event { __u16 len, cmd; union iwreq_data u; };

//@section-cr linux/usbdevice_fs.h
struct usbdevfs_ctrltransfer {
  __u8 bRequestType, bRequest;
  __u16 wValue, wIndex, wLength;
  __u32 timeout;
  void* data;
};
struct usbdevfs_bulktransfer { unsigned ep, len, timeout; void* data; };
struct usbdevfs_setinterface { unsigned interface, altsetting; };
struct usbdevfs_disconnectsignal { unsigned signr; void* context; };
struct usbdevfs_getdriver { unsigned interface; char driver[256]; };
struct usbdevfs_connectinfo { unsigned devnum; unsigned char slow; };
struct usbdevfs_conninfo_ex { __u32 size, busnum, devnum, speed; __u8 num_ports, ports[7]; };
struct usbdevfs_iso_packet_desc { unsigned length, actual_length, status; };
struct usbdevfs_urb {
  unsigned char type, endpoint;
  int status;
  unsigned flags;
  void* buffer;
  int buffer_length, actual_length, start_frame;
  union { int number_of_packets; unsigned stream_id; };
  int error_count;
  unsigned signr;
  void* usercontext;
  struct usbdevfs_iso_packet_desc iso_frame_desc[];
};
struct usbdevfs_ioctl { int ifno, ioctl_code; void* data; };
struct usbdevfs_hub_portinfo { char nports, port[127]; };
struct usbdevfs_disconnect_claim { unsigned interface, flags; char driver[256]; };
struct usbdevfs_streams { unsigned num_streams, num_eps; unsigned char eps[]; };

//@section-cr linux/blktrace_api.h
enum blktrace_cat {
  BLK_TC_READ = 1, BLK_TC_WRITE, BLK_TC_FLUSH = 4, BLK_TC_SYNC = 8, BLK_TC_SYNCIO = 8, BLK_TC_QUEUE = 16,
  BLK_TC_REQUEUE = 32, BLK_TC_ISSUE = 64, BLK_TC_COMPLETE = 128, BLK_TC_FS = 256, BLK_TC_PC = 512,
  BLK_TC_NOTIFY = 1024, BLK_TC_AHEAD = 2048, BLK_TC_META = 0x1000, BLK_TC_DISCARD = 0x2000, BLK_TC_DRV_DATA = 0x4000,
  BLK_TC_FUA = 0x8000, BLK_TC_END_V1 = 0x8000, BLK_TC_ZONE_APPEND = 0x10000, BLK_TC_ZONE_RESET = 0x20000,
  BLK_TC_ZONE_RESET_ALL = 0x40000, BLK_TC_ZONE_FINISH = 0x80000, BLK_TC_ZONE_OPEN = 0x100000,
  BLK_TC_ZONE_CLOSE = 0x200000, BLK_TC_WRITE_ZEROES = 0x400000, BLK_TC_END_V2 = 0x400000
};
enum blktrace_act {
  __BLK_TA_QUEUE = 1, __BLK_TA_BACKMERGE, __BLK_TA_FRONTMERGE, __BLK_TA_GETRQ, __BLK_TA_SLEEPRQ, __BLK_TA_REQUEUE,
  __BLK_TA_ISSUE, __BLK_TA_COMPLETE, __BLK_TA_PLUG, __BLK_TA_UNPLUG_IO, __BLK_TA_UNPLUG_TIMER, __BLK_TA_INSERT,
  __BLK_TA_SPLIT, __BLK_TA_BOUNCE, __BLK_TA_REMAP, __BLK_TA_ABORT, __BLK_TA_DRV_DATA, __BLK_TA_ZONE_PLUG,
  __BLK_TA_ZONE_UNPLUG, __BLK_TA_CGROUP = 256
};
enum blktrace_notify { __BLK_TN_PROCESS, __BLK_TN_TIMESTAMP, __BLK_TN_MESSAGE, __BLK_TN_CGROUP = 256 };
struct blk_io_trace {
  __u32 magic, sequence;
  __u64 time, sector;
  __u32 bytes, action, pid, device, cpu;
  __u16 error, pdu_len;
};
struct blk_io_trace2 {
  __u32 magic, sequence;
  __u64 time, sector;
  __u32 bytes, pid;
  __u64 action;
  __u32 device, cpu;
  __u16 error, pdu_len;
  __u8 pad[12];
};
struct blk_io_trace_remap { __be32 device_from, device_to; __be64 sector_from; };
enum { Blktrace_setup = 1, Blktrace_running, Blktrace_stopped };
struct blk_user_trace_setup {
  char name[32];
  __u16 act_mask;
  __u32 buf_size, buf_nr;
  __u64 start_lba, end_lba;
  __u32 pid;
};
struct blk_user_trace_setup2 {
  char name[64];
  __u64 act_mask;
  __u32 buf_size, buf_nr;
  __u64 start_lba, end_lba;
  __u32 pid, flags;
  __u64 reserved[11];
};
