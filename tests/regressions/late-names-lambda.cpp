// The template parameters of a lambda and their defaults look names up around the lambda, not where it is called.
#include <concepts>
#include <functional>
using T = char;
constexpr int N = 1;
template <class X> struct W { static constexpr int v = 1; };
struct Key {
    int v;
    bool operator==(const Key&) const = default;
};

// Each is used first in `Uses`, whose names differ.
auto type = []<class X, class Y = T>(X) { return int(sizeof(Y)); };
auto nested_type = []<class X, class Y = W<T>>(X) { return Y::v; };
auto class_value = []<Key k = Key{3}>(int) { return k.v; };
auto given_class = []<Key k>(int) { return k.v; };
auto value = []<T n = sizeof(T) * N>(int) { return int(sizeof(n)) + n; };
auto trailing = [](auto x) requires(sizeof(T) == N) { return int(sizeof(x)); };
auto recursive = []<class X>(this auto self, X x, int n) -> int { return n ? self(x, n - 1) + int(sizeof(T)) : 0; };

// The names of the block and the template around a lambda.
auto block() {
    using M = char;
    enum { K = 2 };
    return []<M n, class X = M, int k = K>(int) { return int(sizeof(n) + sizeof(X)) * 10 + k; };
}
template <class Q> struct Holder {
    using Own = Q;
    static constexpr auto value = []<Q n, class X = Own>(int) { return int(sizeof(n) * 10 + sizeof(X)); };
};
template <class Q> auto pack() {
    return []<class... X, class Y = Q>(X... x) requires(std::same_as<X, Q> && ...) {
        return int(sizeof(Y) + sizeof...(x));
    };
}

// A template parameter hides such a name, from its own declaration on.
using X = char;
auto hides() {
    using X = short;
    using Y = short;
    enum { K = 2 };
    return []<class Z = X, class X = int, class Y = X, int K = 5>(X) {
        return int(sizeof(Z) * 100 + sizeof(Y) * 10) + K;
    };
}
auto twice() {
    return []<class A, class B = X>(A) {
        using X = short;
        return []<class C, class D = B, class E = X, class F = A>(C) {
            return int(sizeof(D) * 100 + sizeof(E) * 10 + sizeof(F));
        };
    };
}

// It may do so where a default argument is read, too.
auto hides_in_default() {
    using X = char;
    constexpr int n = 4;
    return []<class X, int n = 2>(X, int size = sizeof(X), int own = n) { return size * 10 + own; };
}

// The defaults can name the variables around the lambda, without a capture.
int y = 1;
template <class... Q> int variables(short x, Q... q) {
    short y = 3;
    auto plain = []<class A = decltype(x), int S = sizeof(y)>(int) { return int(sizeof(A)) * 10 + S; };
    auto captured = [&]<class A, class R = decltype(A{} + y)>(A a) -> R { return a + x + y; };
    auto packs = []<int S = sizeof...(q), class... A>(A...) { return S; };
    auto nested = [=]<class A>(A) { return []<class B = decltype(y)>(int) { return int(sizeof(B)); }(1); };
    return plain(1) * 1000 + captured(2) * 100 + packs(1) * 10 + nested(1) + (y - 3);
}

template <class T> struct Uses {
    static constexpr int N = 50;
    using M = long long;
    using Own = long long;
    using X = double;
    using Y = double;
    template <class Q> struct W { static constexpr int v = 7; };
    struct Key { long a, v; };
    int around() {
        if (type(1) != 1 || nested_type(1) != 1 || class_value(1) != 3 || value(1) != 2) return 1;
        if (given_class.template operator()<{4}>(1) != 4 || trailing(1) != 4 || recursive('a', 3) != 3) return 2;
        if (type.template operator()<int>(1) != 1 || std::function<int(int)>(type)(1) != 1) return 3;
        int (*pointer)(long) = type;
        return pointer(1) != 1 ? 4 : 0;
    }
    int inside() {
        constexpr int K = 100;
        if (block().template operator()<3>(1) != 22 || Holder<short>::value.template operator()<3>(1) != 22) return 5;
        if (pack<short>()(short(1), short(2)) != 4) return 6;
        int (*pointer)(long) = hides();
        if (hides()('a') != 215 || pointer(1) != 285 || twice()(1)('a') != 124) return 7;
        if (hides_in_default()(1L) != 82 || variables(1, 'a', 2, 3L) != 22632) return 8;
        return K != 100;
    }
};

int main() {
    using M = long long;
    using X = double;
    Uses<long long> uses;
    if (int bad = uses.around()) return bad;
    if (int bad = uses.inside()) return bad;
    return block().operator()<3>(1) != 22 || hides()('a') != 215 ? 9 : 0;
}
