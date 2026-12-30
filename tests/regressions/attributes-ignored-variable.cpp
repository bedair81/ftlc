// flags: -Werror=attributes
// expect-error: FTLC does not support the attribute 'not_an_attribute': ignored [-Werror=attributes]
struct S { int x __attribute__((aligned(8), not_an_attribute(1, "x"))); };
int main() { return S{}.x; }
