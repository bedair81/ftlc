// flags: -Werror=function-pointer-cast
// expect-error: a call through this pointer does not reach 'take'
// A class whose copy and move constructors are all deleted is passed by address.
struct Token {
    int v;
    Token(int v) : v(v) {}
    Token(const Token&) = delete;
};
static int take(Token a, int n) { return a.v + n; }
int main() {
    int (*volatile f)(long, int) = (int (*)(long, int))take;
    return f(1, 2);
}
