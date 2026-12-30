// expect-error: redefinition of 'f' as a different kind of entity: a namespace
struct W { friend int f(W) { return 1; } };
namespace f {}
int main() {}
