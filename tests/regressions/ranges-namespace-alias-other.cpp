// part of ranges-namespace-alias.cpp
#include <algorithm>
#include <ranges>
#include <vector>
namespace ranges = std::ranges;
namespace r = std::views;
int sorted_by_alias(std::vector<int>& v) {
    ranges::sort(v);
    return v[0];
}
int second_file(std::vector<int>& v) {
    for (int x : v | r::take(1)) return x;
    return 0;
}
