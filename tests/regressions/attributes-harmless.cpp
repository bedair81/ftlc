// flags: -Werror=attributes
#include <stdarg.h>
#include <stdio.h>

#define HIDDEN __attribute__((__visibility__("hidden")))

__attribute__((hot, flatten)) HIDDEN int fast(int x) { return x + 1; }
__attribute__((cold, noinline, no_stack_protector, no_sanitize("undefined"))) int slow(int x) { return x + 2; }
[[gnu::always_inline, gnu::const]] inline int both(int x) { return x * 2; }
[[using gnu: pure, nothrow, noinline]] int listed(int x) { return x - 1; }
[[nodiscard, gnu::noinline]] int& mixed(int& x [[clang::lifetimebound]]);
int& mixed(int& x) { return x; }
__attribute__((format(printf, 1, 2), nonnull(1), annotate("log"))) int text(const char* f, ...) {
    char b[32];
    va_list ap;
    va_start(ap, f);
    int n = vsnprintf(b, sizeof b, f, ap);
    va_end(ap);
    return n;
}
#ifndef __clang__
__attribute__((optimize("O2"), noipa, access(read_only, 1))) int gcc_only(const int* p) { return *p; }
__attribute__((no_stack_limit)) int unlimited(int x);
int unlimited(int x) { return x; }
struct __attribute__((no_randomize_layout)) Ordered {
    int a, b;
};
#else
__attribute__((optnone, noinline)) int gcc_only(const int* p) { return *p; }
#endif

struct __attribute__((packed, may_alias, warn_unused)) Packed {
    char c;
    int i __attribute__((aligned(2)));
};
struct __attribute__((abi_tag("v2"))) Tagged {
    int x;
};
struct [[gsl::Owner(int)]] Owner {
    [[no_unique_address]] struct {} none;
    int x;
};
typedef int Vec4 __attribute__((vector_size(16)));
__attribute__((used, section("attrs"))) int placed = 3;
template <class T> __attribute__((unused, noinline)) T twice(T t) { return t + t; }

#ifndef __clang__
__attribute__((no_sanitize_coverage)) int uncounted(int x) { return x; }
#else
__attribute__((min_vector_width(128))) int uncounted([[clang::callback(1)]] int x);
int uncounted(int x) { return x; }
#endif

#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Wattributes"
__attribute__((not_an_attribute)) int silenced(int x [[gnu::not_an_attribute]]) { return x; }
#pragma GCC diagnostic pop

#if __has_attribute(preserve_all) && !defined(__clang__)
#error preserve_all is not implemented
#endif

int main(int argc, char**) {
    int n = 0;
    switch (argc) {
        case 1: n += fast(1); __attribute__((fallthrough));
        case 2: n += slow(1); [[fallthrough]];
        default: n += both(2);
    }
    if (n) [[likely]] n += listed(1) + mixed(argc) / argc;
    [[maybe_unused]] Vec4 v = {1, 2, 3, 4};
    auto add = [](int a) __attribute__((noinline)) { return a + 1; };
    n += text("%d", 10) + gcc_only(&placed) + twice(1) + add(0) + silenced(1) + uncounted(1) + Tagged{1}.x + v[3];
    return sizeof(Packed) != 6 || sizeof(Owner) != 4 || n != 2 + 3 + 4 + 0 + 1 + 2 + 3 + 2 + 1 + 1 + 1 + 1 + 4;
}
