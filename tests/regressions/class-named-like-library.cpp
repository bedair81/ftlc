// A program's class, member or template parameter can have the name of a library class, also where a library template
// instantiates the members that use it.
#include <list>
#include <map>
#include <optional>
#include <set>
#include <utility>
#include <vector>

namespace app { namespace detail {
template <class T> class unique_ptr {
    T* p_;
public:
    explicit unique_ptr(T* p = nullptr) : p_(p) {}
    template <class U> unique_ptr(unique_ptr<U>&& o) : p_(o.release()) {}
    unique_ptr(unique_ptr&& o) noexcept : p_(o.release()) {}
    template <class U> unique_ptr& operator=(unique_ptr<U>&& o) { return reset(o.release()); }
    unique_ptr& operator=(unique_ptr&& o) noexcept { return reset(o.release()); }
    ~unique_ptr() { delete p_; }
    T* release() { return std::exchange(p_, nullptr); }
    unique_ptr& reset(T* p) { delete std::exchange(p_, p); return *this; }
    T* operator->() const { return p_; }
};

template <class T> struct optional {
    T value;
    template <class U> bool operator==(const optional<U>& o) const { return value == o.value; }
    template <class U> optional& operator=(const optional<U>& o) { value = T(o.value) + 1; return *this; }
};
} }

template <class T> struct Nested {
    T value;
    template <class U> struct optional {
        U u;
    };
    template <class U> using list = U*;
    using map = long;
    template <class U> Nested& operator=(const optional<U>& o) { value = o.u; return *this; }
    template <class U> Nested& operator=(const list<U>& o) { value = map(*o); return *this; }
    template <class U> Nested& operator=(const Nested<U>& o) { value = o.value; return *this; }
};
template <class set> struct Parameter {
    set value;
    set get() const { set copy = value; return copy; }
    bool operator==(const Parameter& o) const { return get() == o.get(); }
};

struct Base { int v; virtual ~Base() = default; };
struct Derived : Base {};

int main() {
    using app::detail::optional;
    using app::detail::unique_ptr;
    std::vector<unique_ptr<Base>> v;
    for (int i : {3, 2, 1}) {
        unique_ptr<Derived> d(new Derived);
        d->v = i;
        v.insert(v.begin(), std::move(d));
    }
    if (v.size() != 3 || v[0]->v != 1 || v[1]->v != 2 || v[2]->v != 3) return 1;
    v.erase(v.begin());
    if (v.size() != 2 || v[0]->v != 2) return 2;

    std::vector<optional<int>> a{{1}, {2}}, b{{1}, {2}};
    if (!(a == b)) return 3;
    a[0] = optional<long>{7};
    if (a[0].value != 8 || a == b) return 4;

    std::vector<Nested<int>> n{{1}, {2}};
    n.erase(n.begin());
    n[0] = Nested<int>::optional<long>{n[0].value + 3};
    std::vector<Parameter<int>> p{{1}, {2}}, q{{1}, {2}};
    return n[0].value != 5 || !(p == q);
}
