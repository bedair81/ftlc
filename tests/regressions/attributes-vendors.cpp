// flags: -Werror=attributes -Wno-attributes=one::,two::known,__five__::__known__
// Warnings can be turned off for one attribute or for all of a vendor.
[[one::a, one::b(1), two::known, two::__known__]] static int n = 1;
[[using two: known, __known__(1, 2)]] [[using one: a]] static int k = 1;
#pragma GCC diagnostic push
#pragma GCC diagnostic ignored_attributes "three::known,four::,__six__::__known__"
#pragma GCC diagnostic pop
[[three::known, four::a]] static int m = 2;
// The underscores do not matter on either side.
[[five::known, six::known, __five__::known]] static int u = 0;
int main() { return n + m + k + u != 4; }
