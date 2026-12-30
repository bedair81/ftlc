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
