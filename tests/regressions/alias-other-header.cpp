// files: alias-other-header-first.cpp alias-other-header-helper.cpp alias-other-end.cpp alias-other-header-last.cpp
// A name that a header gives to a type is unknown in a file that does not include the header: another header, the file
// itself and the library can use it for something else. A template means the names of its own header everywhere.
#include <cstdlib>

using Num = char[7];

int first_unit();
int other_unit();
bool end_unit();
int last_unit();

int main() {
    const div_t d = div(7, 2);
    const ldiv_t l = ldiv(9, 2);
    if (d.quot != 3 || d.rem != 1 || l.quot != 4 || sizeof(Num) != 7) return 1;
    if (first_unit() != 32 || !other_unit() || !end_unit()) return 2;
    return last_unit() ? 10 + last_unit() : 0;
}
