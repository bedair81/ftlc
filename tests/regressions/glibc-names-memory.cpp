// The MADV_*, MAP_* and MREMAP_* names, mlock2, mlockall, mseal, protection keys, process_madvise and remap_file_pages.
#include <errno.h>
#include <sys/mman.h>
#include <sys/syscall.h>
#include <sys/uio.h>
#include <sys/wait.h>
#include <unistd.h>
#if !defined(MADV_DONTDUMP) || !defined(MREMAP_DONTUNMAP) || !defined(MAP_DENYWRITE) || !defined(MLOCK_ONFAULT)
#error a name is not visible to the preprocessor
#endif
static_assert(MADV_DONTDUMP == 16 && MADV_DODUMP == 17 && MADV_WIPEONFORK == 18 && MADV_COLD == 20);
static_assert(MREMAP_DONTUNMAP == 4 && MAP_DENYWRITE == 0x800 && MAP_EXECUTABLE == 0x1000 && MAP_SYNC == 0x80000);
static_assert(MLOCK_ONFAULT == 1 && MCL_CURRENT == 1 && MCL_FUTURE == 2 && MCL_ONFAULT == 4);
static_assert(PKEY_DISABLE_ACCESS == 1 && PKEY_DISABLE_WRITE == 2);
bool denied(int e) { return e == ENOSYS || e == EPERM || e == ENOMEM || e == EAGAIN; }
int main() {
    long page = sysconf(_SC_PAGESIZE);
    char* p = static_cast<char*>(mmap(nullptr, 4 * page, PROT_READ | PROT_WRITE, MAP_SHARED | MAP_ANONYMOUS, -1, 0));
    if (p == MAP_FAILED || madvise(p, page, MADV_DONTDUMP) || madvise(p, page, MADV_DODUMP)) return 1;
    p[0] = 'a', p[page] = 'b';
    if (mlock2(p, page, MLOCK_ONFAULT) ? !denied(errno) : munlock(p, page) != 0) return 2;
    if (mlock2(p, page, 0x100) != -1 || errno == 0) return 3;
    if (mlockall(0) != -1 || errno != EINVAL || munlockall()) return 4;
    if (pkey_mprotect(p + 3 * page, page, PROT_READ, -1)) return 5;
    int key = pkey_alloc(0, 0);
    if (key >= 0 ? pkey_mprotect(p + 3 * page, page, PROT_READ | PROT_WRITE, key) || pkey_free(key)
                              : errno != ENOSPC && errno != EINVAL && !denied(errno)) return 6;
    if (pkey_free(1000) != -1 || errno == 0) return 7;
    errno = 0;
    if (mseal(p + 1, page, 0) != -1 || (errno != EINVAL && !denied(errno))) return 11;
    if (remap_file_pages(p, page, 0, 1, 0) ? !denied(errno) : p[0] != 'b') return 8;
    int self = int(syscall(SYS_pidfd_open, getpid(), 0));
    iovec part = {p + 2 * page, size_t(page)};
    errno = 0;
    ssize_t n = process_madvise(self, &part, 1, MADV_COLD, 0);
    if (n != page && !denied(errno) && errno != EINVAL && errno != EBADF) return 9;
    if (process_mrelease(-1, 0) != -1 || (errno != EBADF && !denied(errno))) return 10;
    return munmap(p, 4 * page);
}
