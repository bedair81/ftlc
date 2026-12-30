// flags: -Werror=attributes -Wno-attributes=two::known
// expect-error: unknown attribute namespace `two`
[[using two: known]] int n;
[[using two: known, other]] int m;
int main() {}
