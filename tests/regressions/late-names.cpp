// The parts of a declaration that are read at a use look names up at the declaration, not in the class of the use.
enum class Op { A, B };
using T = char;
constexpr int N = 1;
constexpr int one() { return 1; }
template <class X> struct W { static constexpr int v = 1; };
struct Key { int v; };

template <class X, class Y> concept SameSize = sizeof(X) == sizeof(Y);
template <class X> concept Small = sizeof(X) == sizeof(T) && W<X>::v == N && one() == 1;
template <Small X, class Y = T, T n = N> constexpr int free_fn(X, int k = sizeof(T) * N) noexcept(sizeof(T) == 1) {
    return k * n * sizeof(Y);
}
template <Key k> constexpr int key() { return k.v; }
template <class X> struct Partial { static constexpr int v = 0; };
template <class X> requires(sizeof(X) == sizeof(T)) struct Partial<X*> { static constexpr int v = sizeof(T) * N; };
constexpr auto free_lambda = []<class X, class Y = T>(X x, T t) noexcept(N == 1) -> T requires(sizeof(x) == sizeof(T)) {
    return sizeof(t) * sizeof(Y) * sizeof(T) * N;
};
struct Fields {
    int a = sizeof(T) * N, b = a + one();
    int c = [](auto q) { return sizeof(q) * sizeof(T); }(T{});
};

struct Base {
    using Own = char;
    struct Tag { int v; };
    template <Op o> requires(o == Op::A) static constexpr int pick() { return 1; }
    template <Op o> requires(o == Op::B) static constexpr int pick() { return 2; }
    template <Op o> static constexpr int plain() { return int(o); }
    template <T o> static constexpr int width() { return sizeof(o); }
    template <Tag t> static constexpr int tag() { return t.v; }
    template <SameSize<T> X> static constexpr int typed(X) { return 1; }
    static constexpr int abbreviated(SameSize<T> auto) { return 1; }
    template <class X> static constexpr int trailing(X) requires(sizeof(X) == N && W<X>::v == one()) { return 1; }
    template <class X, class Y = T, int n = N * one(), Op o = Op::B, template <class> class Z = W>
    static constexpr int defaults() { return sizeof(Y) * n * int(o) * Z<X>::v; }
    template <class X> static constexpr auto arrow(X) -> T { return 1; }
    template <class X> static constexpr int params(X, T t, int k = sizeof(T) * N * int(Op::B)) { return sizeof(t) * k; }
    static constexpr int argument(int k = sizeof(T) * N * one()) { return k; }
    template <class X> static constexpr int quiet(X) noexcept(sizeof(T) == 1 && N == 1) { return 1; }
    template <class X> using Alias = W<T[N * sizeof(X)]>;
    template <class X> static constexpr int variable = sizeof(T) * N;
    template <class X, class Y = T> requires(sizeof(X) == sizeof(T)) struct Inner { T t; Y y; };
    template <class X> requires(sizeof(X) == sizeof(Own)) static constexpr int own(X, Own o = 1) { return sizeof(o); }
    static constexpr auto lambda = [](auto x) -> Own requires(sizeof(x) == sizeof(Own) * N) { return sizeof(T); };
  private:
    struct Secret { T t; };
    template <class X = Secret> static constexpr int hidden(X = {}) { return sizeof(X); }
  public:
    template <class X = Secret, int n = sizeof(Secret)> static constexpr int secret() {
        return n * hidden() * sizeof(X);
    }
};

#define ALL                                                                                                            \
    (pick<::Op::A>() == 1 && pick<::Op::B>() == 2 && plain<::Op::B>() == 1 && width<1>() == 1                          \
     && tag<Base::Tag{3}>() == 3 && typed('a') && abbreviated('a') && trailing('a') && defaults<int>() == 1            \
     && sizeof(arrow(1)) == 1 && params('a', 1) == 1 && argument() == 1 && noexcept(quiet(1)) && Alias<int>::v == 1    \
     && variable<int> == 1 && sizeof(Inner<char>) == 2 && own('a') == 1 && lambda('a') == 1 && secret() == 1)
