// [expr.cond]/4 and /6: `?:` whose operands are classes that convert to built-in types.
#include <cstddef>
#include <functional>
#include <string>
#include <type_traits>
#include <utility>
#include <vector>

struct Node { int v; };
struct Leaf : Node {};
struct Other {};
enum class Color { red, green };
enum Flag { off, on };
using Null = std::nullptr_t;
static Node node{42};
static Leaf leaf;
static char calls[8];
static int called;
static void call(char c) { calls[called++] = c; }
static bool took(const char* want) {
    bool ok = std::string(calls, called) == want;
    called = 0;
    return ok;
}

// The conversion functions of a typical handle: the object chooses by const and value category.
template <int I> struct Handle {
    operator Node*() { return call('m'), &node; }
    operator const Node*() const { return call('c'), &node; }
};
template <int I> struct RefHandle {
    operator Node*() & { return call('l'), &node; }
    operator Node*() && { return call('r'), &node; }
    operator const Node*() const& { return call('c'), &node; }
};
template <class T, int I = 0> struct To {
    T value{};
    constexpr operator T() const { return value; }
};
template <class T, class U> struct Both {
    operator T() const { return T{}; }
    operator U() const { return U{}; }
};
struct Nullish {
    operator Null() const { return nullptr; }
    operator Node*() & { return nullptr; }
};
struct Any {
    template <class T> operator T*() const { return nullptr; }
};
// No template gives a better pointer than the other.
struct TwoTemplates {
    operator int*() const { return nullptr; }
    template <class T> operator volatile T*() const { return nullptr; }
    template <class T> operator const T*() const { return nullptr; }
};
static int number = 5;
struct AnyLvalue {
    template <class T> operator T&() const { return number; }
};
struct OtherLvalue {
    template <class T> operator T&() const { return number; }
};
static int* pointer = &number;
struct PointerLvalue {
    template <class T> operator T*&() const { return pointer; }
};
static int Node::* member = &Node::v;
struct MemberLvalue {
    template <class T> operator T Node::*&() const { return member; }
};
struct FromInt {
    FromInt(int) {}
};
struct IntAndBack {
    IntAndBack(int = 0) {}
    operator int() const { return 1; }
};
struct FromNode {
    FromNode(Node*) {}
    operator Node*() const { return &node; }
};
struct Reference {
    int& r;
    operator int&&() const { return std::move(r); }
};
struct Text {
    operator std::string() const { return "text"; }
};
struct Explicit {
    explicit operator Node*() const { return &node; }
};

template <class T, class U> using Cond = decltype(true ? std::declval<T>() : std::declval<U>());
template <class T, class U> concept Mixes = requires { typename Cond<T, U>; };
template <class T, class U, class R>
constexpr bool gives = std::is_same_v<Cond<T, U>, R> && std::is_same_v<Cond<U, T>, R>;
using Member = int Node::*;
using Method = int (Node::*)();
using Fn = void (*)();
using Wide = __int128;

