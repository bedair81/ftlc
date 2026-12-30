// <elf.h> has the 32-bit types and macros, and the 64-bit ones that were missing, laid out as in glibc.
#include <elf.h>
#include <stddef.h>
#include <string.h>
#include <algorithm>
#include <type_traits>

#define SIZE(t, n) static_assert(sizeof(t) == (n), #t)
#define AT(t, m, n) static_assert(offsetof(t, m) == (n), #t "." #m)

SIZE(Elf32_Half, 2);
SIZE(Elf32_Word, 4);
SIZE(Elf32_Sword, 4);
SIZE(Elf32_Xword, 8);
SIZE(Elf32_Sxword, 8);
SIZE(Elf32_Addr, 4);
SIZE(Elf32_Off, 4);
SIZE(Elf32_Section, 2);
SIZE(Elf32_Versym, 2);
static_assert((Elf32_Sword)-1 < 0 && (Elf32_Sxword)-1 < 0, "signed");
static_assert((Elf32_Word)-1 > 0 && (Elf32_Xword)-1 > 0 && (Elf32_Addr)-1 > 0, "unsigned");

SIZE(Elf32_Ehdr, 52);
AT(Elf32_Ehdr, e_type, 16);
AT(Elf32_Ehdr, e_machine, 18);
AT(Elf32_Ehdr, e_version, 20);
AT(Elf32_Ehdr, e_entry, 24);
AT(Elf32_Ehdr, e_phoff, 28);
AT(Elf32_Ehdr, e_shoff, 32);
AT(Elf32_Ehdr, e_flags, 36);
AT(Elf32_Ehdr, e_ehsize, 40);
AT(Elf32_Ehdr, e_phentsize, 42);
AT(Elf32_Ehdr, e_phnum, 44);
AT(Elf32_Ehdr, e_shentsize, 46);
AT(Elf32_Ehdr, e_shnum, 48);
AT(Elf32_Ehdr, e_shstrndx, 50);
SIZE(Elf32_Phdr, 32);
AT(Elf32_Phdr, p_type, 0);
AT(Elf32_Phdr, p_offset, 4);
AT(Elf32_Phdr, p_vaddr, 8);
AT(Elf32_Phdr, p_paddr, 12);
AT(Elf32_Phdr, p_filesz, 16);
AT(Elf32_Phdr, p_memsz, 20);
AT(Elf32_Phdr, p_flags, 24);
AT(Elf32_Phdr, p_align, 28);
SIZE(Elf32_Shdr, 40);
AT(Elf32_Shdr, sh_name, 0);
AT(Elf32_Shdr, sh_type, 4);
AT(Elf32_Shdr, sh_flags, 8);
AT(Elf32_Shdr, sh_addr, 12);
AT(Elf32_Shdr, sh_offset, 16);
AT(Elf32_Shdr, sh_size, 20);
AT(Elf32_Shdr, sh_link, 24);
AT(Elf32_Shdr, sh_info, 28);
AT(Elf32_Shdr, sh_addralign, 32);
AT(Elf32_Shdr, sh_entsize, 36);
SIZE(Elf32_Sym, 16);
AT(Elf32_Sym, st_name, 0);
AT(Elf32_Sym, st_value, 4);
AT(Elf32_Sym, st_size, 8);
AT(Elf32_Sym, st_info, 12);
AT(Elf32_Sym, st_other, 13);
AT(Elf32_Sym, st_shndx, 14);
SIZE(Elf32_Rel, 8);
AT(Elf32_Rel, r_info, 4);
SIZE(Elf32_Rela, 12);
AT(Elf32_Rela, r_info, 4);
AT(Elf32_Rela, r_addend, 8);
SIZE(Elf32_Nhdr, 12);
AT(Elf32_Nhdr, n_descsz, 4);
AT(Elf32_Nhdr, n_type, 8);
SIZE(Elf32_Chdr, 12);
AT(Elf32_Chdr, ch_size, 4);
AT(Elf32_Chdr, ch_addralign, 8);
SIZE(Elf32_Dyn, 8);
AT(Elf32_Dyn, d_un.d_val, 4);
AT(Elf32_Dyn, d_un.d_ptr, 4);
SIZE(Elf32_Verdef, 20);
AT(Elf32_Verdef, vd_flags, 2);
AT(Elf32_Verdef, vd_ndx, 4);
AT(Elf32_Verdef, vd_cnt, 6);
AT(Elf32_Verdef, vd_hash, 8);
AT(Elf32_Verdef, vd_aux, 12);
AT(Elf32_Verdef, vd_next, 16);
SIZE(Elf32_Verdaux, 8);
AT(Elf32_Verdaux, vda_next, 4);
SIZE(Elf32_Verneed, 16);
AT(Elf32_Verneed, vn_cnt, 2);
AT(Elf32_Verneed, vn_file, 4);
AT(Elf32_Verneed, vn_aux, 8);
AT(Elf32_Verneed, vn_next, 12);
SIZE(Elf32_Vernaux, 16);
AT(Elf32_Vernaux, vna_flags, 4);
AT(Elf32_Vernaux, vna_other, 6);
AT(Elf32_Vernaux, vna_name, 8);
AT(Elf32_Vernaux, vna_next, 12);
SIZE(Elf32_Move, 24);
AT(Elf32_Move, m_info, 8);
AT(Elf32_Move, m_poffset, 12);
AT(Elf32_Move, m_repeat, 16);
AT(Elf32_Move, m_stride, 18);
SIZE(Elf32_Lib, 20);
AT(Elf32_Lib, l_time_stamp, 4);
AT(Elf32_Lib, l_checksum, 8);
AT(Elf32_Lib, l_version, 12);
AT(Elf32_Lib, l_flags, 16);
SIZE(Elf32_auxv_t, 8);
AT(Elf32_auxv_t, a_un.a_val, 4);
SIZE(Elf32_Syminfo, 4);
AT(Elf32_Syminfo, si_flags, 2);
SIZE(Elf32_Relr, 4);
SIZE(Elf32_Conflict, 4);

