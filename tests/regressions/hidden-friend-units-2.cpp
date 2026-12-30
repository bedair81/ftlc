// part of hidden-friend-units.cpp
#include "hidden-friend-units.hpp"
struct Fn { int operator()(int) const { return 3; } };
namespace N { constexpr Fn f{}, g{}; }
namespace M {
using namespace N;
int call() { return f(0) * 10 + g(0); }
}
template <class T> int adl(T t) { return f(t) * 10 + g(t); }
int (*first())(W);
constexpr Fn h{};
namespace Q {
int outer() { return h(0); }
int (*second())(V);
}
int main() {
    if (M::call() != 33 || adl(W{}) != 12 || first()({}) != 1) return 1;
    return Q::outer() == 3 && Q::second()({}) == 4 ? 0 : 2;
}
