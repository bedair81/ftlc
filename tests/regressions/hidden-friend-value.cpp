// expect-error: use of undeclared identifier 'f'
namespace N {
struct W { friend int f(W) { return 1; } };
int (*p)(W) = f;
}
int main() {}