#define FREE                                                                                                           \
    (Small<char> && free_fn('a') == 1 && noexcept(free_fn('a')) && key<::Key{1}>() == 1                                \
     && Partial<char*>::v == 1 && free_lambda('a', 1) == 1 && sizeof(free_lambda('a', 1)) == 1                         \
     && noexcept(free_lambda('a', 1)))

#define HIDE                                                                                                           \
    enum class Op { B, A };                                                                                            \
    using T = long long;                                                                                               \
    static constexpr int N = 5;                                                                                        \
    static constexpr int one() { return 9; }                                                                           \
    template <class X> struct W { static constexpr int v = 7; };                                                       \
    struct Key { long a, v; };                                                                                         \
    struct Tag { long a, v; };

struct Derived : Base {
    HIDE
    static constexpr bool in_class = ALL && FREE;
    bool field = ALL && FREE;
    bool in_body() { return ALL && FREE; }
    bool fields() { return Fields{}.a == 1 && Fields{}.b == 2 && Fields{}.c == 1; }
    static bool argument_of(bool b = ALL && FREE) { return b; }
    template <class X> static bool in_template(X) { return ALL && FREE; }
    bool in_lambda() { return [&](auto) { return ALL && FREE; }(1); }
    static_assert(FREE && Fields{}.b == 2);
    char bound[FREE ? 3 : 1];
    static constexpr int uses_own_names = sizeof(T) + N + W<int>::v + int(Op::A);
};
template <class Q> struct DerivedTemplate : Base {
    HIDE
    static constexpr bool in_class = ALL && FREE;
    bool in_body() { return ALL && FREE; }
};
struct Pointer : Base {
    using Op = void (*)();
    int go() { return pick<::Op::B>(); }
};

template <class Q> struct Holder {
    static constexpr T f(int k = sizeof(T) * N) requires(sizeof(Q) == sizeof(T)) { return k; }
    static constexpr int s = sizeof(T) * N;
    struct Part { T t; W<Q> w; };
};
struct First {
    using T = long long;
    using Q = long long;
    static constexpr int v = Holder<char>::f() + Holder<char>::s + sizeof(Holder<char>::Part);
};

// So do constraints that need the class complete, friends and the definitions of member variable templates.
template <class Q> struct Reader;
class Private {
    friend struct Reader<T>;
    static constexpr int v = 3;
};
template <class Q> struct Complete {
    constexpr int f() const requires(sizeof(T) == 1 && sizeof(Complete) > 0) { return 1; }
    constexpr int f() const requires(sizeof(T) != 1 && sizeof(Complete) > 0) { return 2; }
    template <class X> static int defined;
};
template <class Q> template <class X> int Complete<Q>::defined = sizeof(T) * N;
template <class Q> struct Reader {
    using T = long long;
    static constexpr int N = 5;
    static constexpr int f = Complete<int>{}.f(), v = Private::v;
    static int go() { return f + v + Private::v + Complete<int>::defined<int>; }
};

template <class Q> int local_names(Q q) {
    using M = Q;
    auto l = []<class X, class Y = M> requires(sizeof(X) == sizeof(M)) (X x, M m) {
        return sizeof(x) + sizeof(m) + sizeof(Y);
    };
    return l(q, q);
}
struct Friendly {
    using M = char;
    template <class X> friend constexpr int befriended(Friendly, X) requires(sizeof(X) == sizeof(M)) {
        return sizeof(M);
    }
    template <class X> friend constexpr T cast(Friendly, X x) { return T(x); }
    template <class X> friend constexpr int argument(Friendly, X, T t = N) requires(sizeof(X) == sizeof(T)) {
        return sizeof(t);
    }
    template <class X, class Y = T> friend constexpr int parameter(Friendly, X) noexcept(sizeof(T) == 1) {
        return sizeof(Y);
    }
};
#define FRIENDS                                                                                                        \
    (sizeof(cast(Friendly{}, 1)) == 1 && argument(Friendly{}, 'a') == 1 && parameter(Friendly{}, 'a') == 1             \
     && noexcept(parameter(Friendly{}, 'a')))
