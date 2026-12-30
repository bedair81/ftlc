// expect-error: use of 'k', an automatic variable of the enclosing function
// A default argument cannot use the value of a variable around the lambda.
int main() {
    int k = 2;
    auto l = [k](auto x, int n = k + 1) { return n + k + x; };
    return l(1);
}