static_assert(gives<Handle<0>, Handle<1>, Node*> && gives<Handle<0>&, Handle<1>, Node*>);
static_assert(gives<const Handle<0>, Handle<1>, const Node*> && gives<const Handle<0>&, const Handle<1>&, const Node*>);
static_assert(gives<RefHandle<0>, RefHandle<1>&, Node*> && gives<const RefHandle<0>&, RefHandle<1>, const Node*>);
static_assert(gives<Handle<0>, Null, Node*> && gives<const Handle<0>, Null, const Node*>);
static_assert(gives<Handle<0>, Node*, Node*> && gives<Handle<0>, const Node*, const Node*>);
static_assert(gives<To<Node*>, To<const Node*>, const Node*>);
static_assert(gives<To<const Node*>, To<volatile Node*>, const volatile Node*>);
static_assert(gives<To<const Leaf*>, To<Node*>, const Node*> && gives<To<Node*>, Leaf*, Node*>);
static_assert(gives<To<const Node*>, Node*, const Node*> && gives<To<void*>, const Node*, const void*>);
static_assert(gives<To<Node*>, To<void*>, void*> && gives<To<Node**>, To<Node* const*>, Node* const*>);
static_assert(gives<Both<Node*, Other*>, To<Node*>, Node*> && gives<Both<Node*, int>, To<int>, int>);
static_assert(gives<Both<Node*, int>, Null, Node*> && gives<Any, To<Node*>, Node*> && gives<To<Fn>, Null, Fn>);
static_assert(gives<To<Node*>, bool, bool> && gives<To<char*>, const char (&)[4], const char*>);
static_assert(gives<To<Member>, To<const int Node::*>, const int Node::*>);
static_assert(gives<To<Member>, To<int Leaf::*>, int Leaf::*>);
static_assert(gives<To<Member>, Null, Member> && gives<To<Method>, Null, Method>);
static_assert(gives<To<Method>, To<Method, 1>, Method>);
static_assert(gives<To<Color>, To<Color, 1>, Color> && gives<To<Color>, Color, Color>);
static_assert(gives<To<short>, To<char>, int> && gives<To<int>, To<long>, long>);
static_assert(gives<To<unsigned>, To<int>, unsigned>);
static_assert(gives<To<float>, To<int>, float> && gives<To<int>, long, long> && gives<To<int>, Flag, int>);
static_assert(gives<To<int&>, To<int&, 1>, int> && gives<FromInt, int, FromInt> && gives<To<Null>, Node*, Node*>);
static_assert(gives<FromNode, To<Node*>, Node*> && gives<To<Null>, Null, Null>);
static_assert(gives<Wide, int, Wide> && gives<Wide, double, double> && gives<Wide, long long, Wide>);
static_assert(gives<Reference, int&&, int&&> && gives<Reference, const int&&, const int&&>);
static_assert(gives<Reference, long&&, long> && gives<Reference, int&, int> && gives<To<int&>, int&, int&>);
static_assert(gives<AnyLvalue, int&, int&> && gives<AnyLvalue, const int&, const int&>);
static_assert(gives<PointerLvalue, int*&, int*&> && gives<PointerLvalue, int* const&, int* const&>);
static_assert(gives<MemberLvalue, Member&, Member&> && gives<MemberLvalue, const Member&, const Member&>);
static_assert(gives<To<int&>, int&&, int> && gives<To<int>, int&&, int>);
// A conversion to T*& also matches an lvalue of a similar pointer type, and a void* or a literal does not become a T*.
static_assert(gives<To<Node*&>, const Node* const&, const Node* const&>);
static_assert(gives<To<Node**&>, Node* const* const&, Node* const* const&>);
static_assert(gives<To<Node*&>, const Node*&, const Node*> && gives<To<Node*&>, Node* const&, Node* const&>);
static_assert(gives<To<const int*>, void*, const void*>);
static_assert(gives<Both<void*, const void*>, const char (&)[4], const void*>);

static_assert(!Mixes<To<Node*>, To<Other*>> && !Mixes<To<Node*>, To<int>> && !Mixes<To<Node*>, int>);
static_assert(!Mixes<To<Color>, To<int>> && !Mixes<To<Color>, int> && !Mixes<To<int>, Color>);
static_assert(!Mixes<To<Null>, To<Null, 1>>);
static_assert(!Mixes<Both<Node*, Other*>, Null> && !Mixes<Both<Node*, Other*>, To<void*>>);
static_assert(!Mixes<Both<Node*, int>, Both<int, Node*>> && !Mixes<Both<int, double>, To<int>>);
static_assert(!Mixes<Both<int, double>, long> && !Mixes<TwoTemplates, To<Null>>);
static_assert(!Mixes<Nullish, To<Null>> && Mixes<Nullish, Node*>);
static_assert(!Mixes<Explicit, Null> && !Mixes<Explicit, To<Node*>> && !Mixes<Other, Null> && !Mixes<Other, Node>);
static_assert(!Mixes<AnyLvalue, OtherLvalue>);
static_assert(!Mixes<IntAndBack, int> && !Mixes<Any, Null> && !Mixes<Member, Wide> && !Mixes<To<Member>, Wide>);

