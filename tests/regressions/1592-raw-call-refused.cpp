// A call of machine code whose type FTLC cannot pass ends the program with a message. It does not return 0.
#include <signal.h>
#include <unistd.h>

struct Pair {
  long a, b;
};
void* volatile code = (void*)0x10000000;

int main() {
  signal(SIGABRT, [](int) { _exit(0); });
  return 1 + int(reinterpret_cast<long (*)(Pair)>(code)({1, 2}));
}
