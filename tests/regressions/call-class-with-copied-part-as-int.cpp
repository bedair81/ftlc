// flags: -Werror=function-pointer-cast
// expect-error: a call through this pointer does not reach 'take'
// The copy constructor of Holder is deleted, but would call that of its base. Clang for AArch64 passes such a class
// in a register, GCC by address.
struct Copied {
    int v;
    Copied(int v) : v(v) {}
    Copied(const Copied& o) : v(o.v) {}
    Copied(Copied&&) = default;
};
struct Holder : Copied {
    using Copied::Copied;
    Holder(const Holder&) = delete;
    Holder(Holder&&) = default;
};
static int take(Holder a, int n) { return a.v + n; }
int main() {
    int (*volatile f)(long, int) = (int (*)(long, int))take;
    return f(1, 2);
}
