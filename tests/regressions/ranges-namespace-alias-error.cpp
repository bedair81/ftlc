// expect-error: 'r::foo' does not name a type
// The message names the alias as it is written, for any alias of std::ranges.
#include <algorithm>
namespace r = std::ranges;
r::foo x;
int main() {}
