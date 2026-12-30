// A friend defined only in its class is found by argument-dependent lookup, and by nothing else.
#include <algorithm>
#include <cmath>
#include <cstdio>
#include <iterator>
#include <type_traits>
#include <utility>

static int failures;
#define CHECK(x) ((x) ? void() : void((std::printf("line %d: %s\n", __LINE__, #x), ++failures)))

struct Fn {
    template <class... T> constexpr int operator()(const T&...) const { return 42; }
};
constexpr Fn f{}, g{};
int counter = 5;
int plus_one(int x) { return x + 1; }
int (*pointer)(int) = plus_one;
struct Type { int v; Type(int a) : v(a) {} };
template <class T> struct Box { T v; };
template <class T> constexpr int size_var = sizeof(T);
template <class T> concept Four = sizeof(T) == 4;
enum { constant = 9 };
int function(int) { return 7; }
template <class T> int function_template(T*) { return 8; }

namespace N {
struct W {
    friend int f(const W&) { return 1; }
    template <class T> friend int g(const W&, T) { return 1; }
    friend int counter(W) { return 1; }
    friend int pointer(W) { return 1; }
    friend int Type(W) { return 1; }
    friend int Box(W) { return 1; }
    friend int size_var(W) { return 1; }
    friend int Four(W) { return 1; }
    friend int constant(W) { return 1; }
    friend int function(W) { return 1; }
    friend int function_template(W) { return 1; }
    friend int only(W) { return 1; }
    friend int only(W, int) { return 2; }
    template <class T> friend int only(W, T*) { return 3; }
    int member() { return f(0) + f(*this); }
};
template <class T> struct C {
    friend int f(const C&) { return sizeof(T); }
    friend int of_template(const C&) { return sizeof(T); }
};

int calls() { return f(0) + f(W{}) + g(W{}, 0) + f(C<char>{}); }
int values() {
    auto copy = f;
    return copy(1) + (f)(2) + (&f)->operator()(3);
}
template <class T> int dependent(const T& t) { return f(t); }
template <class T> auto in_signature(const T& t) -> decltype(f(t)) { return f(t); }
static_assert(requires { f(1); } && std::is_same_v<decltype(f), const Fn>);
int others() {
    counter += 2;
    ::Box<int> qualified{3};
    Box<int> box{4};
    return counter + pointer(1) + Type(3).v + box.v + qualified.v + size_var<char> + Four<int> + constant;
}
int functions() {
    int x = 0;
    return function(0) * 1000 + function(W{}) * 100 + function_template(&x) * 10 + function_template(W{});
}
}

// Found by argument-dependent lookup.
template <class T> int adl(const T& t) { return only(t); }
struct Derived : N::W {};
struct Global {
    friend int global_only(const Global*) { return 4; }
    friend Global max(Global, Global) { return {}; }
    friend int fabs(Global) { return 5; }
    friend bool operator<(const Global&, const Global&) { return false; }
    friend int operator%(Global, int) { return 6; }
};

// A second class with the same friend, and none of them at namespace scope.
namespace Two {
struct B;
struct A { friend int f(const A&, const B*); friend int both(const A*, const B*); };
struct B { friend int f(const A&, const B*) { return 1; } friend int both(const A*, const B*) { return 2; } };
int object() { return f(A{}, nullptr); }
int friends() { return both(nullptr, static_cast<B*>(nullptr)); }
}

// A declaration at namespace scope makes the friend visible from there on.
namespace Visible {
struct W {
    W(int = 0) {}
    friend int f(W) { return 1; }
    friend int g(W);
};
int before() { return f(0) + g(0); }
template <class> int before_template() { return f(0); }
int in_block() {
    int r;
    { int f(W); r = f(0); }
    return r + f(0);
}
int f(W);
int g(W) { return 2; }
int after() { return f(0) * 10 + g(0); }
int (*address)(W) = f;
}

// A visible function next to friends of the same name: only it has a value.
namespace Mixed {
struct W { friend int h(W) { return 1; } };
int h(int) { return 3; }
struct V { friend int h(V) { return 2; } };
template <class R, class A> int call(R (*p)(A)) { return p(0); }
int values() {
    auto p = h;
    auto q = &Mixed::h;
    return p(0) * 1000 + q(0) * 100 + call(h) * 10 + call(&h);
}
}

// The same with the function first, in the places that take a function's address or test it.
namespace Before {
bool lt(int a, int b) { return a < b; }
struct W {
    friend bool lt(W, W) { return false; }
    friend bool lt(W, int) { return false; }
};
struct Wrapper {
    bool (*p)(int, int);
    Wrapper(bool (*q)(int, int)) : p(q) {}
};
template <class F> bool call(F p) { return p(1, 2); }
template <bool (*P)(int, int) = lt> bool pointer() { return P(1, 2); }
template <auto P> bool deduced() { return P(1, 2); }
template <class T> bool dependent(T a) {
    auto p = lt;
    return p(a, 2) && (lt)(a, 2) && lt(a, 2);
}
bool values(bool c) {
    bool (*q)(int, int) = c ? lt : nullptr;
    bool b = lt;
    bool (&r)(int, int) = lt;
    auto lambda = [] { return lt; };
    Wrapper w = lt;
    if (!lt) return false;
    if (lt) c = q(1, 2) && b && r(1, 2) && lambda()(1, 2) && w.p == q;
    return c && (*lt)(1, 2) && lt != nullptr && q == lt && &lt == q && reinterpret_cast<unsigned long>(&lt)
        && (void*)lt && static_cast<bool (*)(int, int)>(lt) == q && call(lt) && call(&lt) && pointer() && pointer<lt>()
        && deduced<lt>() && deduced<&lt>() && dependent(1);
}
}

