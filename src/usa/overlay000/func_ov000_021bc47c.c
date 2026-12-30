typedef unsigned short u16;

extern u16 Card_GetSortOrder(int id);

int func_ov000_021bc47c(const void *left, const void *right) {
    const u16 *a = left;
    const u16 *b = right;

    return Card_GetSortOrder(*a) - Card_GetSortOrder(*b);
}