static_assert(ELF32_R_SYM(0xabcdef12u) == 0xabcdef, "ELF32_R_SYM");
static_assert(ELF32_R_TYPE(0xabcdef12u) == 0x12, "ELF32_R_TYPE");
static_assert(ELF32_R_INFO(0xabcdefu, 0x12) == 0xabcdef12u, "ELF32_R_INFO");
static_assert(ELF32_ST_BIND(0x9a) == 9 && ELF32_ST_TYPE(0x9a) == 10, "ELF32_ST_BIND, ELF32_ST_TYPE");
static_assert(ELF32_ST_INFO(STB_WEAK, STT_FUNC) == 0x22, "ELF32_ST_INFO");
static_assert(ELF32_ST_VISIBILITY(0xfe) == STV_HIDDEN, "ELF32_ST_VISIBILITY");
static_assert(std::is_same<decltype(ELF32_ST_BIND(1)), int>() &&
                  std::is_same<decltype(ELF32_ST_TYPE(1)), int>() &&
                  std::is_same<decltype(ELF32_ST_INFO(1, 1)), int>() &&
                  std::is_same<decltype(ELF32_ST_VISIBILITY(1)), int>(),
              "the parts of st_info and st_other are int");
static_assert(ELF32_M_SYM(0xabcdef12u) == 0xabcdef && ELF32_M_SIZE(0xabcdef12u) == 0x12, "ELF32_M_SYM, ELF32_M_SIZE");
static_assert(ELF32_M_INFO(0xabcdefu, 0x112) == 0xabcdef12u, "ELF32_M_INFO");

SIZE(Elf64_Ehdr, 64);
SIZE(Elf64_Phdr, 56);
SIZE(Elf64_Sym, 24);
SIZE(Elf64_Relr, 8);
SIZE(Elf64_Syminfo, 4);
SIZE(Elf64_Chdr, 24);
AT(Elf64_Chdr, ch_size, 8);
AT(Elf64_Chdr, ch_addralign, 16);
SIZE(Elf64_Verneed, 16);
AT(Elf64_Verneed, vn_next, 12);
SIZE(Elf64_Vernaux, 16);
AT(Elf64_Vernaux, vna_next, 12);
SIZE(Elf64_Move, 32);
AT(Elf64_Move, m_poffset, 16);
AT(Elf64_Move, m_stride, 26);
SIZE(Elf64_Lib, 20);
static_assert(ELF64_R_SYM(0x500000007ul) == 5 && ELF64_R_TYPE(0x500000007ul) == 7, "ELF64_R_SYM, ELF64_R_TYPE");
static_assert(ELF64_R_INFO(5, 7) == 0x500000007ul, "ELF64_R_INFO");
static_assert(ELF64_R_INFO(0x80000000u, 1) == 0x8000000000000001ul, "ELF64_R_INFO");
static_assert(ELF64_ST_VISIBILITY(0xfe) == STV_HIDDEN && std::is_same<decltype(ELF64_ST_VISIBILITY(1)), int>(),
              "ELF64_ST_VISIBILITY");
static_assert(ELF64_M_SYM(0xabcdef1234ul) == 0xabcdef12, "ELF64_M_SYM");
static_assert(ELF64_M_SIZE(0xabcdef1234ul) == 0x34, "ELF64_M_SIZE");
static_assert(ELF64_M_INFO(0xabcdef12ul, 0x34) == 0xabcdef1234ul, "ELF64_M_INFO");

int main(void) {
    unsigned char file[sizeof(Elf32_Ehdr) + sizeof(Elf32_Phdr)] = {
        0x7f, 'E', 'L', 'F', ELFCLASS32, ELFDATA2LSB, EV_CURRENT};
    file[16] = ET_EXEC, file[18] = EM_386, file[28] = 52, file[42] = 32, file[44] = 1;
    file[52] = PT_LOAD, file[52 + 24] = PF_R | PF_X;
    if (std::max(ELF32_ST_TYPE(0x12), 1) != STT_FUNC) return 2;
    Elf32_Ehdr e;
    Elf32_Phdr p;
    memcpy(&e, file, sizeof e);
    if (memcmp(e.e_ident, ELFMAG, SELFMAG) || e.e_type != ET_EXEC || e.e_machine != EM_386 || e.e_phnum != 1) return 1;
    memcpy(&p, file + e.e_phoff, e.e_phentsize);
    return p.p_type != PT_LOAD || p.p_flags != (PF_R | PF_X);
}
