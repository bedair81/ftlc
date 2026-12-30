// What a default argument of a lambda can name without using its value: captured variables, and for a generic lambda
// all variables around it and init-captures. A template parameter hides such a variable, also from the captures of the
// body.
#include <type_traits>
#include <typeinfo>
#include <vector>

int k = 'a';
template <class T> int in_template(T t) {
    T v = t;
    auto l = [v](auto x, int n = sizeof(v)) { return n + int(x) + int(v); };
    return l(1);
}
template <class... T> int packs(T... t) {
    auto l = [t...](auto x, int n = (int(sizeof(t)) + ...)) { return n * 10 + int(x); };
    return l(1);
}
struct Member {
    int m = 4;
    int f() {
        short q = 1;
        return [q, this](auto x, int n = sizeof(q)) { return n + m + int(q) + x; }(1);
    }
};
static int plain(short a, int n = noexcept(a + 1), int s = std::vector<decltype(a)>(3).size()) { return n * 10 + s; }

int main() {
    short k = 2;
    constexpr int c = 1;
    auto init = [c = short(3)](auto x, int n = sizeof(c)) { return n + c + x; };
    if (init(1) != 6) return 1;
    auto by_ref = [&k](auto x, int n = sizeof(k), bool b = noexcept(k + 1)) { return n + k + x + b; };
    if (by_ref(1) != 6) return 2;
    auto header = [=]<class T, class U = decltype(k)>(T x, int n = std::vector<decltype(k)>(4).size()) {
        return n * 10 + int(sizeof(U)) + k + x;
    };
    if (header(1) != 45) return 3;
    if (in_template(short(5)) != 8 || in_template(5.0) != 14) return 4;
    if (packs(short(1), 'a', 2) != 71 || Member{}.f() != 8 || plain(1) != 13) return 5;

    auto value = [&]<int k = 2>(int a, int b = k) { return a * 10 + b + k; };
    auto constant = [&]<int c>(std::integral_constant<int, c>) { return c; };
    if (value(1) != 14 || constant(std::integral_constant<int, 9>{}) != 9) return 6;
    auto hidden = [&]<int k = 2>(int a, int b = int(sizeof(k)) + k) { return a * 10 + b + k; };
    if (hidden(1) != 18) return 7;
    auto others = [k](auto x, int n = requires { k + 1; } ? 4 : 9, int a = __alignof__(k),
                      bool b = typeid(k) == typeid(short), bool s = __is_same(__typeof__(k), short)) {
        return n * 1000 + a * 100 + b * 10 + s + k * x;
    };
    if (others(0) != 4211) return 8;
    auto not_generic = [k](int x, int n = requires { k + 1; } ? 4 : 9, int a = __alignof__(k),
                           bool b = typeid(k) == typeid(short), bool s = __is_same(__typeof__(k), short)) {
        return n * 1000 + a * 100 + b * 10 + s + k * x;
    };
    if (not_generic(0) != 4211) return 9;
    short T = 1;
    auto type = [&]<class T>(T a) {
        T b = a;
        return int(sizeof(b));
    };
    return type(1.0) == 8 ? T - 1 : 10;
}
