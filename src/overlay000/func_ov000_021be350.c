typedef unsigned short u16;

extern unsigned int Card_GetIcon(int id);

int func_ov000_021be350(const void *left, const void *right) {
    const u16 *a = left;
    const u16 *b = right;

    return Card_GetIcon(*a) - Card_GetIcon(*b);
}
