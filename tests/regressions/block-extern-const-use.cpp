// files: block-extern-const-other.cpp block-extern-const-defs.cpp
#include "block-extern-const.h"

namespace opt {
const int WIDTH = 3;
extern const int SPARE;
}
namespace unit {
const int SAME = 1;  // no block-scope declaration, so each file has its own
const int KEPT = 1;  // the declaration comes later and means this one
int kept_here() {
    extern const int KEPT;
    return KEPT;
}
int parameter(const int UNRELATED) {
    extern int count(const int UNRELATED);
    return UNRELATED;
}
const int UNRELATED = 1;
}
int same_here();
int kept_elsewhere();

int main() {
    if (int bad = check()) return bad;
    if (opt::SPARE != 5 || opt::WIDTH != 3) return 5;
    if (unit::SAME != 1 || same_here() != 2) return 6;
    if (unit::kept_here() != 1 || kept_elsewhere() != 3) return 7;
    return unit::parameter(unit::UNRELATED) - 1;
}
