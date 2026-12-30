// part of call-small-class-defined-later.cpp
#include "call-small-class-defined-later.h"
int DefinedLater::first(Late<int> p, int, int, int, int, int, int) { return p.value; }
