// expect-error: use of undeclared identifier 'f'
namespace N {
struct W { friend int f(W) { return 1; } };
}
int main() { return N::f(N::W{}); }
