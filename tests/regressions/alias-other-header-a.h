#pragma once
#include "alias-other-header-common.h"
using Num = short;
typedef unsigned Shared;
using div_t = unsigned char;
struct ldiv_t {
    char c;
};
using Class = Common;
using Second = Common;
using Enum = Color;
using Mixed = char;
using Tag = short;
using Count = short;
using Limit = short;
using Step = short;
namespace N {
using Item = char;
}
using N::Used;
using N::Row;
using N::End;
using List = char[18];
template <class T> using Box = T*;
template <class T> using Same = Num;
template <class T> concept Small = sizeof(T) == sizeof(Num);

inline int plain() { return sizeof(Num) + sizeof(N::Item) + sizeof(Class) + sizeof(Enum); }
template <class T> int function(T) { return sizeof(Num) + sizeof(Class) + sizeof(Mixed) + sizeof(Tag) + sizeof(Used); }
template <class T> int parameter(T, Num n = Num(70000)) { return n; }
template <class T, class U = Num> int argument(T) { return sizeof(U); }
template <Small T> int constrained(T) { return 1; }
template <class T> int constrained(T) { return 2; }
template <class T> struct Holder {
    T v;
    Num n;
    int member() { return sizeof(Num) + sizeof(N::Item); }
};
inline auto lambda = [](auto) { return sizeof(Num); };
