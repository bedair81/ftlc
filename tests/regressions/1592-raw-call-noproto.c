// flags: -std=gnu17
// A C pointer without a prototype calls machine code with the promoted arguments, whatever
// type the pointer had before.
#include <string.h>
#include <sys/mman.h>

#if defined(__aarch64__)
static const unsigned add3[] = {0x8B010000u, 0x8B020000u, 0xD65F03C0u}; // add x0, x0, x1; add x0, x0, x2; ret
static const unsigned twice[] = {0x1E602800u, 0xD65F03C0u};             // fadd d0, d0, d0; ret
#elif defined(__x86_64__)
static const unsigned char add3[] = {0x48, 0x8D, 0x04, 0x37, 0x48, 0x01, 0xD0, 0xC3}; // rax = rdi + rsi + rdx
static const unsigned char twice[] = {0xF2, 0x0F, 0x58, 0xC0, 0xC3};                  // addsd xmm0, xmm0; ret
#endif

static long twelve() { return 12; }
static struct { long (*run)(); } table[2];

int main() {
  char* page = mmap(0, 4096, PROT_READ | PROT_WRITE, MAP_PRIVATE | MAP_ANONYMOUS, -1, 0);
  memcpy(page, add3, sizeof add3);
  memcpy(page + 64, twice, sizeof twice);
  __builtin___clear_cache(page, page + 128);
  mprotect(page, 4096, PROT_READ | PROT_EXEC);
  long (*volatile f)() = (long (*)())page;
  double (*volatile g)() = (double (*)())(page + 64);
  float half = .5f;
  if (f(1L, 2L, 39L) != 42 || f(page, 1L, 2L) != (long)page + 3 || g(half) != 1) return 1;
  long (*with_types)(int, long, long) = f;
  if (with_types(3, 4L, 5L) != 12) return 2;
  long (*volatile without)() = (long (*)(long, long, long))page;
  if (without(6L, 7L, 8L) != 21) return 3;
  table[1].run = (long (*)(long, long, long))page;
  if (table[1].run(6L, 7L, 9L) != 22) return 5;
  f = twelve;
  return f() == 12 ? 0 : 4;
}
