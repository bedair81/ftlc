// flags: -std=c23 -Werror=attributes -Werror=return-type
// <stdnoreturn.h> makes [[noreturn]] a [[_Noreturn]], which FTLC spells with a GNU attribute.
#include <stdlib.h>
#include <stdnoreturn.h>

[[noreturn]] void leave(int status);
[[_Noreturn, gnu::cold]] void leave_too(int status);
noreturn void leave_as_well(int status) { exit(status); }
_Noreturn void leave_last(int status);

static int positive(int n) {
    if (n > 0) return n;
    leave(3);
}
static int small(int n) {
    if (n < 100) return n;
    leave_too(4);
}
static int tiny(int n) {
    if (n < 10) return n;
    leave_last(5);
}

void leave(int status) { exit(status); }
void leave_too(int status) { exit(status); }
void leave_last(int status) { exit(status); }

int main(int argc, char** argv) {
    (void)argv;
    if (positive(argc) != small(argc) || tiny(argc) != argc) leave_as_well(2);
    leave(0);
}
