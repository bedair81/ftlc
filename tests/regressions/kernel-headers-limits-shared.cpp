// files: kernel-headers-limits-shared-b.cpp
// One of the two branches in the header stays in a program with several files.
#include "kernel-headers-limits-shared.h"
long other();
int main() { return arg_max() != 131072 || other() != 131072; }
