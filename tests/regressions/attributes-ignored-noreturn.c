// flags: -std=c23 -Werror=attributes
// expect-error: FTLC does not support the attribute '_Noreturn': ignored [-Werror=attributes]
#include <stdnoreturn.h>
[[gnu::noreturn]] void leave(int status);
int main(void) { return 0; }
