// flags: -Werror=attributes
// expect-error: FTLC does not support the attribute 'preserve_all': ignored [-Werror=attributes]
extern "C" __attribute__((noinline, __preserve_all__, hot)) int f(int x) { return x; }
int main() { return f(0); }
