// <linux/sched.h>, <linux/futex.h>, <linux/utsname.h>, <linux/fs.h> and <linux/fscrypt.h>.
#include <errno.h>
#include <fcntl.h>
#include <linux/fiemap.h>
#include <linux/fs.h>
#include <linux/futex.h>
#include <linux/sched.h>
#include <linux/utsname.h>
#include <signal.h>
#include <stddef.h>
#include <string.h>
#include <sys/ioctl.h>
#include <sys/syscall.h>
#include <sys/wait.h>
#include <type_traits>
#include <unistd.h>

#if !defined(CLONE_ARGS_SIZE_VER2) || !defined(FUTEX_LOCK_PI2) || !defined(BLKSSZGET) || !defined(__NEW_UTS_LEN) \
    || !defined(FS_IOC_ADD_ENCRYPTION_KEY) || !defined(_IOC_TYPEMASK) || !defined(RWF_APPEND)
#error a name is not visible to the preprocessor
#endif
#if !__has_include(<linux/utsname.h>) || !__has_include(<linux/fscrypt.h>) || !__has_include(<linux/fs.h>) \
    || !__has_include(<linux/limits.h>) || !__has_include(<linux/io_uring.h>)
#error a header is not found
#endif
#ifdef SCHED_FLAG_ALL
static sched_attr attributes;
#endif
#if !defined(MS_LAZYTIME) || !defined(XATTR_NAME_MAX) || !defined(PIPE_BUF)
#error a name of a header that <linux/fs.h> reads is not visible
#endif

static_assert(sizeof(clone_args) == CLONE_ARGS_SIZE_VER2 && CLONE_ARGS_SIZE_VER0 == 64
              && offsetof(clone_args, exit_signal) == 32 && offsetof(clone_args, cgroup) == 80
              && alignof(clone_args) == 8 && CLONE_CLEAR_SIGHAND == 0x100000000ULL
              && CLONE_INTO_CGROUP == 0x200000000ULL);
static_assert(FUTEX_WAIT_REQUEUE_PI == 11 && FUTEX_LOCK_PI2 == 13 && FUTEX_CLOCK_REALTIME == 256
              && (FUTEX_UNLOCK_PI_LIST64 & FUTEX_CMD_MASK) == FUTEX_UNLOCK_PI
              && FUTEX_OP(FUTEX_OP_ADD, 3, FUTEX_OP_CMP_GT, 5) == 0x14003005 && sizeof(futex_waitv) == 24
              && sizeof(robust_list_head) == 24 && offsetof(robust_list_head, list_op_pending) == 16);
static_assert(ARG_MAX == 131072 && NGROUPS_MAX == 65536 && XATTR_SIZE_MAX == 65536 && XATTR_NAME_MAX == 255
              && PIPE_BUF == 4096);
static_assert(__OLD_UTS_LEN == 8 && __NEW_UTS_LEN == 64 && sizeof(oldold_utsname) == 45 && sizeof(old_utsname) == 325
              && sizeof(new_utsname) == 390);
static_assert(BLKROSET == 0x125d && BLKGETSIZE == 0x1260 && BLKFLSBUF == 0x1261 && BLKSSZGET == 0x1268
              && BLKDISCARD == 0x1277 && BLKZEROOUT == 0x127f && BLKGETSIZE64 == 0x80081272);
static_assert(FICLONE == 0x40049409 && FICLONERANGE == 0x4020940d && FIDEDUPERANGE == 0xc0189436
              && FITRIM == 0xc0185879 && FIFREEZE == 0xc0045877 && FS_IOC_SETFLAGS == 0x40086602
              && FS_IOC32_GETFLAGS == 0x80046601 && FS_IOC_FSGETXATTR == 0x801c581f && FS_IOC_GETFSLABEL == 0x81009431);
static_assert(sizeof(fsxattr) == 28 && sizeof(fstrim_range) == 24 && sizeof(file_clone_range) == 32
              && sizeof(file_dedupe_range) == 24 && sizeof(file_dedupe_range_info) == 32);
static_assert(FS_IOC_FIEMAP == 0xc020660b && std::is_same_v<decltype(PROCFS_IOCTL_MAGIC), char>);
static_assert(FS_IOC_SET_ENCRYPTION_POLICY == 0x800c6613 && FS_IOC_ADD_ENCRYPTION_KEY == 0xc0506617
              && FS_IOC_GET_ENCRYPTION_KEY_STATUS == 0xc080661a && FSCRYPT_MODE_ADIANTUM == 9
              && sizeof(FSCRYPT_KEY_DESC_PREFIX) == FSCRYPT_KEY_DESC_PREFIX_SIZE + 1);
static_assert(sizeof(fscrypt_policy_v1) == 12 && sizeof(struct fscrypt_policy) == 12 && sizeof(fscrypt_policy_v2) == 24
              && sizeof(fscrypt_get_policy_ex_arg) == 32 && sizeof(fscrypt_add_key_arg) == 80
              && sizeof(fscrypt_remove_key_arg) == 64 && sizeof(fscrypt_get_key_status_arg) == 128);

int main() {
    new_utsname kernel;
    if (syscall(SYS_uname, &kernel) != 0 || strcmp(kernel.sysname, "Linux") != 0) return 1;

    clone_args args{};  // clone3 is 435 everywhere.
    args.exit_signal = SIGCHLD;
    long child = syscall(435, &args, sizeof args);
    if (child == 0) _exit(7);
    int status = 0;
    if (child > 0 && (waitpid(pid_t(child), &status, 0) != child || WEXITSTATUS(status) != 7)) return 2;

    int word = 1;
    if (syscall(SYS_futex, &word, FUTEX_WAIT | FUTEX_PRIVATE_FLAG, 0, nullptr) != -1 || errno != EAGAIN) return 3;

    int a = open("/dev/null", O_RDONLY);
    long bytes = 0;
    if (ioctl(a, BLKGETSIZE64, &bytes) != -1) return 4;
    return 0;
}
