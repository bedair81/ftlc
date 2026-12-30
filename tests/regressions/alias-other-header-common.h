#pragma once
struct Common {
    int q[3];
};
enum Color : char { red };
namespace N {
struct Used {
    char c[5];
};
template <class T> struct List {
    T t[5];
};
template <class T> using Row = T[5];
struct End {
    char c[9];
};
}
