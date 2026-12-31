// expect-error: operands to '?:' have different types
// The template converts to const T* for every T, so no type is the best.
struct Convert {
    operator int*() const { return nullptr; }
    template <class T> operator const T*() const { return nullptr; }
};
struct Null {
    operator decltype(nullptr)() const { return nullptr; }
};
int main(int argc, char**) { return (argc ? Convert{} : Null{}) != nullptr; }
