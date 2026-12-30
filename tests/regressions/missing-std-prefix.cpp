// expect-error: use of undeclared identifier 'unique_ptr'
#include <memory>
template <class T> struct Holder { unique_ptr<T> p; };
int main() { Holder<int> h; }
