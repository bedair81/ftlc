// The library lacks a struct, a function or macros that belong to these names, so they work as values, but #ifdef does
// not see them. A program that declares those itself in that case still compiles.
#include <elf.h>
#ifndef SHF_COMPRESSED
struct Elf64_Chdr {
    Elf64_Word ch_type, ch_reserved;
    Elf64_Xword ch_size, ch_addralign;
};
#endif
#ifndef SHT_RELR
typedef Elf64_Xword Elf64_Relr;
#endif
#ifndef DT_SYMINFO
struct Elf64_Syminfo {
    Elf64_Half si_boundto, si_flags;
};
#endif
static_assert(sizeof(Elf64_Chdr) == 24 && sizeof(Elf64_Relr) == 8 && sizeof(Elf64_Syminfo) == 4);
static_assert(SHF_COMPRESSED == 0x800 && SHT_RELR == 19);
int main() {}
