// expect-error: std::deque needs elements with a size
#include <deque>

struct Bits { unsigned long words[0]; };
int main() {
    std::deque<Bits> d(3);
    return d.size() != 3;
}
