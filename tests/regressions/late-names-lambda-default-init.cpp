// expect-error: use of 'k', an automatic variable of the enclosing function
int main() {
    int k = 2;
    auto l = [k = 3](auto x, int n = sizeof(k) + k) { return n + k + x; };
    return l(1);
}