// vector<bool>::reference is a class, so nothing converts to its bool.
template <class T> concept MixesWithBit = requires(bool c, T t, std::vector<bool> v) { c ? t : v[0]; };
static_assert(!MixesWithBit<To<Node*>> && !MixesWithBit<decltype([] {})>);
static_assert(MixesWithBit<To<int>> && MixesWithBit<bool>);

static_assert((true ? To<int>{4} : To<long>{5}) == 4 && (false ? To<int>{4} : To<long>{5}) == 5);

template <class T, class U> static auto pick(bool c, T t, U u) { return c ? t : u; }
template <class T> static auto or_null(bool c, T t) { return c ? t : nullptr; }

// Its constructor takes neither a constant nor a value, so nothing converts to it below.
template <class T> struct Wrap {
    T* p;
    Wrap(T& r) : p(&r) {}
    Wrap(T&&) = delete;
    operator T&() const { return *p; }
};
struct Loose {
    std::string* p;
    Loose(std::string& r) : p(&r) {}
    operator std::string&() const { return *p; }
};

// Both operands have a function for the type, so their conversion to nullptr_t does not make it ambiguous.
struct Pair { int a = 1, b = 2; };
static_assert(gives<Both<int*, Null>, Both<Null, int*>, int*>);
template <int I> using IntOrNull = std::conditional_t<I != 0, Both<int, Null>, Both<Null, int>>;
static_assert(gives<IntOrNull<0>, IntOrNull<1>, int>);
struct First {
    operator int Pair::*() const { return &Pair::a; }
    operator Null() const { return nullptr; }
};
struct Second {
    operator int Pair::*() const { return &Pair::b; }
    operator Null() const { return nullptr; }
};

// Only an lvalue converts to Bound, so the result is a long, also for a const Bound.
struct Bound {
    long* p;
    Bound(long& r) : p(&r) {}
    operator long&() const { return *p; }
};
static_assert(gives<const Bound&, long, long>);
static_assert(std::is_same_v<std::common_type_t<const Bound, long>, long>);

// A literal converts to a const std::string, whose const stays.
static const std::string fixed_text = "fixed";
static_assert(std::is_same_v<decltype(true ? fixed_text : "none"), const std::string>);
struct Inherited : std::string {
    using std::string::string;
};
static_assert(std::is_same_v<decltype(true ? Inherited() : "none"), Inherited>);
static_assert(std::is_same_v<decltype(true ? "none" : static_cast<const Inherited&>(Inherited())), const Inherited>);
// Its constructors take a class operand only without a conversion function, so the operand becomes a TextAndBack.
struct TextAndBack {
    std::string s;
    TextAndBack(const std::string& s) : s(s) {}
    operator std::string() const { return s; }
};
static_assert(gives<Inherited, TextAndBack, TextAndBack> && !Mixes<Inherited, Text>);
struct FromString : std::string {};
static_assert(!Mixes<Inherited, FromString>);

// One operand has a function for the type, and 0 becomes a null pointer of that type.
struct Maybe {
    operator Node*() const { return &node; }
    operator Null() const { return nullptr; }
};

// The result is a prvalue, also if both functions return a reference.
enum class Side { left, right };
template <class T> static T slot{};
template <class T, int> struct Slot {
    operator T&() const { return slot<T>; }
};
template <class T> static int category(T&&) { return 1; }
template <class T> static int category(T&) { return 2; }
template <class T> static bool copied(bool yes, T value) {
    slot<T> = value;
    Slot<T, 1> a;
    Slot<T, 2> b;
    auto&& result = yes ? a : b;
    slot<T> = T{};
    return result != T{} && category(yes ? a : b) == 1;
}

// The template of one operand does not count where the other has a function for the type.
struct AnyPointer {
    template <class T> operator T*() { return nullptr; }
    AnyPointer(int*) {}
};
struct ConstOrNull {
    operator const int*() const { return nullptr; }
    operator decltype(nullptr)() { return nullptr; }
};

