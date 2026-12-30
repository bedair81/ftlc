// A block-scope `extern const T X;` gives X external linkage, so the `const T X = v;` that follows it at namespace
// scope defines that same variable ([basic.link]/3), not a second one with internal linkage. An inline body read 0
// from the second variable, and a plain one was rejected with "'COUNT' is declared but never defined".

namespace plain {
int read() { extern const int COUNT; return COUNT; }
const int COUNT = 7;
}

namespace inl {
inline int read() { extern const int COUNT; return COUNT; }
const int COUNT = 7;
}

namespace member {
struct S {
    static int read() { extern const int COUNT; return COUNT; }
};
const int COUNT = 7;
}

namespace spec {
template <int>
struct S;
template <>
struct S<0> {
    static int read() { extern const int COUNT; return COUNT; }
};
const int COUNT = 7;
}

namespace tmpl {
template <class T>
struct S {
    static T read() { extern const T VALUE; return VALUE; }
};
const long VALUE = 7;
}

namespace late {  // the definition comes first, so COUNT is internal and the declaration in the body shares it
const int COUNT = 7;
int read() { extern const int COUNT; return COUNT; }
}

namespace aggregate {
struct P {
    int x, y;
};
int read() { extern const P POINT; return POINT.x + POINT.y; }
const P POINT{3, 4};
}

namespace arrays {
int sized() { extern const int ROW[3]; return ROW[0] + ROW[1] + ROW[2]; }
const int ROW[3] = {1, 2, 4};
int unsized() { extern const int TAIL[]; return TAIL[0] + TAIL[1]; }
const int TAIL[] = {5, 2};
}

namespace constexpr_def {
int read() { extern const int COUNT; return COUNT; }
constexpr int COUNT = 7;
}

namespace shadowed {
int by_param(int COUNT) { return COUNT; }
int by_local() {
    int COUNT = 3;
    return COUNT;
}
int read() { extern const int COUNT; return COUNT; }
const int COUNT = 7;
}

namespace in_lambda {
int read() {
    return [] {
        extern const int COUNT;
        return COUNT;
    }();
}
const int COUNT = 7;
}

namespace extern_def {  // the two forms that already worked
int read() { extern const int COUNT; return COUNT; }
extern const int COUNT = 7;
}

namespace declared_outside {
extern const int COUNT;
int read() { return COUNT; }
const int COUNT = 7;
}

namespace other {  // no declaration of its own COUNT in a body: this one stays internal
const int COUNT = 99;
int read() { return COUNT; }
}

int global_read() { extern const int GCOUNT; return GCOUNT; }
const int GCOUNT = 7;

int main() {
    if (plain::read() != 7) return 1;
    if (inl::read() != 7) return 2;
    if (member::S::read() != 7) return 3;
    if (spec::S<0>::read() != 7) return 4;
    if (tmpl::S<long>::read() != 7) return 5;
    if (late::read() != 7) return 6;
    if (aggregate::read() != 7) return 7;
    if (arrays::sized() != 7) return 8;
    if (arrays::unsized() != 7) return 9;
    if (constexpr_def::read() != 7) return 10;
    if (shadowed::read() != 7 || shadowed::by_param(1) != 1 || shadowed::by_local() != 3) return 11;
    if (in_lambda::read() != 7) return 12;
    if (extern_def::read() != 7) return 13;
    if (declared_outside::read() != 7) return 14;
    if (other::read() != 99) return 15;
    if (global_read() != 7) return 16;
    return 0;
}
