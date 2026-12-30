// <linux/io_uring.h>, <linux/userfaultfd.h>, <linux/time_types.h> and the kernel's own types of <linux/types.h>.
#include <linux/io_uring.h>
#include <linux/types.h>
#include <linux/userfaultfd.h>
#include <stddef.h>
#include <sys/ioctl.h>
#include <sys/mman.h>
#include <sys/syscall.h>
#include <time.h>
#include <type_traits>
#include <unistd.h>

#if !defined(IORING_SETUP_R_DISABLED) || !defined(UFFDIO_API) || !defined(_UFFDIO_COPY) || !defined(IORING_OFF_SQES) \
    || !defined(SIOCGSTAMPNS_NEW) || !defined(_IOC_NRMASK) || !defined(IORING_ZCRX_AREA_SHIFT)
#error a name is not visible to the preprocessor
#endif
#if !__has_include(<linux/userfaultfd.h>) || !__has_include(<linux/time_types.h>)
#error a header is not found
#endif

struct packed_pair {
    char c;
    __aligned_u64 v;
};
static_assert(sizeof(packed_pair) == 16 && offsetof(packed_pair, v) == 8 && sizeof(__kernel_fsid_t) == 8);
static_assert(std::is_same_v<__kernel_mode_t, unsigned> && std::is_same_v<__kernel_off_t, long>
              && std::is_same_v<__kernel_loff_t, long long> && sizeof(__kernel_fd_set) == 128 && sizeof(__sum16) == 2
              && sizeof(__u128) == 16 && alignof(__s128) == 16);
static_assert(sizeof(__kernel_timespec) == 16 && std::is_same_v<decltype(__kernel_timespec{}.tv_nsec), long long>);

static_assert(IORING_OP_NOP == 0 && IORING_OP_EPOLL_CTL == 29 && IORING_OP_URING_CMD == 46);
static_assert(IORING_SETUP_IOPOLL == 1 && IORING_SETUP_R_DISABLED == 64 && IORING_SETUP_REGISTERED_FD_ONLY == 1 << 15
              && IORING_FEAT_RSRC_TAGS == 1 << 10 && IORING_REGISTER_PROBE == 8 && IORING_REGISTER_RESTRICTIONS == 11
              && IORING_REGISTER_ENABLE_RINGS == 12 && IO_URING_OP_SUPPORTED == 1);
static_assert(IORING_RESTRICTION_REGISTER_OP == 0 && IORING_RESTRICTION_SQE_OP == 1
              && IORING_RESTRICTION_SQE_FLAGS_ALLOWED == 2 && IORING_OFF_SQES == 0x10000000);
static_assert(sizeof(io_uring_params) == 120 && offsetof(io_uring_params, features) == 20
              && offsetof(io_uring_params, cq_off) == 80);
static_assert(sizeof(io_uring_sqe) == 64 && offsetof(io_uring_sqe, addr) == 16
              && offsetof(io_uring_sqe, user_data) == 32 && offsetof(io_uring_sqe, buf_index) == 40
              && offsetof(io_uring_sqe, personality) == 42
              && offsetof(io_uring_sqe, splice_fd_in) == 44);
static_assert(offsetof(io_uring_cqe, flags) == 12 && sizeof(io_uring_probe_op) == 8
              && sizeof(io_uring_restriction) == 16 && offsetof(io_uring_probe, ops) == 16);
static_assert(sizeof(io_uring_zcrx_ifq_reg) == 96 && offsetof(io_uring_zcrx_ifq_reg, event_desc) == 72
              && sizeof(io_uring_zcrx_area_reg) == 48 && sizeof(zcrx_ctrl) == 72 && sizeof(zcrx_event_desc) == 96
              && IORING_ZCRX_AREA_SHIFT == 48 && IORING_ZCRX_AREA_MASK == 0xffffull << 48 && ZCRX_CTRL_ADD_AREA == 3);

static_assert(UFFDIO == 0xaa && UFFDIO_REGISTER_MODE_WP == 2 && UFFD_FEATURE_PAGEFAULT_FLAG_WP == 1
              && UFFD_FEATURE_SIGBUS == 128 && UFFD_FEATURE_THREAD_ID == 256
              && UFFD_FEATURE_WP_HUGETLBFS_SHMEM == 1 << 12 && UFFD_FEATURE_WP_UNPOPULATED == 1 << 13);
static_assert(UFFDIO_API == 0xc018aa3f && UFFDIO_REGISTER == 0xc020aa00 && UFFDIO_WAKE == 0x8010aa02
              && UFFDIO_WRITEPROTECT == 0xc018aa06);
static_assert(sizeof(uffdio_api) == 24 && sizeof(uffdio_register) == 32 && sizeof(uffd_msg) == 32
              && offsetof(uffd_msg, arg.pagefault.address) == 16 && offsetof(uffd_msg, arg.pagefault.feat.ptid) == 24);

int main() {
    io_uring_params params{};
    int ring = int(syscall(SYS_io_uring_setup, 4, &params));
    if (ring < 0) return 0;  // An emulator or a sandbox can refuse it.
    if (params.sq_entries != 4 || params.cq_entries != 8 || !(params.features & IORING_FEAT_NODROP)) return 1;
    size_t sq_size = params.sq_off.array + params.sq_entries * sizeof(__u32);
    size_t cq_size = params.cq_off.cqes + params.cq_entries * sizeof(io_uring_cqe);
    auto map = [&](size_t size, long offset) {
        return static_cast<char*>(mmap(nullptr, size, PROT_READ | PROT_WRITE, MAP_SHARED, ring, offset));
    };
    char *sq = map(sq_size, IORING_OFF_SQ_RING), *cq = map(cq_size, IORING_OFF_CQ_RING);
    auto* sqe = reinterpret_cast<io_uring_sqe*>(map(4 * sizeof(io_uring_sqe), IORING_OFF_SQES));
    __kernel_timespec wait{0, 1000};
    sqe->opcode = IORING_OP_TIMEOUT, sqe->fd = -1, sqe->addr = reinterpret_cast<__u64>(&wait), sqe->len = 1;
    sqe->user_data = 77;
    reinterpret_cast<__u32*>(sq + params.sq_off.array)[0] = 0;
    __atomic_store_n(reinterpret_cast<__u32*>(sq + params.sq_off.tail), 1, __ATOMIC_RELEASE);
    if (syscall(SYS_io_uring_enter, ring, 1, 1, IORING_ENTER_GETEVENTS, nullptr, 0) != 1) return 2;
    auto* cqe = reinterpret_cast<io_uring_cqe*>(cq + params.cq_off.cqes);
    return cqe->user_data != 77 || cqe->res != -62;
}
