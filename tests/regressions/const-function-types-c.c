// part of const-function-types.cpp
int first_plus(const void* p, unsigned long n) { return *(const char*)p + (int)n; }
static int first(const char* s) { return *s; }
int (*c_target(void))(const char*) { return first; }

enum color { RED, BLUE };
static int shade(enum color c) { return c == BLUE ? 5 : 1; }
int (*c_shade(void))(enum color) { return shade; }
