// When an element of a braced list throws, the elements before it are destroyed once each, last first, and so are the
// temporaries that they were made from. The code for this stays the same size for every element. So it is for arrays.
#include <array>
#include <initializer_list>
#include <map>
#include <string>
#include <vector>

static int throw_at, made, order_errors;
static std::vector<int> alive;

struct Item {
    int id;
    Item(int i) : id(i) {
        if (i == throw_at) throw i;
        ++made, alive.push_back(i);
    }
    Item(const Item& o) : id(o.id + 1000) {
        if (id == throw_at) throw id;
        ++made, alive.push_back(id);
    }
    ~Item() {
        if (alive.empty() || alive.back() != id) ++order_errors;
        if (!alive.empty()) alive.pop_back();
    }
};
struct Row {
    Item a, b;
};
struct Members {
    Item a[3], last;
};
struct Constructed {
    Item a[3], last;
    Constructed() : a{1, 2, 3}, last(4) {}
};
static int next_id;
static Item make() { return Item(++next_id); }
static Item make_from(int i) { return Item(i); }
static int size = 5;
static std::vector<Item> list_of(int i) {
    std::vector<Item> list;
    list.emplace_back(i);
    return list;
}

template <class F> static bool throws_cleanly(int at, int made_before, F f) {
    throw_at = at, made = next_id = order_errors = 0;
    try {
        f();
    } catch (int id) {
        return id == at && made == made_before && alive.empty() && !order_errors;
    }
    return at == 0 && alive.empty() && !order_errors;
}
static int count(std::initializer_list<Item> l) { return int(l.size()); }
static int count_rows(std::initializer_list<Row> l) { return int(l.size()); }
static int count_lists(std::initializer_list<std::initializer_list<Item>> l) { return int(l.size()); }

struct Lazy : Item {
    Lazy() : Item(++next_id) {}
    Lazy(int i) : Item(i) { next_id = i; }
};
struct Grid {
    Lazy a[3][2];
};
static std::string text(int n) {
    if (n == throw_at) throw n;
    return std::string(30, char('a' + n));
}
static int strings(int at) {
    std::string flat[] = {text(1), text(2) + "x", text(3)};
    std::string deep[2][2] = {{text(4), text(5)}, {text(6), text(7) + text(8)}};
    return flat[1].size() == 31 && deep[1][1].size() == 60 ? at : -1;
}

#define TEN(d) {d##0, {"k" #d "0", {1, 2}}}, {d##1, {"k" #d "1", {1}}}, {d##2, {"k" #d "2", {}}}, \
    {d##3, {"k" #d "3", {3}}}, {d##4, {"k" #d "4", {4, 5}}}, {d##5, {"k" #d "5", {1}}}, {d##6, {"k" #d "6", {}}}, \
    {d##7, {"k" #d "7", {3}}}, {d##8, {"k" #d "8", {8}}}, {d##9, {"k" #d "9", {9}}}
#define HUNDRED(d) TEN(d##0), TEN(d##1), TEN(d##2), TEN(d##3), TEN(d##4), \
    TEN(d##5), TEN(d##6), TEN(d##7), TEN(d##8), TEN(d##9)
struct Entry {
    std::string name;
    std::vector<int> bits;
};
static const std::map<int, Entry> table = {HUNDRED(1), HUNDRED(2), HUNDRED(3)};

int main() {
    for (int at = 0; at <= 5; ++at) {
        int before = at ? at - 1 : 5;
        if (!throws_cleanly(at, before, [] { count({1, 2, 3, 4, 5}); })) return 10 + at;
        if (!throws_cleanly(at, before, [] { count({make(), make(), make(), make(), make()}); })) return 20 + at;
        if (!throws_cleanly(at, before, [] { count_rows({{1, 2}, {3, 4}, {5, 6}}); })) return 30 + at;
        if (!throws_cleanly(at, before, [] { Item a[] = {1, 2, 3, 4, 5}; })) return 70 + at;
        if (!throws_cleanly(at, before, [] { Item a[] = {make(), make(), make(), make(), make()}; })) return 80 + at;
        if (!throws_cleanly(at, before, [] { Row a[] = {{1, 2}, {3, 4}, {5, 6}}; })) return 90 + at;
        if (!throws_cleanly(at, before, [] { Lazy a[5] = {1, 2}; })) return 100 + at;
        if (!throws_cleanly(at, before, [] { Lazy a[2][3] = {{1, 2, 3}, {4, 5, 6}}; })) return 110 + at;
        if (!throws_cleanly(at, before, [] { Item* a = new Item[]{1, 2, 3, 4, 5}; delete[] a; })) return 120 + at;
        if (!throws_cleanly(at, before, [] { delete[] new Lazy[size]{1, 2}; })) return 170 + at;
        if (at && !throws_cleanly(at, before, [] { static Item a[] = {1, 2, 3, 4, make_from(5)}; })) return 190 + at;
        if (at && !throws_cleanly(at, before, [] { static Item a[][2] = {{1, 2}, {3, 4}, {5, 6}}; })) return 200 + at;
        if (at && !throws_cleanly(1000 + at, 5 + at, [] { Grid a = {}, b = a; })) return 210 + at;
    }
    for (throw_at = 0; throw_at <= 8; ++throw_at) {
        try {
            if (strings(throw_at) != 0) return 130;
        } catch (int n) {
            if (n != throw_at || !n) return 131;
        }
    }
    for (int at = 0; at <= 4; ++at) {
        int before = at ? at - 1 : 4;
        if (!throws_cleanly(at, before, [] { count_lists({{1, 2}, {3}, {4}}); })) return 40 + at;
        if (!throws_cleanly(at, before, [] { Members m = {{1, 2, 3}, 4}; })) return 140 + at;
        if (!throws_cleanly(at, before, [] { Constructed c; })) return 150 + at;
        if (!throws_cleanly(at, before, [] { std::array<Item, 4> a = {1, 2, 3, 4}; })) return 160 + at;
        if (!throws_cleanly(at, before, [] {
                delete[] new std::vector<Item>[]{list_of(1), list_of(2), list_of(3), list_of(4)};
            })) return 180 + at;
    }
    // Copies: 1 is a named object, so the list holds 1001 and then 2.
    if (!throws_cleanly(2, 2, [] { Item one = 1; count({one, 2, 3}); })) return 50;
    if (!throws_cleanly(1001, 1, [] { Item one = 1; count({one, 2, 3}); })) return 51;
    std::size_t bits = 0;
    for (const auto& [key, entry] : table) {
        if (entry.name != "k" + std::to_string(key)) return 60;
        bits += entry.bits.size();
    }
    return table.size() == 300 && bits == 300 ? 0 : 61;
}
