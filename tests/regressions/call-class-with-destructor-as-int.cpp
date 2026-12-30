// flags: -Werror=function-pointer-cast
// expect-error: a call through this pointer does not reach 'take'
// A class with a destructor of its own is passed by address, so it cannot stand for an integer.
struct Handle {
    int v;
    Handle(int v) : v(v) {}
    ~Handle() {}
};
static int take(Handle h, int n) { return h.v + n; }
int main() {
    int (*volatile f)(long, int) = (int (*)(long, int))take;
    return f(1, 2);
}
