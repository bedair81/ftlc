// files: ranges-namespace-alias-other.cpp
// std::ranges stays itself next to a namespace called ranges, and a block may use that name for it.
#include <algorithm>
#include <functional>
#include <ranges>
#include <vector>
namespace ranges {
inline int size(int) { return 2; }
}
namespace views {
inline int first() { return 7; }
}
int sorted_by_alias(std::vector<int>& v);
int second_file(std::vector<int>& v);
namespace r = std::ranges;  // std::views in the other file
int block_alias(std::vector<int>& v) {
    namespace ranges = std::ranges;
    ranges::sort(v);
    {
        namespace ranges = ::ranges;
        if (ranges::size(1) != 2) return -1;
    }
    auto descending = [](auto& w) { ranges::sort(w, ranges::greater{}); };
    descending(v);
    return ranges::max(v) + v[0];
}
int block_directive(std::vector<int>& v) {
    using namespace std::ranges;
    sort(v);
    return v[0];
}
int alias_of_alias(const std::vector<int>& v) {
    namespace ranges = std::ranges;
    namespace r = ranges;
    namespace w = r::views;
    int sum = 0;
    for (int x : v | w::take(2)) sum += x;
    return sum + r::max(v);
}
int directive_of_alias(const std::vector<int>& v) {
    namespace ranges = std::ranges;
    using namespace ranges;
    return max(v);
}

// An alias in a namespace is nearer than a global namespace of its name.
namespace app {
namespace ranges = std::ranges;
namespace views = ranges::views;
namespace inner {
int greatest(const std::vector<int>& v) { return ranges::max(v); }
}
template <ranges::input_range R> ranges::range_value_t<R> last(R& r) {
    ranges::range_value_t<R> x{};
    for (ranges::iterator_t<R> i = r.begin(); i != r.end(); ++i) x = *i;
    return x;
}
int first(const std::vector<int>& v) {
    for (int x : v | views::take(1)) return x;
    return 0;
}
}
namespace own {
namespace sorted = std::ranges;
namespace ranges {
inline int max(const std::vector<int>&) { return 77; }
}
namespace inner {
int greatest(const std::vector<int>& v) { return ranges::max(v) + sorted::max(v); }
}
}
namespace first_alias {
namespace a = std::ranges;
int greatest(const std::vector<int>& v) { return a::max(v); }
}
namespace second_alias {
namespace a = std::views;
}
int through_directive(const std::vector<int>& v) {
    using namespace second_alias;
    int sum = 0;
    for (int x : v | a::take(2)) sum += x;
    return sum;
}
template <first_alias::a::input_range R> int types_of_alias(R& v) {
    first_alias::a::range_value_t<R> n = 1;
    first_alias::a::subrange all(v.begin(), v.end());
    using first_alias::a::min_element;
    return n + int(all.size()) + *min_element(v);
}

// The names are also read behind '::', as types, in specializations and where a declaration may fail.
struct Pointers {
    int *from, *to;
    int* begin() const { return from; }
    int* end() const { return to; }
};
template <> inline constexpr bool r::enable_view<Pointers> = true;
template <> inline constexpr bool ::r::enable_borrowed_range<Pointers> = true;
static_assert(std::ranges::view<Pointers> && std::ranges::borrowed_range<Pointers>);
template <class R> auto begin_type(R&) -> r::iterator_t<R>*;
char begin_type(...);
static_assert(sizeof(begin_type(1)) == 1);
template <class R> r::iterator_t<R> declared_twice(R& v);
template <class R> std::ranges::iterator_t<R> declared_twice(R& v) { return v.begin(); }
namespace global_names {
using ::r::max, ::r::view, ::r::range_value_t;
namespace w = ::r::views;
struct Convert {
    int value;
    operator ::r::range_value_t<std::vector<int>>() const { return value; }
};
int sum(const std::vector<int>& v) {
    ::r::range_value_t<std::vector<int>> n = sizeof(::r::range_value_t<std::vector<int>>) == sizeof(int);
    r::range auto x = v;
    ::r::range auto y = v;
    ::r::subrange all(v.begin(), v.end());
    for (::r::range_value_t<std::vector<int>> i : v | w::take(1)) n += i;
    return n + int(x.size() + y.size() + all.size()) + Convert{(::r::range_value_t<std::vector<int>>)1.5};
}
int greatest(const std::vector<int>& v) {
    static_assert(view<Pointers>);
    using namespace ::r;
    return range_value_t<std::vector<int>>(max(v)) + min(v);
}
}

// Classes may have members of these names.
struct Members {
    struct views {
        static int count() { return 3; }
    };
    enum class ranges { max = 4 };
};

// The same name means something else in each block, also where a body is read after the block.
auto greatest() {
    namespace q = std::ranges;
    return [](auto& w) { return *q::max_element(w); };
}
auto first_two() {
    namespace q = std::views;
    return [](auto& w) {
        int sum = 0;
        for (int x : w | q::take(2)) sum += x;
        return sum;
    };
}
auto least() {
    namespace q = std::ranges;
    struct Least {
        int of(const std::vector<int>& w) { return q::min(w); }
    };
    return Least{};
}
auto constrained() {
    namespace q = std::ranges;
    return [](auto& w, int k = q::max(std::vector{8, 9})) requires q::range<decltype(w)> { return q::min(w) + k; };
}
int variable(const std::vector<int>& w) {
    namespace q = std::ranges;
    {
        int q = 4;
        return q::max(w) + q;
    }
}

template <std::ranges::input_range R> int count(const R& r) {
    int n = 0;
    for ([[maybe_unused]] auto& x : r) ++n;
    return n;
}
int main() {
    std::vector<int> v{3, 1, 2}, w{5, 4}, x{9, 8}, y{7, 6};
    std::ranges::sort(v);
    if (v[0] != 1 || count(v) != 3) return 1;
    if (block_alias(w) != 10) return 2;
    if (block_directive(x) != 8) return 3;
    if (sorted_by_alias(y) != 6) return 4;
    if (greatest()(v) != 3 || first_two()(v) != 3 || least().of(v) != 1 || constrained()(v) != 10) return 5;
    if (greatest()(v) != 3 || variable(v) != 7) return 6;
    if (alias_of_alias(v) != 6 || directive_of_alias(v) != 3) return 8;
    if (app::inner::greatest(v) != 3 || app::first(v) != 1 || app::last(v) != 3) return 9;
    if (own::inner::greatest(v) != 80) return 11;
    if (app::ranges::max(v) != 3 || own::sorted::min(v) != 1 || own::ranges::max(v) != 77) return 10;
    if (first_alias::greatest(v) != 3 || through_directive(v) != 3 || types_of_alias(v) != 5) return 12;
    if (r::max(v) != 3 || second_file(v) != 1) return 13;
    if (global_names::sum(v) != 12 || global_names::greatest(v) != 4 || *declared_twice(v) != 1) return 15;
    if (Members::views::count() != 3 || int(Members::ranges::max) != 4) return 14;
    return ranges::size(1) == 2 && views::first() == 7 ? 0 : 7;
}
