#pragma once
struct W {
    friend int f(W) { return 1; }
    friend int g(W) { return 2; }
};
namespace Q {
struct V {
    friend int h(V) { return 4; }
};
}
