// files: hidden-friend-units-2.cpp
// A redeclaration makes a friend visible in its own file only, and the next file still finds the friend.
template <class T> int f(T*) { return 10; }
#include "hidden-friend-units.hpp"
int f(W);
int (*first())(W) { return f; }
namespace Q {
int h(V);
int (*second())(V) { return h; }
}