// In a block, too.
namespace Block {
struct W {
    W(int = 0) {}
    friend int f(W) { return 1; }
};
int f(long) { return 2; }
int from_using() {
    using Before::lt;
    auto p = lt;
    using Block::f;
    auto q = f;
    return p(1, 2) * 10 + q(0);
}
int declared() {
    int f(W);
    auto p = f;
    return p(0) * 10 + [] { return f(0); }();
}
}

// A class or enumeration may have the friend's name.
namespace Types {
struct W {
    friend int A(W) { return 1; }
    friend int B(W) { return 2; }
    friend int C(W) { return 3; }
    template <class T> friend int D(W, T) { return 4; }
};
struct A { int v = 5; };
enum B { b = 6 };
struct C;
struct C { int v = 7; };
struct D { int v = 8; };
A a;
B e = b;
C before;
D d;
int C(W);
struct C after;
int (*c)(W) = C;
int sum() { return a.v + e + before.v + after.v + d.v + c({}) + C(W{}); }
}

namespace Outer {
constexpr Fn h{};
namespace Middle {
struct V { friend int h(V) { return 1; } };
namespace Inner {
struct W { friend int h(W) { return 1; } };
int nested() { return h(0) + h(W{}) + h(V{}); }
}
}
}
namespace Library {
constexpr Fn object{};
int func(int) { return 5; }
}
namespace Directive {
struct W {
    friend int object(W) { return 1; }
    friend int func(W) { return 1; }
};
using namespace Library;
int directive() { return object(0) + object(W{}) + func(0) + func(W{}); }
}
// A using-directive for the namespace of the friends does not make them visible either.
namespace Nominated {
struct W {
    friend int seen(W) { return 1; }
    friend int seen(int) { return 2; }
    friend int elsewhere(int) { return 3; }
    friend int overload(W) { return 6; }
    friend int overload(int) { return 7; }
};
template <class T> int overload(T*) { return 8; }
}
namespace AlsoNominated {
int elsewhere(long) { return 4; }
int overload(long) { return 9; }
}
namespace Both {
using namespace Nominated;
using namespace AlsoNominated;
}
int seen(long) { return 5; }
int nominated() {
    using namespace Nominated;
    using namespace AlsoNominated;
    if (overload(0) != 9 || overload(W{}) != 6 || overload("") != 8 || Both::overload(0) != 9) return 0;
    return seen(0) * 100 + seen(W{}) * 10 + elsewhere(0);
}
namespace Declaration {
struct W {
    friend int object(W) { return 1; }
    friend int func(W) { return 1; }
};
using Library::func;
int declaration() {
    using Library::object;
    return object(0) + object(W{}) + func(0) + func(W{});
}
}

namespace Operators {
struct Z { int v; };
}
int operator+(Operators::Z a, int b) { return a.v + b; }
namespace Operators {
struct W {
    friend int operator+(W, int) { return 1; }
    friend int operator~(W) { return 2; }
    friend bool operator==(W, int x) { return x == 3; }
};
using ::operator+;
int plus() { return Z{4} + 1; }
int hidden() { return W{} + 1; }
}

// The shape of range-v3's iter_move: an object declared after templates that call its name, which is also the name of
// friends in templates and in the library's iterators.
std::reverse_iterator<int*> library_friend;
namespace Cpo {
namespace _ {}
using namespace _;
namespace detail {
template <class T> decltype(iter_move(std::declval<T>())) try_adl(int);
template <class T> void try_adl(long);
template <class T> constexpr bool has_adl = !std::is_void_v<decltype(detail::try_adl<T>(0))>;
struct Take {
    template <class I, class = std::enable_if_t<has_adl<I&>>>
    constexpr auto operator()(I&& i) const -> decltype(iter_move(i)) { return iter_move(i); }
    template <class I, class = std::enable_if_t<!has_adl<I&>>, class = void>
    constexpr auto operator()(I&& i) const -> decltype(std::move(*i)) { return std::move(*i); }
};
}
namespace _ { inline constexpr detail::Take iter_move{}; }
namespace detail {
template <class T> struct Inner {
    T* p;
    friend decltype(auto) iter_move(const Inner& i) { return Cpo::iter_move(i.p); }
};
template <class T> struct Iterator { T* p; Inner<T>& operator*() const; };
template <class I> using Taken = decltype(iter_move(std::declval<I&>()));
static_assert(std::is_same_v<Taken<int*>, int&&>);
static_assert(std::is_same_v<Taken<Inner<int>>, int&&>);
static_assert(std::is_same_v<Taken<Iterator<int>>, Inner<int>&&>);
}
}

