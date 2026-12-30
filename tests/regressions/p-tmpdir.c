// <stdio.h> names the directory of temporary files.
#include <stdio.h>
#include <string.h>

#ifndef P_tmpdir
#error P_tmpdir is not visible to the preprocessor
#endif

int main(void) {
    char name[64] = P_tmpdir "/testXXXXXX";
    return strcmp(name, P_tmpdir "/testXXXXXX") || P_tmpdir[0] != '/';
}
