typedef unsigned short u16;

extern int Card_GetFrame(int id);
extern u16 Card_GetSortOrder(int id);

int func_ov010_021bb77c(const void *left, const void *right) {
    const int *a = left;
    const int *b = right;

    int idA = *a;
    int idB = *b;
    int frameA = Card_GetFrame(idA);
    int frameB = Card_GetFrame(idB);

    if (frameA != frameB) {
        return frameA - frameB;
    }
    return Card_GetSortOrder(idA) - Card_GetSortOrder(idB);
}
