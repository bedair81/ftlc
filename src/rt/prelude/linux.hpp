// MIT License, see LICENSE
// Copyright (c) 2026 Rysana, Inc.

//@section-cr linux/prctl.h
struct prctl_mm_map {
  __u64 start_code, end_code, start_data, end_data, start_brk, brk, start_stack;
  __u64 arg_start, arg_end, env_start, env_end, *auxv;
  __u32 auxv_size, exe_fd;
};
