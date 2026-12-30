// <linux/ioctl.h> has the names of the directions.
// <linux/mount.h> and <linux/stat.h> have the structs of the calls, but leave the names of the functions free.
#include <linux/ioctl.h>
#include <linux/mount.h>
#include <linux/stat.h>
#include <stddef.h>
#if !defined(IOC_IN) || !defined(IOC_OUT) || !defined(IOC_INOUT) || !defined(IOCSIZE_MASK) || !defined(IOCSIZE_SHIFT)
#error a name of <linux/ioctl.h> is not visible to the preprocessor
#endif
#if !defined(STATMOUNT_SB_BASIC) || !defined(MNT_ID_REQ_SIZE_VER1) || !defined(OPEN_TREE_CLONE) || !defined(STATX_ALL)
#error a name is not visible to the preprocessor
#endif
static_assert(MS_NOUSER < 0 && static_cast<unsigned long>(MS_NOUSER) == 0xffffffff80000000);
static_assert(sizeof(mnt_id_req) == MNT_ID_REQ_SIZE_VER1 && offsetof(mnt_id_req, param) == 16);
static_assert(sizeof(struct statmount) == 512 && offsetof(struct statmount, str) == 512);
static_assert(offsetof(struct statmount, sb_magic) == 24 && offsetof(struct statmount, mnt_attr) == 64);
static_assert(offsetof(struct statmount, mnt_ns_id) == 112 && offsetof(struct statmount, supported_mask) == 144);
static_assert(offsetof(struct statmount, mnt_gidmap) == 164 && sizeof(struct mount_attr) == 32);
static int mount(int a) { return a + 1; }
static int fsopen(const char* type, int flags) { return *type + flags; }
static int statx(const struct statx& s) { return s.stx_mask; }
int main() {
    struct statx s = {};
    s.stx_mask = STATX_INO;
    return mount(1) != 2 || fsopen("a", 1) != 'b' || statx(s) != 0x100;
}
