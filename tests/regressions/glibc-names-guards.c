// In C, <elf.h> declares no types, so #ifdef does not see its names. They work as values.
#include <elf.h>
#include <sys/auxv.h>
#include <sys/rseq.h>
#if defined(STT_GNU_IFUNC) || defined(EM_X86_64)
static int is_ifunc(const Elf64_Sym* s) { return (s->st_info & 15) == STT_GNU_IFUNC; }
#endif
#ifdef R_386_RELATIVE
static int kind(const Elf32_Rel* r) { return r->r_info & 255; }
#endif
#ifdef AT_RSEQ_FEATURE_SIZE
static struct rseq area;
#endif
_Static_assert(STT_GNU_IFUNC == 10 && EM_X86_64 == 62 && R_386_RELATIVE == 8 && AT_RSEQ_FEATURE_SIZE == 27, "");
int main(void) { return 0; }
