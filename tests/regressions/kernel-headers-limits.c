// With glibc the order of the headers decides whether ARG_MAX, LINK_MAX and NR_OPEN are defined, and names that belong
// to NGROUPS_MAX and others are missing here. So these have their values, but #ifdef does not see them.
#include <limits.h>
#include <linux/limits.h>
#include <unistd.h>
#if !defined(XATTR_SIZE_MAX) || PIPE_BUF != 4096
#error a name is not visible to the preprocessor
#endif
#ifndef NR_OPEN
#define NR_OPEN 1048576
#endif
#ifdef NGROUPS_MAX
static long groups(void) { return sysconf(_SC_NGROUPS_MAX); }
#endif
int main(void) {
    if (NR_OPEN != 1048576 || ARG_MAX != 131072 || LINK_MAX != 127 || NGROUPS_MAX != 65536) return 1;
    return MAX_CANON != 255 || MAX_INPUT != 255 || RTSIG_MAX != 32 || XATTR_NAME_MAX != 255 || XATTR_LIST_MAX != 65536;
}
