// flags: -fno-builtin-strlen -fno-builtin
// files: no-builtin-defs.c
// With -fno-builtin every call reaches the function that the program itself defines: before the call, behind it or in
// another file. The other functions are still the library's.
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
double sqrt(double x) { return x * 0 + 101; }
double pow(double x, double y) { return x * y * 0 + 102; }
int strcmp(const char* a, const char* b) { return a == b ? 0 : 103; }
size_t strlen(const char* s) { return s ? 104 : 0; }
double exp2(double x) { return x <= 0 ? 106 : 1 + exp2((double)((int)x - 1)); }
int sprintf(char* to, const char* format, ...) { return to && format ? 105 : 0; }
static int calls;
double fma(double x, double y, double z) { return calls++ < 3 ? fma(x, y, z) : 5; }
float fmaf(float x, float y, float z) { return z == 0 ? 50 : fmaf(x, y, 0) + 1; }
int main(int argc, char** argv) {
    volatile double x = argc + 1.5;
    char text[8] = "ab";
    (void)argv;
    int ok = sqrt(x) == 101 && sqrt(argc) == 101 && sqrt(4.0) == 101 && pow(x, 2) == 102 && exp2(x) == 108;
    ok = ok && strcmp(text, "ab") == 103 && strcmp("a", "b") == 103 && strlen("abc") == 104;
    ok = ok && sprintf(text, "%d", argc) == 105 && sprintf(text, "a") == 105 && text[0] == 'a';
    ok = ok && fabs(-x) == 111 && fabs(-1.0) == 111 && fmin(x, 1) == 112 && strncmp(text, "ab", 2) == 113;
    ok = ok && printf("%d\n", argc) == 114 && printf("a\n") == 114 && snprintf(text, 8, "%d", argc) == 115;
    ok = ok && fmax(x, 1) == 121 && fmax(1, 2) == 121 && abs(-argc) == 122 && abs(-2) == 122 && llabs(-2) == 123;
    ok = ok && __builtin_fabs(-x) == x && __builtin_abs(-argc) == argc && floor(x) == 2 && labs(-3) == 3;
    ok = ok && fmaf((float)x, 2, 1) == 51;
    ok = ok && fma(x, 2, 1) == 5 && calls == 4 && __builtin_fma(x, 2, 1) == 5 && calls == 5;
    return ok ? 0 : 1;
}
double fmax(double x, double y) { return x * y * 0 + 121; }
int abs(int x) { return x * 0 + 122; }
long long llabs(long long x) { return x * 0 + 123; }