struct Befriending {
    using T = long long;
    using M = long long;
    static constexpr int N = 5;
    char size[sizeof(cast(Friendly{}, 1))];
    static constexpr bool in_class = FRIENDS && befriended(Friendly{}, 'a') == 1;
    static bool in_body() { return FRIENDS && befriended(Friendly{}, 'a') == 1; }
};

// A lambda's default arguments see the class around the lambda and the names of its block.
constexpr int late() { return 1; }
template <class Q> struct Lambdas {
    static constexpr int N = 7;
    static constexpr int late() { return 8; }
    int generic = [](auto, int y = N) { return y; }(0), plain = [](int, int y = N) { return y; }(0);
    int called = [](auto, int y = late()) { return y; }(0) + [](int, int y = late()) { return y; }(0);
    int nested = [](int) {
        using Three = char[3];
        return [](int, int y = sizeof(Three) + N) { return y; }(0);
    }(0);
    static constexpr auto kept = [](auto, int y = N) { return y; };
    static constexpr auto kept_plain = [](int, int y = N) { return y; };
    template <class X> static constexpr int variable = [](auto, int y = sizeof(X) + N) { return y; }(0);
    template <class X> static constexpr int variable_plain = [](int, int y = sizeof(X) + N) { return y; }(0);
    static inline int inside = [](auto, int y = late()) { return y; }(0);
    static int outside, defined;
    template <class X> int in_body(X) {
        return [](auto, int y = sizeof(X) + N) { return y; }(0) + [](int, int y = sizeof(X) + N) { return y; }(0);
    }
    friend int in_friend(Lambdas) { return [](auto, int y = late()) { return y; }(0); }
};
template <class Q> int Lambdas<Q>::outside = [](auto, int y = late()) { return y; }(0);
template <class Q> int Lambdas<Q>::defined = late() + N;
struct PlainLambdas {
    static constexpr int N = 7, only_here = 9;
    int found = [](auto, int y = only_here) { return y; }(0);
    int generic = [](auto, int y = N) { return y; }(0), plain = [](int, int y = N) { return y; }(0);
};
template <class L> int lambdas() {
    L l;
    if (l.generic != 7 || l.plain != 7 || l.called != 16 || l.nested != 10) return 1;
    if (L::kept(0) != 7 || L::kept_plain(0) != 7 || L::inside != 8 || L::outside != 8 || L::defined != 15) return 2;
    if (L::template variable<char> != 8 || L::template variable_plain<char> != 8) return 3;
    return l.in_body('a') != 16 || in_friend(l) != 8 ? 4 : 0;
}
// So does the default of a lambda's own template parameter.
struct LambdaBase { static constexpr int M = 6; };
template <class Q> struct OwnParameters : LambdaBase {
    static constexpr int N = 4;
    int value = []<int K = N>(int r) { return r + K; }(0), inherited = []<int K = M>(int r) { return r + K; }(0);
    int nested = [](auto a) { return []<int K = N>(int r) { return r + K; }(a); }(1);
    int assigned, called = []<int K = N>() { return K; }.template operator()<>();
    static constexpr auto kept = []<int K = N>(int r) { return r + K; };
    static constexpr auto constrained = []<class T>(T r) requires (sizeof(T) == N) { return r + N; };
    OwnParameters() : assigned([]<int K = N>(int r) { return r + K; }(2)) {}
    int in_body(int q = []<int K = N>(int r) { return r + K; }(3)) {
        return q + []<int K = OwnParameters::N>(int r) { return r + K; }(0);
    }
};
struct Default {
    static constexpr int n = 5;
    int plain = [](int) { return [](int, int y = n) { return y; }(0); }(0);
    int with_this = [this](int) { return [](int, int y = n) { return y; }(0); }(0);
    int generic = [](int) { return [](auto, int y = n) { return y; }(0); }(0);
};
struct UsesParameters {
    static constexpr int N = 60, M = 60, n = 60;
    template <class T> int go() {
        T t;
        if (t.value != 4 || t.inherited != 6 || t.nested != 5 || t.assigned != 6 || t.called != 4) return 1;
        if (T::kept(0) != 4 || T::constrained(1) != 5 || t.in_body() != 11) return 2;
        Default d;
        return d.plain != 5 || d.with_this != 5 || d.generic != 5 ? 3 : 0;
    }
};
struct UsesLambdas {
    static constexpr int N = 50;
    static constexpr int late() { return 50; }
    int field = lambdas<Lambdas<int>>() + Lambdas<int>::kept(0) + Lambdas<int>::kept_plain(0);
};

