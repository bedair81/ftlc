// expect-error: 'r::views::foo' does not name a type
#include <ranges>
namespace r = std::ranges;
r::views::foo x;
int main() {}
