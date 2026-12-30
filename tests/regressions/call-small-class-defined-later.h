#pragma once
template <class T> struct Late { T value; };
// Defined by a file that comes after the one with the call. More than six integer arguments, because the general
// dispatcher serves the smaller calls.
struct DefinedLater { static int first(Late<int> p, int, int, int, int, int, int); };
