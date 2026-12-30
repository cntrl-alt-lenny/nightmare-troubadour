typedef unsigned short u16;
typedef unsigned int u32;

extern u32 Card_GetLevel(int id);

int func_ov000_021be3c0(const void *left, const void *right) {
    const u16 *a = left;
    const u16 *b = right;

    int level = Card_GetLevel(*a);
    return -level + Card_GetLevel(*b);
}
