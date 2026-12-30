// <dirent.h> reads <linux/limits.h>.
#include <dirent.h>
#if !defined(XATTR_SIZE_MAX) || PIPE_BUF != 4096
#error a name is not visible to the preprocessor
#endif
#define TEXT(x) #x
#define STRING(x) TEXT(x)
int main(void) { return XATTR_NAME_MAX != 255 || sizeof STRING(PIPE_BUF) != sizeof "4096"; }
