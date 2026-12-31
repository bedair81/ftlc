// expect-error: operands to '?:' convert to each other's types
// Each operand converts to the type of the other, here to an xvalue.
#include <utility>
static int n;
struct Both {
    Both(int) {}
    operator int&&() const { return std::move(n); }
};
int main(int argc, char**) {
    int i = 1;
    Both both(1);
    return argc ? both : std::move(i);
}
