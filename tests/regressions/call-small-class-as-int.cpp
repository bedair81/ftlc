// A call through a pointer that says `unsigned long` where the function takes a small class. x86-64 System V and
// AArch64 pass both in an integer register, and programs that keep functions of many types in one table rely on it.
#include <cstdint>

template <class T> struct Ptr32 {
    uint32_t value;
    Ptr32() = default;
    Ptr32(uint32_t v) : value(v) {}
    operator T*() const { return reinterpret_cast<T*>(static_cast<uintptr_t>(value)); }
};
struct Bytes { unsigned char b[3]; };
struct Pair { short a; float f; };
struct Base { int x; };
struct Derived : Base { int y; };
union Either { int i; float f; };
struct Floats { float a, b; };
struct Owner {
    int v;
    Owner(int v) : v(v) {}
    Owner(const Owner& o) : v(o.v) {}
};
// Neither an assignment nor a defaulted destructor changes how a class is passed.
struct Assigned {
    int v;
    Assigned(int v) : v(v) {}
    Assigned(const Assigned&) = default;
    Assigned& operator=(const Assigned& o) { return v = o.v + 1, *this; }
    ~Assigned() = default;
};
enum class Kind : unsigned char { a = 7 };
// Classes that no call can copy from a variable.
struct Moved {
    int v;
    Moved(int v) : v(v) {}
    Moved(Moved&&) = default;
};
struct Explicit {
    int v;
    Explicit(int v) : v(v) {}
    explicit Explicit(const Explicit&) = default;
};
struct Constant {
    int v;
    Constant(int v) : v(v) {}
    Constant(const Constant&) = default;
    Constant(Constant&) = delete;
};

using Word = unsigned long;
struct Entry {
    union {
        void* any;
        Word (*five)(void*, Word, Word, Word, Word);
        Word (*seven)(void*, Word, Word, Word, Word, Word, Word);
    };
};
template <class R, class... A> void* any(R (*f)(A...)) { return (void*)f; }
template <class F> F as(void* p) { return (F)p; }
template <class T> Word address(T* p) { return reinterpret_cast<uintptr_t>(p); }

static Word pointers(void*, int n, const char* p, Ptr32<int> q, int* r) {
    return n == 7 && address(p) == 0x1000 && address<int>(q) == 0x2000 && address(r) == 0x3000 ? Word(-5) : 0;
}
static Word mixed(Bytes b, double d, Pair p, Derived x, Either e, Kind k) {
    bool ok = b.b[0] == 1 && b.b[1] == 2 && b.b[2] == 3 && d == 2.5 && p.a == 9 && p.f == 1.5f && x.x == 4 && x.y == 5;
    return ok && e.i == 12 && k == Kind::a;
}
static Word seven(void*, int a, int b, int c, Ptr32<char> d, int e, Ptr32<void> f) {
    return Word(a + b * 10 + c * 100 + d.value * 1000 + e * 10000 + f.value * 100000);
}
static Word takes_words(Word a, Word b) { return (a & 0xffffff) == 0x030201 && b == 0x0000000200000001; }
static int floats(Floats f, int n) { return int(f.a + f.b) + n; }
static int owner(Owner o, int n) { return o.v + n; }
// Its int is not aligned, and x86-64 passes such a class on the stack.
struct [[gnu::packed]] Packed { char c; int v; };
static int packed(Packed p, int n) { return p.v + p.c + n; }
static int next(long n) { return int(n) + 1; }
template <class T> int twice(T t) { return 2 * t.v; }
template <class T> bool uncopied() {
    void* volatile table[] = {any(next), any(twice<T>)};
    return as<int (*)(long)>(table[0])(4) == 5 && as<int (*)(long)>(table[1])(6) == 12
        && as<int (*)(T)>(table[0])(T(7)) == 8 && as<int (*)(T)>(table[1])(T(9)) == 18;
}

// Nothing else needs these classes to be complete.
template <class T> struct Late { T value; };
template <class T> struct LateBase : Late<T> {};
template <class T> struct LatePair { T a, b, c; };
template <class T> int late(Late<T> p) { return p.value; }
template <class T> int late_base(LateBase<T> p, int n) { return p.value + n; }
template <class T> int late_pair(LatePair<T>, int n) { return n; }
template <class T> int unused_late(Late<T>) { return 7; }

// A cast does not need the class of a parameter to be complete. No call passes this one.
template <class T> struct Broken {
    static_assert(sizeof(T) == 1);
    T value;
};
int never_defined(Broken<char[2]>);
static inline auto unused() { return &never_defined; }
static int through_broken(int n) {
    auto p = (int (*)(Broken<int>))next;
    void* volatile v = any(next);
    auto q = (int (*)(Broken<long>))v;
    return ((int (*)(long))p)(n) + ((int (*)(long))q)(n);
}

int main() {
    void* volatile table[] = {any(pointers), any(mixed), any(seven), any(takes_words), any(floats), any(owner)};
    void* frame = nullptr;
    auto five = as<Word (*)(void*, Word, Word, Word, Word)>(table[0]);
    if (five(frame, 7, 0x1000, 0x2000, 0x3000) != Word(-5)) return 1;
    if (five(frame, 7, 0x1000, 0xfffffffff0002000, 0x3000) != 0) return 2;
    if (five(frame, 0xf00000007, 0x1000, 0xffffffff00002000, 0x3000) != Word(-5)) return 3;
    auto six = as<Word (*)(Word, double, Word, Word, Word, Word)>(table[1]);
    if (six(0xffff030201, 2.5, 0x3fc0000000000009, 0x0000000500000004, 0xffffffff0000000c, 7) != 1) return 4;
    Entry entries[] = {{{table[0]}}, {{table[2]}}};
    if (entries[0].five(frame, 7, 0x1000, 0x2000, 0x3000) != Word(-5)) return 5;
    if (entries[1].seven(frame, 1, 2, 3, 4, 5, 6) != 654321) return 6;
    Derived d, e;
    d.x = 1, d.y = 2, e.x = 4, e.y = 5;
    if (as<Word (*)(Bytes, Derived)>(table[3])({{1, 2, 3}}, d) != 1) return 7;
    auto other = as<Word (*)(Bytes, double, Word, Derived, Either, Kind)>(table[1]);
    if (other({{1, 2, 3}}, 2.5, 0x3fc0000000000009, e, {12}, Kind::a) != 1) return 8;
    if (as<int (*)(Floats, int)>(table[4])({1.5f, 2.5f}, 3) != 7) return 9;
    if (as<int (*)(Owner, int)>(table[5])(Owner(4), 5) != 9) return 10;
    if (!uncopied<Moved>() || !uncopied<Explicit>() || !uncopied<Constant>()) return 11;
    if (!uncopied<Assigned>()) return 12;
#ifdef __aarch64__
    void* volatile last = any(packed);
    if (as<int (*)(long, int)>(last)(0x0000000400000003 << 8 | 2, 5) != 10) return 13;
#endif

    void* volatile lates[] = {(void*)late<int>, (void*)late_base<short>, (void*)late_pair<int>, any(unused_late<char>)};
    if (((int (*)(long))lates[0])(5) != 5 || ((int (*)(long, long))lates[1])(6, 1) != 7) return 14;
    if (((int (*)(LatePair<int>, int))lates[2])({1, 2, 3}, 4) != 4 || ((int (*)(long))lates[3])(0) != 7) return 15;
    return through_broken(4) == 10 ? 0 : 16;
}
