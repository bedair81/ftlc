// A C program with its own copy of a header that FTLC provides: the enums and structs of the copy count.
#include "linux/mount.h"

int main(void) {
    enum fsconfig_command command = FSCONFIG_SET_STRING;
    struct mount_attr attr = {1, 2};
    return command != 5 || attr.own != 2 || sizeof attr != 16;
}
