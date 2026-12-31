// expect-error: operands to '?:' have different types
// The template converts to T Class::* for every T, so no type is the best.
struct Class {
    int member;
};
struct Convert {
    operator int Class::*() const { return nullptr; }
    template <class T> operator T Class::*() const { return nullptr; }
};
struct Null {
    operator decltype(nullptr)() const { return nullptr; }
};
int main(int argc, char**) { return (argc ? Convert{} : Null{}) != nullptr; }
