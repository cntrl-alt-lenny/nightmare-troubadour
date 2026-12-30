typedef unsigned short u16;

extern int func_0202745c(int id);

int func_ov000_021bc274(const void *left, const void *right) {
    const u16 *a = left;
    const u16 *b = right;

    return func_0202745c(*a) - func_0202745c(*b);
}
