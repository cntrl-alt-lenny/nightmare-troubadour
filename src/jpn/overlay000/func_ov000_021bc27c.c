typedef unsigned short u16;
typedef unsigned int u32;

extern u32 Card_GetIcon(int id);
extern u32 Card_GetType(int id);

int func_ov000_021bc27c(const void *left, const void *right) {
    const u16 *a = left;
    const u16 *b = right;

    u32 iconA = Card_GetIcon(*a);
    u32 typeA = Card_GetType(*a);
    u32 typeB = Card_GetType(*b);

    return iconA + ((typeA - typeB) << 8) - Card_GetIcon(*b);
}
