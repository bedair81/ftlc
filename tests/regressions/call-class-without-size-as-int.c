// flags: -Werror=function-pointer-cast
// expect-error: a call through this pointer does not reach 'second'
// A structure of only a zero-length array takes no register, so it does not stand for an integer.
struct Empty {
    int none[0];
};
static int second(struct Empty e, int n) {
    (void)e;
    return n;
}
int main(void) {
    int (*volatile f)(int) = (int (*)(int))second;
    return f(7) - 7;
}
