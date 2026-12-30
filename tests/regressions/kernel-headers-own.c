// A program without the kernel headers keeps the names for itself, and C gets the same structs as C++.
#include <sys/ioctl.h>
#include <linux/futex.h>
#include <linux/sched.h>

struct seccomp_data { int own; };
struct sock_filter { char own[3]; };
struct snd_pcm_info { int own; };
struct io_uring_params { int own; };
typedef struct { short own; } v4l2_std_id;
typedef char __kernel_sighandler;
enum { SECCOMP_MODE_FILTER = 40, BPF_LD, IORING_OP_NOP, UFFDIO_API, JS_EVENT_AXIS, V4L2_FIELD_NONE,
       SNDRV_PCM_STATE_OPEN };
static int BPF_CLASS(int x) { return x + 1; }

#if defined(SECCOMP_RET_ALLOW) || defined(BPF_STMT) || defined(AUDIT_SECCOMP) || defined(USBDEVFS_RESET) \
    || defined(SNDRV_CTL_NAME_NONE) || defined(v4l2_fourcc)
#error a name is visible without its header
#endif

_Static_assert(sizeof(struct seccomp_data) == 4 && sizeof(struct sock_filter) == 3 && sizeof(v4l2_std_id) == 2, "own");
_Static_assert(sizeof(struct clone_args) == 88 && sizeof(struct robust_list_head) == 24, "kernel");
_Static_assert(sizeof(struct snd_pcm_info) == 4 && sizeof(struct io_uring_params) == 4, "own");

int main(void) {
    struct robust_list_head head = {.list.next = &head.list, .futex_offset = -4};
    struct clone_args args = {.flags = CLONE_CLEAR_SIGHAND, .tls = 3};
    return BPF_CLASS(BPF_LD) != 42 || SNDRV_PCM_STATE_OPEN != 46 || head.list.next != &head.list
        || head.futex_offset != -4 || args.flags >> 32 != 1 || args.tls != 3;
}
