// Without <stdio.h> the name belongs to the program.
#include <complex.h>
#include <stddef.h>
#ifdef P_tmpdir
#error P_tmpdir is visible without its header
#endif
static int P_tmpdir = 3;
int main(void) { return P_tmpdir != 3; }