// A member of a dependent base is not found by its plain name, so a call finds the friend.
namespace Dependent {
struct Item {
    int id;
    friend int key(const Item& i) { return i.id; }
    friend int field(const Item& i) { return i.id + 1; }
    friend void swap(Item& a, Item& b) { a.id = b.id = 40; }
};
struct Store {
    int field = 0;
    static int key(const Item&) { return -1; }
    void swap(Item&, Item&) const {}
};
template <class Base> struct Indexed : Base {
    int first, second = key(Item{2});
    Indexed() : first(key(Item{1})) {}
    int sum(int extra = key(Item{4})) const {
        auto nested = [this](const auto& i) { return key(i); };
        return first + second + extra + nested(Item{8}) + field(Item{15}) + out_of_class();
    }
    int out_of_class() const;
    int swapped() const {
        Item a{1}, b{2};
        swap(a, b);
        return a.id;
    }
    friend int from_friend(const Indexed&) { return key(Item{3}); }
};
template <class Base> int Indexed<Base>::out_of_class() const { return key(Item{32}); }
struct Direct : Store {
    int own() const { return key(Item{5}); }
};
}

// A braced argument has no associated classes.
namespace Braces {
struct W {
    W(int = 0) {}
    friend int f(int, W) { return 1; }
    friend int g(std::initializer_list<int>) { return 1; }
};
static int f(long, long) { return 2; }
static int g(std::initializer_list<long>) { return 2; }
static int calls() { return f(0, {}) * 10 + g({1, 2}); }
}

// The friend stays hidden beside a function template of its name.
namespace Beside {
namespace Template {
template <class T> int f(T*) { return 7; }
template <class T> int g(T) { return 1; }
struct W {
    friend int f(int) { return 5; }
    friend int g(W) { return 2; }
};
static int (*const chosen)(W) = g;
}
namespace Other { static int f(long) { return 3; } }
namespace Through {
using namespace Template;
using namespace Other;
}
static int f(long) { return 1; }
template <int (*F)(Template::W)> static int run() { return F({}); }
static int calls() {
    using namespace Template;
    return f(1) * 1000 + Through::f(1) * 100 + chosen({}) * 10 + run<Template::g>();
}
}

int main() {
    CHECK(N::calls() == 4 * 42);
    CHECK(N::values() == 3 * 42);
    CHECK(f(N::W{}) == 42);
    CHECK(N::W{}.member() == 2 * 42);
    CHECK(N::dependent(1) == 42 && N::dependent(N::W{}) == 42 && N::in_signature(N::W{}) == 42);
    CHECK(N::others() == 7 + 2 + 3 + 4 + 3 + 1 + 1 + 9);
    CHECK(N::functions() == 7181);

    int x = 0;
    Global global;
    CHECK(only(N::W{}) == 1 && only(N::W{}, 0) == 2 && only(N::W{}, &x) == 3 && only(Derived{}) == 1);
    CHECK(adl(N::W{}) == 1 && of_template(N::C<short>{}) == 2);
    CHECK(global_only(&global) == 4 && fabs(global) == 5 && global % 1 == 6);
    static_assert(std::is_same_v<decltype(max(global, global)), Global>);

    CHECK(Two::object() == 42 && Two::friends() == 2);
    CHECK(Visible::before() == 2 * 42 && Visible::before_template<int>() == 42);
    CHECK(Visible::in_block() == 43 && Visible::after() == 12 && Visible::address(0) == 1 && Visible::f(0) == 1);
    CHECK(Mixed::values() == 3333 && h(Mixed::W{}) == 1 && h(Mixed::V{}) == 2);

    CHECK(Before::values(true));
    CHECK(Block::from_using() == 12 && Block::declared() == 11);
    CHECK(Types::sum() == 5 + 6 + 7 + 7 + 8 + 3 + 3);

    CHECK(Outer::Middle::Inner::nested() == 3 * 42);
    CHECK(Directive::directive() == 42 + 42 + 5 + 1 && Directive::func(0) == 5);
    CHECK(Declaration::declaration() == 42 + 42 + 5 + 1);
    CHECK(nominated() == 514);
    CHECK(Operators::plus() == 5 && Operators::hidden() == 1 && ~Operators::W{} == 2 && 3 == Operators::W{});

    Dependent::Indexed<Dependent::Store> indexed;
    CHECK(indexed.sum() == 63 && indexed.swapped() == 40 && from_friend(indexed) == 3);
    CHECK(Dependent::Direct{}.own() == -1);
    CHECK(Braces::calls() == 22);
    CHECK(Beside::calls() == 1311);

    Cpo::detail::Inner<int> inner{&x};
    CHECK(&static_cast<const int&>(Cpo::iter_move(inner)) == &x);
    return failures != 0;
}
