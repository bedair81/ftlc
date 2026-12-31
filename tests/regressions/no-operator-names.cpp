// flags: -Dbitor=either -foperator-names -fno-operator-names
// With -fno-operator-names the other spellings of the operators are ordinary names, also for -D.
#include <algorithm>
#include <cstring>
struct Emitter {
    int code = 0;
    void and_(int v) { code &= v; }
    void and(int v) { code &= v; }
    void or(int v) { code |= v; }
    void xor(int v) { code ^= v; }
    int not() const { return ~code; }
};
int either() { return 5; }
int main() {
    Emitter e;
    e.or(6), e.and(3), e.xor(8);
    int bitand = e.not(), compl = 0, not_eq[2] = {3, 1}, copy[2];
    std::sort(not_eq, not_eq + 2);
    memcpy(copy, not_eq, sizeof copy);
    return bitand == ~10 && !compl && copy[0] == 1 && copy[1] == 3 && bitor() == 5 ? 0 : 1;
}
