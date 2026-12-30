// reinterpret_cast to a function pointer type must reach the same functions as the C-style cast. A C-style cast
// also helps other calls through its target type, so every call here has a type of its own.
using Word = unsigned long;

static Word small(int n, unsigned char k) { return Word(n) * 100 + k; }
static double real(short n, double d) { return n + d; }
template <class R, class... A> void* any(R (*f)(A...)) { return reinterpret_cast<void*>(f); }

int main() {
    void* volatile table[] = {any(small), any(real)};
    if (reinterpret_cast<Word (*)(Word, Word)>(table[0])(1, 0x102) != 102) return 1;
    auto kept = reinterpret_cast<double (*)(Word, double)>(table[1]);
    if (kept(0x10004, 0.5) != 4.5) return 2;
    Word (*volatile direct)(int, unsigned char) = small;
    if (reinterpret_cast<Word (*)(int, int)>(direct)(2, 0x103) != 203) return 3;
    if (((Word (*)(int, Word))table[0])(3, 0x104) != 304) return 4;
    return reinterpret_cast<Word (*)(Word, Word)>(Word(0)) != nullptr;
}
