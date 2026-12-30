// A C++ class that holds nothing but zero-length and flexible arrays has the size 0, as in C.
#include <array>
#include <cstddef>
#include <cstdlib>
#include <type_traits>

struct Bits { unsigned long words[]; };
struct Zero { long a[0]; };
struct Zeros { int a[0]; long b[0]; };
struct Grid { int a[3][0]; };
struct alignas(64) Wide { char a[]; };
struct AlignedMember { alignas(64) char a[]; };
struct __attribute__((packed)) Packed { long a[]; };
union Either { long a[0]; char b[0]; };
union IntOr { int n; long a[]; };
struct AnonUnion { union { long a[0]; char b[0]; }; };
template <class T, int N> struct Sized { T a[N]; };
template <class T> struct Flex {
    T a[];
    T* data() { return a; }
};
static_assert(sizeof(Bits) == 0 && alignof(Bits) == alignof(long) && sizeof(Bits[4]) == 0);
static_assert(sizeof(Zero) == 0 && sizeof(Zeros) == 0 && alignof(Zeros) == alignof(long) && sizeof(Grid) == 0);
static_assert(sizeof(Wide) == 0 && alignof(Wide) == 64 && sizeof(AlignedMember) == 0 && alignof(AlignedMember) == 64);
static_assert(sizeof(Packed) == 0 && alignof(Packed) == 1);
static_assert(sizeof(Either) == 0 && sizeof(IntOr) == 8 && sizeof(AnonUnion) == 0);
static_assert(sizeof(Sized<long, 0>) == 0 && sizeof(Sized<long, 2>) == 16 && sizeof(Flex<short>) == 0);
static_assert(!std::is_empty_v<Zero> && std::is_trivially_copyable_v<Zero> && std::is_aggregate_v<Zero>);

struct Region { long count; Bits used; };
struct alignas(4096) Page { long count; alignas(4096) Bits used; };
struct First { Zero z; char c; };
struct Middle { char d; Zero z; char c; };
struct Several { long n; Zero z[4]; Zero y; };
struct Only { Bits b; };
struct Nested { long n; struct { long a[0]; }; };
static_assert(sizeof(Region) == 8 && offsetof(Region, used) == sizeof(Region));
static_assert(sizeof(Page) == 4096 && offsetof(Page, used) == 4096);
static_assert(sizeof(First) == 8 && offsetof(First, c) == 0);
static_assert(sizeof(Middle) == 16 && offsetof(Middle, z) == 8 && offsetof(Middle, c) == 8);
static_assert(sizeof(Several) == 8 && offsetof(Several, y) == 8 && sizeof(Only) == 0 && sizeof(Nested) == 8);

struct Derived : Zero {};
struct DerivedInt : Zero { int n; };
struct Twice : Zero { Zero z; };
struct Attribute { [[no_unique_address]] Zero z; int n; };
static_assert(sizeof(Derived) == 0 && sizeof(DerivedInt) == 8 && sizeof(Twice) == 0 && sizeof(Attribute) == 8);

// Empty classes keep their byte, and data before the array keeps its place.
struct Empty {};
union EmptyUnion {};
struct EmptyBase : Empty { long a[0]; };
struct EmptyMember { Empty e; char a[]; };
struct ZeroBit { int : 0; };
struct Tail { long n; char c; int a[]; };
struct Library { std::array<int, 0> none; };
struct UnionAttribute { int n; [[no_unique_address]] EmptyUnion u; };
static_assert(sizeof(Empty) == 1 && sizeof(EmptyUnion) == 1 && sizeof(EmptyUnion[3]) == 3 && sizeof(Empty[0]) == 0);
static_assert(sizeof(EmptyBase) == 8 && sizeof(EmptyMember) == 1 && sizeof(ZeroBit) != 0);
static_assert(sizeof(Tail) == 16 && offsetof(Tail, a) == 12);
static_assert(sizeof(std::array<int, 0>) != 0 && sizeof(Library) != 0 && sizeof(UnionAttribute) == 4);

// So does a closure without captures.
static auto twice = [](int x) { return 2 * x; };
using Doubler = decltype(twice);
struct Call { Doubler f; };
struct CallInt { Doubler f; int n; };
struct CallBase : Doubler { int n; };
struct CallAttribute { [[no_unique_address]] Doubler f; int n; };
static_assert(sizeof(Doubler) == 1 && sizeof(Doubler[4]) == 4 && sizeof(Call) == 1 && sizeof(CallInt) == 8);
static_assert(sizeof(CallBase) == 4 && sizeof(CallAttribute) == 4);

// Constant initializers of classes and arrays of the size 0.
static Zero zeros[2] = {{}, {}}, braced{{}};
static Bits filled = {1, 2, 3}, unfilled{{}};
static Grid grid{{{}, {}, {}}};
static Zero nested[2][2] = {{{}, {}}, {{}, {}}};
static int none[2][0] = {{}, {}};
struct Row { Zero x[3]; int n; };
static Row row{{{}, {}, {}}, 5};
constexpr Row fixed{{{}, {}, {}}, 6};
static_assert(fixed.n == 6 && sizeof(Row) == 8);

static int made, gone;
struct Counted {
    Counted() { ++made; }
    Counted(const Counted&) { ++made; }
    ~Counted() { ++gone; }
    long a[0];
};
struct Holder { int n; Counted c; };
struct Throws {
    Counted c;
    Throws() { throw 1; }
};

static int digits(int a, Zero, int b, Holder h, Counted, int c) { return a * 1000 + b * 100 + h.n * 10 + c; }

int main(int argc, char**) {
    auto* r = static_cast<Region*>(std::malloc(sizeof(Region) + 3 * sizeof(long)));
    r->count = 3;
    for (int i = 0; i < 3; ++i) r->used.words[i] = 7 + i;
    long* raw = reinterpret_cast<long*>(r);
    if (raw[0] != 3 || raw[1] != 7 || raw[3] != 9) return 1;
    Region copy = *r;
    if (copy.count != 3) return 2;
    std::free(r);

    Zero several[4], *p = several;
    if ((void*)&several[argc + 1] != (void*)several || (void*)(p + argc) != (void*)several || ++p != several) return 3;
    Sized<int, 2> pair{{1, 2}};
    DerivedInt d{{}, 5};
    if (pair.a[1] != 2 || d.n != 5) return 4;

    Doubler calls[3]{};
    int sum = 0, base = argc;
    for (const auto& f : calls) sum += f(argc);
    auto adds = [base](int x) { return x + base; };
    if (sum != 6 || &calls[argc] != calls + 1 || sizeof(adds) != sizeof(int) || adds(1) != 2) return 9;

    static Row inner{{{}, {}, {}}, 7};
    if (filled.words[0] != 1 || filled.words[argc + 1] != 3 || row.n != 5 || inner.n != 7) return 7;
    if (static_cast<void*>(&zeros[argc]) != zeros || sizeof(braced) + sizeof(unfilled) + sizeof(grid) != 0) return 8;
    if (sizeof(nested) + sizeof(none) != 0 || static_cast<void*>(&nested[argc][argc]) != nested) return 10;

    {
        Counted one;
        Holder h{3, {}};
        if (digits(1, several[0], 2, h, one, 4) != 1234) return 5;
        delete new Counted;
        try {
            Throws t;
        } catch (int) {
        }
    }
    return made == gone && made == 6 ? 0 : 6;
}
