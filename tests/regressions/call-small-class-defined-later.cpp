// files: call-small-class-defined-later-helper.cpp
#include "call-small-class-defined-later.h"
int main() {
    void* volatile p = (void*)DefinedLater::first;
    return ((int (*)(long, int, int, int, int, int, int))p)(5, 0, 0, 0, 0, 0, 0) == 5 ? 0 : 1;
}