// The parameter types of a definition outside the class are those of its declaration.
using Char = char;
template <class Q> struct Outside {
    int v;
    constexpr Outside(Char);
    constexpr Outside(long long);
    constexpr int f(Char) const;
    constexpr int f(long long) const;
    static constexpr int s(Char);
    static constexpr int s(long long);
    template <class X> struct Nested {
        constexpr int f(Char) const;
        constexpr int f(long long) const;
    };
};
template <class Q> constexpr Outside<Q>::Outside(Char) : v(1) {}
template <class Q> constexpr Outside<Q>::Outside(long long) : v(2) {}
template <class Q> constexpr int Outside<Q>::f(Char) const { return 1; }
template <class Q> constexpr int Outside<Q>::f(long long) const { return 2; }
template <class Q> constexpr int Outside<Q>::s(Char) { return 1; }
template <class Q> constexpr int Outside<Q>::s(long long) { return 2; }
template <class Q> template <class X> constexpr int Outside<Q>::Nested<X>::f(Char) const { return 1; }
template <class Q> template <class X> constexpr int Outside<Q>::Nested<X>::f(long long) const { return 2; }
struct UsesOutside {
    using Char = long long;
    static constexpr int wide = Outside<int>(1LL).v + Outside<int>(1LL).f(1LL) * 10 + Outside<int>::s(1LL) * 100
                              + Outside<int>::Nested<int>{}.f(1LL) * 1000;
    static constexpr int narrow = Outside<int>('a').v + Outside<int>('a').f('a') * 10 + Outside<int>::s('a') * 100
                                + Outside<int>::Nested<int>{}.f('a') * 1000;
};

int main() {
    Derived d;
    DerivedTemplate<int> t;
    if (!Derived::in_class || !d.field || !d.in_body() || !d.fields() || !Derived::argument_of()) return 1;
    if (!Derived::in_template(1) || !d.in_lambda() || sizeof d.bound != 3) return 2;
    if (Derived::uses_own_names != 8 + 5 + 7 + 1) return 3;
    if (!t.in_class || !t.in_body() || Pointer{}.go() != 2) return 4;
    if (sizeof(Befriending) != 1 || !Befriending::in_class || !Befriending::in_body() || !FRIENDS) return 5;
    if (First::v != 4 || local_names('a') != 3 || befriended(Friendly{}, 'a') != 1) return 6;
    if (lambdas<Lambdas<int>>() || UsesLambdas{}.field != 14) return 7;
    if (PlainLambdas{}.found != 9 || PlainLambdas{}.generic != 7 || PlainLambdas{}.plain != 7) return 8;
    if (UsesParameters{}.go<OwnParameters<int>>()) return 9;
    if (Reader<char>::go() != 8) return 10;
    if (UsesOutside::wide != 2222 || UsesOutside::narrow != 1111) return 11;
}
