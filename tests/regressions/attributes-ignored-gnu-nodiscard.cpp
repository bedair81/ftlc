// flags: -Werror=attributes
// expect-error: FTLC does not support the attribute 'nodiscard': ignored [-Werror=attributes]
[[gnu::nodiscard]] int f(int x) { return x; }
int main() { return f(0); }
