// part of alias-other-header.cpp
#include "alias-other-header-a.h"
int last_unit() {
    if (sizeof(Count) + sizeof(Limit) + sizeof(Step) != 6 || sizeof(List) != 18) return 5;
    if (sizeof(Row<char>) != 5 || sizeof(End) != 9) return 6;
    Num n = 1;
    div_t d = 2;
    ldiv_t l{3};
    Class c{{1, 2, 3}};
    Box<int> p = nullptr;
    Holder<int> h{1, 2};
    if (sizeof n != 2 || sizeof(N::Item) != 1 || sizeof d != 1 || sizeof l != 1 || c.q[2] != 3 || p) return 1;
    if (plain() != 16 || function(1) != 22 || parameter(1) != 4464 || argument(1) != 2) return 2;
    if (constrained(n) != 1 || constrained(1) != 2 || sizeof(Same<int>) != 2) return 3;
    if (h.member() != 3 || sizeof h != 8 || lambda(1) != 2) return 4;
    return 0;
}
