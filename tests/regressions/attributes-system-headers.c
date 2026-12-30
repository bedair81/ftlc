// flags: -I/usr/include -Werror=attributes
// Naming the directory of the system headers does not make their attributes the program's.
#include <pthread.h>
int main(void) { return 0; }
