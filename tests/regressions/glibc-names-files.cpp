// statx, getdents64, file handles, syncfs, the mount functions and swapon/swapoff.
#include <dirent.h>
#include <errno.h>
#include <fcntl.h>
#include <stddef.h>
#include <stdlib.h>
#include <string.h>
#include <sys/mount.h>
#include <sys/stat.h>
#include <sys/swap.h>
#include <sys/sysmacros.h>
#include <unistd.h>
#if !defined(STATX_BASIC_STATS) || !defined(AT_EXECVE_CHECK) || !defined(MS_LAZYTIME)
#error a name is not visible to the preprocessor
#endif
static_assert(STATX_BASIC_STATS == 0x7ff && STATX_BTIME == 0x800 && STATX_ATTR_VERITY == 0x100000);
static_assert(sizeof(struct statx) == 256 && offsetof(struct statx, stx_ino) == 32);
static_assert(offsetof(struct statx, stx_atime) == 64 && offsetof(struct statx, stx_dev_major) == 136);
static_assert(offsetof(struct statx, stx_mnt_id) == 144 && offsetof(struct statx, stx_subvol) == 160);
static_assert(sizeof(statx_timestamp) == 16);
static_assert(sizeof(file_handle) == 8 && sizeof(file_handle::f_handle) == 0 && sizeof(struct mount_attr) == 32);
static_assert(MS_LAZYTIME == 1 << 25 && UMOUNT_NOFOLLOW == 8 && FSOPEN_CLOEXEC == 1 && FSCONFIG_CMD_CREATE == 6);
static_assert(OPEN_TREE_CLONE == 1 && MOVE_MOUNT_F_EMPTY_PATH == 4 && MOUNT_ATTR_RDONLY == 1);
static_assert(AT_STATX_FORCE_SYNC == 0x2000 && AT_STATX_DONT_SYNC == 0x4000 && AT_STATX_SYNC_TYPE == 0x6000);
static_assert(OPEN_TREE_DROP_MNTNS_MOUNTS == 4 && MS_LAZYTIME - (1 << 26) > 0);
static_assert(MS_NOUSER > 0 && static_cast<unsigned long>(MS_NOUSER) == 0x80000000);
static_assert(SWAP_FLAG_PREFER == 0x8000 && F_GET_RW_HINT == 1035);
#define FAILS(call) (errno = 0, (call) == -1 && errno != 0)
int main() {
    struct statx x;
    struct stat s;
    memset(&x, 0xff, sizeof x);
    if (statx(AT_FDCWD, "/", AT_SYMLINK_NOFOLLOW, STATX_BASIC_STATS, &x) || stat("/", &s)) return 1;
    if (x.stx_ino != s.st_ino || x.stx_mode != s.st_mode || x.stx_nlink != s.st_nlink) return 2;
    if (makedev(x.stx_dev_major, x.stx_dev_minor) != s.st_dev || x.stx_mtime.tv_sec != s.st_mtim.tv_sec) return 3;
    if (statx(AT_FDCWD, "/nonexistent/file", 0, STATX_ALL, &x) != -1 || errno != ENOENT) return 4;
    int root = open("/", O_RDONLY | O_DIRECTORY);
    alignas(dirent64) char entries[4096];
    bool dot = false;
    for (ssize_t n; (n = getdents64(root, entries, sizeof entries)) != 0;) {
        if (n < 0) return 5;
        for (ssize_t at = 0; at < n;) {
            auto* e = reinterpret_cast<dirent64*>(entries + at);
            dot |= !strcmp(e->d_name, ".");
            at += e->d_reclen;
        }
    }
    if (!dot || getdents64(-1, entries, sizeof entries) != -1 || errno != EBADF) return 6;
    char room[sizeof(file_handle) + 128] = {};
    auto* h = reinterpret_cast<file_handle*>(room);
    int id = 0;
    if (name_to_handle_at(root, "", h, &id, AT_EMPTY_PATH) != -1) return 7;
    if (errno == EOVERFLOW && (!h->handle_bytes || h->handle_bytes > 128)) return 8;
    if (!FAILS(open_by_handle_at(-1, h, O_RDONLY)) || !FAILS(syncfs(-1))) return 9;
    int here = open(".", O_RDONLY);
    if (syncfs(here) && errno != ENOSYS) return 10;
    const char* none = "/nonexistent/file";
    if (!FAILS(mount(none, none, "tmpfs", MS_RDONLY, nullptr)) || !FAILS(umount(none))) return 11;
    if (!FAILS(umount2(none, MNT_DETACH | UMOUNT_NOFOLLOW))) return 12;
    if (!FAILS(fsopen("no such type", FSOPEN_CLOEXEC))) return 13;
    if (!FAILS(fsconfig(-1, FSCONFIG_SET_FLAG, "ro", nullptr, 0))) return 14;
    if (!FAILS(fsmount(-1, 0, 0)) || !FAILS(fspick(-1, none, 0)) || !FAILS(open_tree(AT_FDCWD, none, 0))) return 15;
    if (!FAILS(move_mount(AT_FDCWD, none, AT_FDCWD, none, 0))) return 16;
    struct mount_attr attr = {};
    attr.attr_set = MOUNT_ATTR_RDONLY;
    if (!FAILS(mount_setattr(AT_FDCWD, none, 0, &attr, sizeof attr))) return 17;
    return !FAILS(swapon(none, SWAP_FLAG_DISCARD)) || !FAILS(swapoff(none));
}
