// The places of a function where a call can throw share the code that destroys its objects. Whatever call throws, the
// objects made so far are destroyed once each, last first, and the exception stays the same. The size of that code
// grows with the number of objects and not with its square.
#include <exception>
#include <stdexcept>
#include <string>
#include <vector>

static int throw_at, calls, errors, during;
static std::vector<int> alive;

static int step() {
    if (++calls == throw_at) throw std::runtime_error("call " + std::to_string(calls));
    return calls;
}
struct Item {
    int id;
    Item() : id(step()) { alive.push_back(id); }
    ~Item() {
        if (alive.empty() || alive.back() != id) ++errors;
        if (!alive.empty()) alive.pop_back();
        during += std::uncaught_exceptions();
    }
    int use() const { return id; }
};
// Its destructor throws and catches an exception of its own.
struct Busy : Item {
    ~Busy() {
        try {
            throw id;
        } catch (int i) {
            if (i != id) ++errors;
        }
    }
};
static int sum(const Item& a, const Item& b, int c) { return a.id + b.id + c; }

static int blocks() {
    Item a;
    int n = step();
    {
        Busy b;
        n += step();
        if (n & 1) {
            Item c;
            n += sum(Item(), Busy(), step());
        } else {
            Item c[3];
            n += step();
        }
        n += step();
    }
    for (int i = 0; i < 3; ++i) {
        Busy d;
        if (step() % 3 == 1) continue;
        Item e;
        n += step();
    }
    return n + step();
}
static int handlers() {
    Item a;
    try {
        Busy b;
        step();
        Item c;
        step();
    } catch (int) {
        ++errors;
    }
    try {
        Item d;
        throw 5;
    } catch (int five) {
        Busy e;
        if (five != 5) ++errors;
        step();
        Item f;
        step();
    }
    try {
        Item g;
        step();
    } catch (const std::runtime_error&) {
        Busy h;
        throw;
    }
    return step();
}

template <class F> static bool every_call(F f) {
    throw_at = calls = 0;
    f();
    const int total = calls;
    for (throw_at = 1; throw_at <= total; ++throw_at) {
        calls = during = 0;
        const int first = throw_at;
        try {
            f();
            return false;
        } catch (const std::runtime_error& e) {
            if (e.what() != "call " + std::to_string(first)) return false;
        }
        if (!alive.empty() || errors || std::uncaught_exceptions() || (first > 1 && !during)) return false;
    }
    return total > 5;
}

#define TEN(m, d) m(d##0) m(d##1) m(d##2) m(d##3) m(d##4) m(d##5) m(d##6) m(d##7) m(d##8) m(d##9)
#define HUNDRED(m, d) TEN(m, d##0) TEN(m, d##1) TEN(m, d##2) TEN(m, d##3) TEN(m, d##4) \
    TEN(m, d##5) TEN(m, d##6) TEN(m, d##7) TEN(m, d##8) TEN(m, d##9)
#define OBJECT(n) std::string s##n = std::to_string(step()); size += s##n.size();
static std::size_t many() {
    std::size_t size = 0;
    HUNDRED(OBJECT, 1) HUNDRED(OBJECT, 2) HUNDRED(OBJECT, 3) HUNDRED(OBJECT, 4) HUNDRED(OBJECT, 5)
    return size;
}

int main() {
    if (!every_call(blocks)) return 1;
    if (!every_call(handlers)) return 2;
    throw_at = calls = 0;
    if (many() != 9 + 180 + 1203) return 3;
    calls = 0, throw_at = 400;
    try {
        many();
        return 4;
    } catch (const std::runtime_error& e) {
        return e.what() == std::string("call 400") ? 0 : 5;
    }
}
