// A class inside a lambda looks names up where the lambda is written, not in the function that is compiled when the
// lambda is read: that of a class which uses the member.
template <class Q> struct Members {
    static constexpr int k = 4;
    int argument = [] {
        struct L { int f(int x = k) { return x; } };
        return L{}.f();
    }();
    int constructor = [] {
        struct L {
            int v;
            L(int x = k) : v(x) {}
        };
        return L{}.v;
    }();
    int generic = [](auto) {
        struct L { int f(int x = k) { return x; } };
        return L{}.f();
    }(1);
    int body = [] {
        struct L {
            int field = k;
            int f() { return k + field; }
        };
        return L{}.f();
    }();
    int nested = [] {
        return [] {
            struct L { int f(int x = k) { return x; } };
            return L{}.f();
        }();
    }();
    static int in_default(int v = [] {
        struct L { int f() { return k; } };
        return L{}.f();
    }()) {
        return v;
    }
    bool good() {
        return argument == 4 && constructor == 4 && generic == 4 && body == 8 && nested == 4 && in_default() == 4;
    }
};
struct Plain {
    static constexpr int k = 4;
    int argument = [] {
        struct L { int f(int x = k) { return x; } };
        return L{}.f();
    }();
    int body = [] {
        struct L { int f() { return k; } };
        return L{}.f();
    }();
};
struct Unused : Plain {};  // only main makes one, so no class is around the use
struct User {
    static constexpr int k = 50;
    template <class T> bool good() { return T{}.good() && T::in_default() == 4; }
    bool plain() { return Plain{}.argument == 4 && Plain{}.body == 4; }
};

int main() {
    if (Unused{}.argument != 4 || Unused{}.body != 4 || !User{}.plain()) return 1;
    return User{}.good<Members<int>>() ? 0 : 2;
}
