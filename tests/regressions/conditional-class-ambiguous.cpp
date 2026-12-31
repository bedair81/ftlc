// expect-error: converts to both
struct Node {};
struct A {
    operator Node*() const { return nullptr; }
    operator int() const { return 0; }
};
struct B {
    operator Node*() const { return nullptr; }
    operator int() const { return 0; }
};
int main(int argc, char**) { return (argc ? A{} : B{}) != 0; }
