// files: block-extern-const-use.cpp block-extern-const-other.cpp
#include "block-extern-const.h"

namespace opt {
const int WIDTH = 2;
const bool ON = true;
const int COUNT = 7;
const int PLAIN = 9;
const int SPARE = 5;
const int ROWS[2] = {3, 4};
const int* const FIRST = ROWS;
int (*const CALL)(int) = [](int x) { return x + 2; };
int (Table::*const MEMBER)(int) = &Table::next;
const int PAREN = 11;
const int DEFAULT = 13;
}
namespace unit {
const int SAME = 2;
extern const int KEPT = 3;
const int LATE = 3;
}
int same_here() { return unit::SAME; }
#include "block-extern-const-late.h"
