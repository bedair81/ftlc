#pragma once
#include <linux/limits.h>
inline long arg_max() {
#ifdef ARG_MAX
    return ARG_MAX;
#else
    return 131072;
#endif
}
