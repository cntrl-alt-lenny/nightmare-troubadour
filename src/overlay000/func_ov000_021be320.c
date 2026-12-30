typedef unsigned short u16;

extern int func_02027604(int id);

int func_ov000_021be320(const void *left, const void *right) {
    const u16 *a = left;
    const u16 *b = right;

    return func_02027604(*a) - func_02027604(*b);
}
