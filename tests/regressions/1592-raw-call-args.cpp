// Machine code made at run time takes more than five integer arguments, on the stack too, and returns references.
#include <functional>
#include <stdint.h>
#include <string.h>
#include <sys/mman.h>

#if defined(__aarch64__)
static const uint32_t sixth[] = {0xAA0503E0u, 0xD65F03C0u};             // mov x0, x5; ret
static const uint32_t tenth[] = {0xF94007E0u, 0xD65F03C0u};             // ldr x0, [sp, 8]; ret
static const uint32_t last[] = {0xF9401BE0u, 0xD65F03C0u};              // ldr x0, [sp, 48]; ret
static const uint32_t first[] = {0xD65F03C0u};                          // ret, for x0
static const uint32_t mixed[] = {0x9E6200A0u, 0x1E672800u, 0xD65F03C0u}; // scvtf d0, x5; fadd d0, d0, d7; ret
#elif defined(__x86_64__)
static const unsigned char sixth[] = {0x4C, 0x89, 0xC8, 0xC3};          // mov rax, r9; ret
static const unsigned char tenth[] = {0x48, 0x8B, 0x44, 0x24, 0x20, 0xC3}; // mov rax, [rsp + 32]; ret
static const unsigned char last[] = {0x48, 0x8B, 0x44, 0x24, 0x48, 0xC3}; // mov rax, [rsp + 72]; ret
static const unsigned char first[] = {0x48, 0x89, 0xF8, 0xC3};          // mov rax, rdi; ret
static const unsigned char mixed[] = {0xF2, 0x49, 0x0F, 0x2A, 0xC1, 0xF2, 0x0F, 0x58, 0xC7, 0xC3};
                                                                        // cvtsi2sd xmm0, r9; addsd xmm0, xmm7; ret
#endif

static long sum(long a, long b, long c, long d, long e, long f) { return a + b + c + d + e + f; }

int main() {
  char* page = (char*)mmap(nullptr, 4096, PROT_READ | PROT_WRITE, MAP_PRIVATE | MAP_ANONYMOUS, -1, 0);
  char* end = page;
  auto put = [&](const auto& code) {
    void* at = memcpy(end, code, sizeof code);
    end += 64;
    return at;
  };
  void *p6 = put(sixth), *p10 = put(tenth), *p15 = put(last), *p1 = put(first), *pm = put(mixed);
  __builtin___clear_cache(page, end);
  mprotect(page, 4096, PROT_READ | PROT_EXEC);

  long (*volatile six)(long, long, long, long, long, long) = reinterpret_cast<decltype(+six)>(p6);
  if (six(1, 2, 3, 4, 5, 60) != 60) return 1;
  six = sum;
  if (six(1, 2, 3, 4, 5, 60) != 75) return 2;
  using Narrow = int (*)(char, short, int*, bool, long, uint8_t);
  if (reinterpret_cast<Narrow>(p6)(1, 2, nullptr, true, 5, 200) != 200) return 3;
  using Ten = long (*)(int, int, int, int, int, int, long, long, long, long);
  if (reinterpret_cast<Ten>(p10)(1, 2, 3, 4, 5, 6, 7, 8, 9, -10) != -10) return 4;
  using Fifteen = long (*)(int, int, int, int, int, int, long, long, long, long, long, long, long, long, long);
  if (reinterpret_cast<Fifteen>(p15)(1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15) != 15) return 5;
  using Mixed = double (*)(double, long, double, long, double, long, double, long, double, long, double, long, double,
                           double);
  if (reinterpret_cast<Mixed>(pm)(1, 1, 2, 2, 3, 3, 4, 4, 5, 5, 6, 6, 7, .5) != 6.5) return 6;
  int object = 7;
  int& same = reinterpret_cast<int& (*)(int&)>(p1)(object);
  if (&same != &object || ++same != 8) return 7;
  auto other = reinterpret_cast<void (*)()>(p6);
  if (reinterpret_cast<long (*)(long, char, long, long, long, long)>(other)(1, 2, 3, 4, 5, 61) != 61) return 10;
  std::function<long(long)> held = reinterpret_cast<long (*)(long)>(p1);
  if (held(42) != 42) return 8;
  std::move_only_function<long(long, long, long, long, long, long)> held_six =
      reinterpret_cast<long (*)(long, long, long, long, long, long)>(p6);
  if (held_six(1, 2, 3, 4, 5, 62) != 62) return 11;
  int (*copied)(int, int, int, int, int, int);
  memcpy(&copied, &p6, sizeof copied);
  if (copied(1, 2, 3, 4, 5, 63) != 63) return 12;
  held = nullptr;
  try {
    held(42);
  } catch (const std::bad_function_call&) {
    return 0;
  }
  return 9;
}
