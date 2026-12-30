// part of alias-other-header.cpp
#include "alias-other-header-b.h"
int Count = 3;
enum { Limit = 4 };
int Step() { return 5; }
int other_unit() {
    if (Count + Limit + Step() != 12) return 0;
    Num n = 1.5;
    Class c{3};
    Second s{};
    Enum e = 70000;
    Tag t = Tag::one;
    Box<int> four = 4;
    if (sizeof(List<int>) != 20 || sizeof(Row<int>) != 20 || sizeof(End) != 9) return 0;
    return n == 1.5 && c.id == 3 && sizeof s == 5 && e == 70000 && int(t) == 1 && four == 4 && other() == 16
        && sizeof(Shared) == 4 && function(1, 2) == 40;
}
