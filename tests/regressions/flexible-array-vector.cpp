// expect-error: std::vector needs elements with a size: 'Bits' has the size 0
#include <vector>

struct Bits { unsigned long words[0]; };
std::vector<Bits> all;
int main() { return all.empty() ? 0 : 1; }
