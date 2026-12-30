// libstdc++ includes <stdio.h> from <string>, and from every header that includes <string>.
#include <queue>

int main() { return (std::string{P_tmpdir} + "/x").front() != '/'; }
