// expect-error: std::vector needs elements with a size
#include <memory_resource>
#include <vector>

struct Bits { unsigned long words[0]; };
int main() {
    auto* leaked = new std::pmr::vector<Bits>(3);
    return leaked->size() != 3;
}
