// The program's own copy of the kernel header, for glibc-names-own-header.c.
#pragma once
enum fsconfig_command { FSCONFIG_SET_FLAG, FSCONFIG_SET_STRING = 5 };
struct mount_attr { long attr_set, own; };
