// flags: -Werror=function-pointer-cast
// expect-error: a call through this pointer does not reach 'take'
// The copy constructor of Whole is deleted, because it cannot use the one of its member.
class Part {
    Part(const Part&) = default;
public:
    int v;
    Part(int v) : v(v) {}
};
struct Whole {
    Part part;
    Whole(int v) : part(v) {}
};
static int take(Whole a, int n) { return a.part.v + n; }
int main() {
    int (*volatile f)(long, int) = (int (*)(long, int))take;
    return f(1, 2);
}
