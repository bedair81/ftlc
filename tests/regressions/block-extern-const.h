// The bodies that read the constants hold the only declarations of them, and nothing may ever call such a body.
#pragma once

namespace opt {
struct Info {
    static int count() {
        extern const int COUNT;
        return COUNT;
    }
    static bool on() {
        extern const bool ON;
        return ON;
    }
    static int unread() {  // nothing calls this: the unit that defines SPARE may never read the body
        extern const int SPARE;
        return SPARE;
    }
};
template <class T> int generic() {  // not a declaration of WIDTH before it is instantiated
    extern const int WIDTH;
    return WIDTH;
}
inline int plain() {
    extern const int PLAIN;
    return PLAIN;
}
struct Table {
    static int read() {
        extern const int ROWS[2], *const FIRST;
        extern int (*const CALL)(int);
        return ROWS[1] + *FIRST + CALL(1);
    }
    int next(int x) { return x + 1; }
    static int by_member() {
        extern int (Table::*const MEMBER)(int);
        extern const int(PAREN);
        Table t;
        return (t.*MEMBER)(PAREN);
    }
};
inline int by_default(int x = [] {
    extern const int DEFAULT;
    return DEFAULT;
}()) {
    return x;
}
}

inline int check() {
    if (opt::Info::count() != 7) return 1;
    if (!opt::Info::on()) return 2;
    if (opt::plain() != 9) return 3;
    if (opt::Table::read() != 10) return 4;
    if (opt::Table::by_member() != 12 || opt::by_default() != 13) return 8;
    return 0;
}
