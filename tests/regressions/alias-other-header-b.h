#pragma once
#include "alias-other-header-common.h"
using Num = double;
typedef unsigned Shared;
struct Class {
    int id;
};
using Second = N::Used;
using Enum = int;
struct Mixed {
    int x[4];
};
enum class Tag : long { one = 1 };
using Used = double;
using N::List;
template <class T> using Row = T[5];
namespace N {
using Item = double;
}
template <class T> using Box = T;
inline int other() { return sizeof(Num) + sizeof(N::Item); }
template <class T> int function(T, T) { return sizeof(Num) + sizeof(Mixed) + sizeof(Tag) + sizeof(Used); }
// The end of the header comes right after this name.
using N::End;
