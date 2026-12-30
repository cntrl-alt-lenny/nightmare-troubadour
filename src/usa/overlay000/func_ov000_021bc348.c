typedef unsigned short u16;

extern unsigned int Card_GetAttribute(int id);

int func_ov000_021bc348(const void *left, const void *right) {
    const u16 *a = left;
    const u16 *b = right;

    return Card_GetAttribute(*a) - Card_GetAttribute(*b);
}
