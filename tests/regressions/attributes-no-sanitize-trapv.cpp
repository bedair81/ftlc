// flags: -ftrapv -Werror=attributes
// -ftrapv is no sanitizer: GCC and Clang also trap in such a function.
__attribute__((no_sanitize("undefined"))) int next(int x) { return x + 1; }
int main() { return next(-1); }
