// flags: -Werror=attributes
// expect-error: FTLC does not support the attribute 'not_an_attribute': ignored [-Werror=attributes]
template <class T> int f(T t) {
    if (t) [[likely, not_an_attribute]] return 1;
    return 0;
}
int main() { return f(0); }
