// files: const-function-types-c.c
// With C and C++ in one program, function types that differ only in const share their targets.
#include <functional>
#include <string>
#include <vector>
extern "C" int first_plus(const void* p, unsigned long n);
extern "C" int (*c_target(void))(const char*);
enum color { RED, BLUE };
extern "C" int (*c_shade(void))(color);

static bool writes(void* p, unsigned long n) { return *static_cast<char*>(p) = char('0' + n), true; }
static int grows(int& n) { return ++n; }
static int takes(std::string&& s) { return int(std::string(static_cast<std::string&&>(s)).size()); }
static int sums(std::vector<int*> v) { return int(v.size()); }
static char* names(char* p) { return p + 1; }
bool (*volatile writer)(void*, unsigned long) = writes;
int (*volatile grower)(int&) = grows;
int (*volatile taker)(std::string&&) = takes;
int (*volatile summer)(std::vector<int*>) = sums;
char* (*volatile namer)(char*) = names;

// An unrelated function type that differs only in const does not change how often an argument is moved.
struct Counted {
    int moves = 0;
    Counted() = default;
    Counted(Counted&& o) noexcept : moves(o.moves + 1) {}
    Counted(const Counted&) = default;
};
static int moves(Counted c, char*) { return c.moves; }
static int moves_const(Counted c, const char*) { return c.moves; }
int (*volatile mover)(Counted, const char*) = moves_const;

static bool run(const std::function<bool(const void*, unsigned long)>& f) { return f("ab", 2); }

int main() {
    int n = 0;
    char c = 0;
    if (!run([&](const void* p, unsigned long k) { return n = first_plus(p, k), true; }) || n != 'a' + 2) return 1;
    if (!writer(&c, 5) || c != '5') return 2;
    std::function<int(const int&)> twice = [](const int& k) { return 2 * k; };
    if (twice(4) != 8 || grower(n) != 'a' + 3) return 3;
    std::function<int(const std::string&&)> size = [](const std::string&& s) { return int(s.size()); };
    if (size("abc") != 3 || taker("abcd") != 4) return 4;
    std::function<int(std::vector<const int*>)> count = [](std::vector<const int*> v) { return int(v.size()) + 10; };
    if (count({&n}) != 11 || summer({&n}) != 1) return 5;
    std::function<const char*(const char*)> skip = [](const char* s) { return s + 2; };
    char text[] = "xyz";
    if (*skip(text) != 'z' || *namer(text) != 'y') return 6;
    std::function<int(Counted, char*)> moved = moves;
    if (moved(Counted{}, text) != 1 || mover(Counted{}, text) != 0) return 9;
    std::function<int(const char*)> from_c = c_target();
    if (from_c("q") != 'q') return 7;
    std::function<int(color)> from_enum = c_shade();
    return from_enum(BLUE) == 5 ? 0 : 8;
}
