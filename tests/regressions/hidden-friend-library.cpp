// A friend that only argument-dependent lookup finds leaves names of the library, and functions of the program, alone.
#include <functional>
#include <utility>
using std::bind;
using std::swap;
using namespace std::placeholders;

struct W {
    int v;
    friend int bind(W w) { return w.v; }
    friend int bind(W w, int n) { return w.v + n; }
    friend bool by(const W&, const W&) { return false; }
};
struct Rotates {
    int v;
    friend int swap(Rotates a, Rotates b, Rotates c) { return a.v * 100 + b.v * 10 + c.v; }
};
struct Adder {
    int base;
    int add(int n) const { return base + n; }
};
int add(int a, int b) { return a + b; }
bool by(int a, int b) { return a < b; }

int main() {
    auto both = bind(add, 1, 2);
    auto second = bind(&add, 10, _1);
    auto member = bind(&Adder::add, Adder{20}, _1);
    auto returns = bind<long>(add, _1, 30);
    if (both() != 3 || second(5) != 15 || member(4) != 24 || returns(3) != 33) return 1;
    if (bind(W{7}) != 7 || bind(W{7}, 2) != 9) return 2;
    Rotates one{1}, two{2};
    swap(one, two);
    if (one.v != 2 || swap(one, two, Rotates{3}) != 213) return 3;
    std::function<long(int, int)> ordered = by;
    std::function<bool(int, int)> same = by;
    return ordered(1, 2) == 1 && !same(2, 1) && !by(W{1}, W{2}) ? 0 : 4;
}
