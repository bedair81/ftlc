// C structures of the size 0: constant initializers, and pointers that step by 0 bytes.
struct Empty {};
struct Zero { int a[0]; };
struct Bits { int a[]; };
struct Row { struct Zero x[3]; int n; };
_Static_assert(sizeof(struct Empty) == 0 && sizeof(struct Zero[4]) == 0 && sizeof(struct Row) == 4, "");

static struct Zero zeros[2] = {{{}}, {{}}};
static struct Bits filled = {{1, 2, 3}};
static struct Zero grid[2][2] = {{{}, {}}, {{}, {}}};
static int none[2][0] = {{}, {}};
static struct Row row = {{{{}}, {{}}, {{}}}, 5};

int main(int argc, char** argv) {
    (void)argv;
    struct Empty several[4], *p = several;
    if (p + argc != several || ++p != several || &zeros[argc] != zeros) return 1;
    if (sizeof grid + sizeof none || &grid[argc][argc] != &grid[0][0]) return 3;
    return filled.a[argc + 1] == 3 && row.n == 5 ? 0 : 2;
}
