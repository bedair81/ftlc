// part of block-extern-const-use.cpp
namespace unit {
const int UNRELATED = 2;
const int LATE = 4;
int kept() {
    extern const int KEPT;
    return KEPT + UNRELATED + LATE - 6;
}
}
int kept_elsewhere() { return unit::kept(); }
