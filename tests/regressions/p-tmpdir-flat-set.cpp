// Of the containers of C++23, <flat_set> does not include <stdio.h>, so the name belongs to the program.
#include <flat_set>
static int P_tmpdir = 3;
int main() { return P_tmpdir != 3 || !std::flat_set<int>{}.empty(); }
