// flags: -Werror=attributes -Wno-attributes=two::known
// expect-error: unknown attribute namespace `two`
[[two::known]] int n;
[[two::unknown]] int m;
int main() {}
