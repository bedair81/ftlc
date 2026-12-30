// part of alias-other-header.cpp
#include "alias-other-header-a.h"
int first_unit() { return plain() + sizeof(Second) + sizeof(Shared); }
