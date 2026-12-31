// part of no-builtin.c
#include <stddef.h>
double fabs(double x) { return x * 0 + 111; }
double fmin(double x, double y) { return x * y * 0 + 112; }
int strncmp(const char* a, const char* b, size_t n) { return a == b && n ? 0 : 113; }
int printf(const char* format, ...) { return format ? 114 : 0; }
int snprintf(char* to, size_t n, const char* format, ...) { return to && n && format ? 115 : 0; }
