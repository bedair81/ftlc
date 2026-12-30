// flags: -Werror=attributes
// expect-error: FTLC does not support the attribute 'preserve_most': ignored [-Werror=attributes]
[[gnu::noinline, clang::preserve_most]] int f(int x) { return x; }
int main() { return f(0); }