int main(int argc, char**) {
    bool yes = argc > 0;
    Node* r = yes ? Handle<0>{} : Handle<1>{};
    if (r->v != 42 || !took("m")) return 1;
    r = yes ? RefHandle<0>{} : RefHandle<1>{};
    RefHandle<0> named;
    r = yes ? named : r;
    const RefHandle<1> fixed{};
    const Node* k = yes ? fixed : nullptr;
    if (k->v != 42 || !took("rlc")) return 2;
    r = yes ? Handle<0>{} : 0;
    if (r != &node || (!yes ? Handle<0>{} : nullptr) != nullptr || !took("m")) return 3;
    if (pick(yes, Handle<0>{}, To<Node*>{}) != &node || or_null(yes, To<Node*>{&node}) != &node) return 4;
    r = yes ? To<Leaf*>{&leaf} : To<Node*>{};
    if (r != &leaf) return 5;
    if ((yes ? "literal" : Both<void*, const void*>{}) == nullptr) return 6;

    int side = 0;
    void (*f)() = yes ? (++side, [] { call('f'); }) : nullptr;
    f();
    if (side != 1 || !took("mf")) return 7;

    std::vector<bool> bits{true};
    std::string text = yes ? "a" : std::string("b");
    std::function<int()> four = [] { return 4; }, same = yes ? four : nullptr;
    if ((yes ? bits[0] : 0) != 1 || text != "a" || same() != 4) return 8;
    if ((yes ? To<int>{7} : bits[0]) != 7 || (yes ? Text{} : text) != "text" || (yes ? text : Text{}) != "a") return 9;

    Node* place = &node;
    const Node* const similar = &leaf;
    const Node* const& bound = yes ? To<Node*&>{place} : similar;
    place = nullptr;
    if (bound != nullptr) return 10;
    // A value too if the reference that one operand converts to cannot bind to the other, such as to a
    // pointer that is not const, or to an xvalue.
    const Node* other_leaf = &leaf;
    place = &node;
    auto&& converted = yes ? To<Node*&>{place} : other_leaf;
    place = nullptr;
    if (converted != &node || category(yes ? To<Node*&>{place} : other_leaf) != 1) return 18;
    int from = 1, to = 2;
    auto&& number = yes ? To<int&>{from} : std::move(to);
    from = 9;
    if (number != 1 || category(yes ? To<int&>{from} : std::move(to)) != 1) return 19;
    // Unary plus gives a value too, whatever the size.
    long double wide = 5;
    auto&& plus = +wide;
    wide = 1;
    __int128 big = 5;
    if (plus != 5 || category(+wide) != 1 || category(+big) != 1) return 20;

    int n = 1, m = 2;
    int&& x = yes ? Reference{n} : std::move(m);
    x = 5;
    int&& y = yes ? std::move(m) : Reference{n};
    y = 6;
    if (n != 5 || m != 6) return 11;

    const int four_fixed = 4;
    volatile int six = 6;
    const std::string other = "other";
    const int& either = yes ? Wrap<int>(n) : four_fixed;
    if (&either != &n || (yes ? Loose(text) : other) != "a" || (!yes ? Loose(text) : other) != "other") return 12;
    if ((yes ? Loose(text) : six == 6 ? text : other) != "a" || (yes ? Wrap<int>(n) : six) != 5) return 13;
    if ((yes ? Maybe{} : 0) != &node || (yes ? 0 : Maybe{}) != nullptr) return 14;
    if (Pair{}.*(yes ? First{} : Second{}) != 1 || Pair{}.*(!yes ? First{} : Second{}) != 2) return 15;
    if (!copied(yes, &n) || !copied(yes, 3) || !copied(yes, Side::right) || !copied(yes, &Pair::b)) return 16;
    AnyPointer any(nullptr);
    const int* none = yes ? ConstOrNull{} : any;
    if (none) return 17;
    return 0;
}
