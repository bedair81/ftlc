// <limits.h> reads <linux/limits.h>. PIPE_BUF expands in the text, and #undef removes it.
#include <limits.h>
#if !defined(XATTR_SIZE_MAX) || PIPE_BUF != 4096
#error a name is not visible to the preprocessor
#endif
#define TEXT(x) #x
#define STRING(x) TEXT(x)
static const char text[] = STRING(PIPE_BUF);
#undef PIPE_BUF
#ifdef PIPE_BUF
#error PIPE_BUF is still defined
#endif
int main(void) { return XATTR_NAME_MAX != 255 || sizeof text != sizeof "4096"; }
