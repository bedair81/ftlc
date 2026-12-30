// A hidden friend called bind, declared before or after the program's own function of that name.
#include <functional>
struct Before { friend int bind(Before) { return 1; } };
int bind(int a, int b) { return a + b; }
struct After { friend int bind(After) { return 2; } };
namespace only_friend {
struct W { friend int bind(W) { return 3; } };
int sum(int a, int b) { return a + b; }
int bound() { return std::bind(sum, 1, std::placeholders::_1)(4); }
}

int main() {
    if (bind(1, 2) != 3 || bind(Before{}) != 1 || bind(After{}) != 2) return 1;
    return only_friend::bound() != 5 || bind(only_friend::W{}) != 3 ? 2 : 0;
}
