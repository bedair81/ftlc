// flags: -Werror=attributes
// expect-error: FTLC does not support the attribute 'transparent_union': ignored [-Werror=attributes]
typedef union __attribute__((aligned(8))) { int* i; float* f; } Pointer __attribute__((transparent_union));
int main(void) { return sizeof(Pointer) != 8; }
