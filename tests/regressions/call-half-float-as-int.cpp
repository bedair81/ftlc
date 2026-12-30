// flags: -Werror=function-pointer-cast
// expect-error: a call through this pointer does not reach 'take'
// _Float16 is passed in a floating-point register.
static int take(_Float16 a, int n) { return int(a) + n; }
int main() {
    int (*volatile f)(long, int) = (int (*)(long, int))take;
    return f(1, 2);
}
