// <linux/msdos_fs.h>, <linux/wireless.h>, <linux/usbdevice_fs.h> and <linux/blktrace_api.h>.
#include <stddef.h>
#include <stdlib.h>
#include <string.h>
#include <sys/ioctl.h>
#include <sys/socket.h>
#include <linux/blktrace_api.h>
#include <linux/fs.h>
#include <linux/msdos_fs.h>
#include <linux/usb/ch9.h>
#include <linux/usbdevice_fs.h>
#include <linux/wireless.h>
typedef unsigned long long u64;  // BLK_TC_ACT needs it.
static unsigned le32_to_cpu(unsigned v) { return v; }

#if !defined(VFAT_IOCTL_READDIR_BOTH) || !defined(SIOCGIWNAME) \
    || !defined(IFF_UP) || !defined(MSDOS_SUPER_MAGIC) || !defined(_IOC_DIRMASK)
#error a name is not visible to the preprocessor
#endif
#if !__has_include(<linux/wireless.h>) || !__has_include(<linux/blktrace_api.h>)
#error a header is not found
#endif
#if defined(USBDEVFS_CONTROL) || defined(USBDEVFS_CONNINFO_EX) || __has_include(<linux/usbdevice_fs.h>)
static int request_type = USB_DIR_IN;  // Of <linux/usb/ch9.h>.
#endif

static_assert(sizeof(msdos_dir_entry) == 32 && offsetof(msdos_dir_entry, start) == 26 && sizeof(__fat_dirent) == 280
              && VFAT_IOCTL_READDIR_BOTH == 0x82307201 && FAT_IOCTL_GET_ATTRIBUTES == 0x80047210 && ATTR_DIR == 16);
static_assert(sizeof(iwreq) == 32 && offsetof(iwreq, u) == 16 && sizeof(iw_point) == 16 && sizeof(iw_freq) == 8
              && SIOCGIWNAME == 0x8B01 && SIOCGIWESSID == 0x8B1B && IW_IS_GET(SIOCGIWESSID) && !IW_IS_SET(SIOCGIWESSID)
              && IW_IOCTL_IDX(SIOCGIWESSID) == 0x1B && IW_EVENT_CAPA_INDEX(IWEVQUAL) == 4);
static_assert(sizeof(usbdevfs_ctrltransfer) == 24 && sizeof(usbdevfs_bulktransfer) == 24 && sizeof(usbdevfs_urb) == 56
              && offsetof(usbdevfs_urb, usercontext) == 48 && sizeof(usbdevfs_iso_packet_desc) == 12
              && USBDEVFS_CONTROL == 0xc0185500 && USBDEVFS_SUBMITURB == 0x8038550a && USBDEVFS_RESET == 0x5514);
static_assert(sizeof(blk_user_trace_setup) == 72 && sizeof(blk_io_trace) == 48 && BLKTRACESETUP == 0xc0481273
              && BLKTRACESTART == 0x1274 && BLKTRACETEARDOWN == 0x1276);
static_assert(BLK_TC_ACT(BLK_TC_NOTIFY) == 0x4000000 && BLK_TA_QUEUE == 0x100001 && BLK_TA_REQUEUE == 0x200006
              && BLK_TA_ZONE_APPEND == 0x100000008 && BLK_TA_SPLIT == 13 && BLK_TN_MESSAGE == 0x4000002);
const blktrace_act split = BLK_TA_SPLIT, bounce = BLK_TA_BOUNCE; // no integers in C++

int main() {
    if (split != 13 || bounce != 14) return 9;
    iwreq request{};
    strcpy(request.ifr_name, "wlan0");
    alignas(usbdevfs_urb) char room[sizeof(usbdevfs_urb) + 2 * sizeof(usbdevfs_iso_packet_desc)] = {};
    auto* urb = reinterpret_cast<usbdevfs_urb*>(room);
    urb->number_of_packets = 2, urb->iso_frame_desc[1].length = 5;
    int length;
    memcpy(&length, room + sizeof room - sizeof(usbdevfs_iso_packet_desc), sizeof length);
    fat_boot_fsinfo info{};
    info.signature1 = FAT_FSINFO_SIG1, info.signature2 = CF_LE_L(FAT_FSINFO_SIG2);
    return length != 5 || !IS_FSINFO(&info) || strlen(MSDOS_DOTDOT) != 11 || !IS_FREE("")
        || strcmp(request.ifr_ifrn.ifrn_name, "wlan0") != 0;
}
