// expect-error: use of 'k', an automatic variable of the enclosing function
// A default argument can use the size of the variable, but not its value.
auto make(int k) {
    return [](auto x, int n = k + sizeof(k)) { return n + x; };
}
int main() { return make(3)(1); }
