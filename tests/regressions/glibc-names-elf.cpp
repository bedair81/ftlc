// The section, dynamic, note and relocation names of <elf.h>, and the AT_* and HWCAP* names of <sys/auxv.h>.
#include <sys/auxv.h>
#include <elf.h>
#include <errno.h>
#if !defined(AT_EXECFD) || !defined(AT_L1D_CACHESIZE)
#error a name is not visible to the preprocessor
#endif
static_assert(AT_EXECFD == 2 && AT_BASE_PLATFORM == 24 && AT_MINSIGSTKSZ == 51);
static_assert(DT_FLAGS == 30 && DF_TEXTREL == 4 && DF_BIND_NOW == 8 && DF_1_CONFALT == 0x2000);
static_assert(SHT_INIT_ARRAY == 14 && SHT_FINI_ARRAY == 15 && SHT_GNU_HASH == 0x6ffffff6);
static_assert(SHT_GNU_verdef == 0x6ffffffd && SHT_GNU_verneed == 0x6ffffffe && SHT_GNU_versym == 0x6fffffff);
static_assert(VER_DEF_CURRENT == 1 && NT_GNU_BUILD_ID == 3);
static_assert(R_X86_64_64 == 1 && R_X86_64_GLOB_DAT == 6 && R_X86_64_JUMP_SLOT == 7 && R_X86_64_RELATIVE == 8);
static_assert(R_X86_64_32 == 10 && R_X86_64_DTPMOD64 == 16 && R_X86_64_TPOFF64 == 18 && R_X86_64_IRELATIVE == 37);
static_assert(R_386_32 == 1 && R_386_PC32 == 2 && R_386_RELATIVE == 8 && R_386_TLS_TPOFF == 14);
static_assert(R_AARCH64_ABS64 == 257 && R_AARCH64_GLOB_DAT == 1025 && R_AARCH64_RELATIVE == 1027);
#if defined(__aarch64__)
static_assert(HWCAP_FP == 1 && HWCAP_ATOMICS == 256 && HWCAP_SVE == 1 << 22 && HWCAP2_BTI == 1 << 17);
#elif defined(HWCAP_FP)
#error a name of another architecture is visible
#endif
int kind(unsigned type) {
    switch (type) {
        case SHT_INIT_ARRAY: return 1;
        case SHT_GNU_HASH: return 2;
        case SHT_GNU_versym: return 3;
    }
    return 0;
}
int main() {
    errno = 0;
    if (getauxval(AT_EXECFD) != 0 || errno != ENOENT) return 1;
    if (getauxval(AT_PAGESZ) < 4096) return 2;
    return kind(14) != 1 || kind(0x6ffffff6) != 2 || kind(0x6fffffff) != 3 || kind(1) != 0;
}
