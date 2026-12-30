// flags: -fsanitize=undefined -Werror=attributes
// expect-error: FTLC does not support the attribute 'no_sanitize_undefined': ignored [-Werror=attributes]
__attribute__((no_sanitize_undefined)) unsigned hash(int x) { return x * 31; }
int main() { return hash(0); }
