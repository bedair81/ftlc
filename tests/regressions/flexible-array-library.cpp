// The library works with classes of the size 0, whose size its limits must not divide by.
#include <algorithm>
#include <memory>
#include <memory_resource>
#include <valarray>

struct Bits { unsigned long words[0]; };
struct Page { int n; Bits map[4]; };
static int made, gone;
struct Counted {
    Counted() { ++made; }
    Counted(const Counted&) { ++made; }
    ~Counted() { ++gone; }
    long a[0];
};

int main() {
    static Page page;
    std::fill(page.map, page.map + 4, Bits{});
    std::fill_n(page.map, 4, Bits{});
    if (std::lower_bound(page.map, page.map + 4, 1, [](const Bits&, int) { return false; }) != page.map) return 1;

    std::allocator<Bits> a;
    a.deallocate(a.allocate(3), 3);
    std::pmr::polymorphic_allocator<Bits> p;
    p.deallocate(p.allocate(3), 3);

    std::valarray<Bits> u(3);
    if (u.size() != 3) return 2;

    { auto one = std::make_shared<Counted[]>(4); }
    if (made != 4 || gone != 4) return 3;
    { auto rows = std::make_shared<Counted[][3]>(2); }
    if (made != 10 || gone != 10) return 4;
    { auto fixed = std::allocate_shared<Counted[5]>(std::allocator<Counted>()); }
    if (made != 15 || gone != 15) return 5;
    std::allocator<Counted[2]> pairs;
    auto* pair = pairs.allocate(1);
    ::new (static_cast<void*>(pair)) Counted[2];
    std::destroy_at(pair);
    pairs.deallocate(pair, 1);
    return made == 17 && gone == 17 ? page.n : 6;
}
