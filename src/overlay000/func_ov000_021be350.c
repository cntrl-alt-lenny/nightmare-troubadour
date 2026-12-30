typedef unsigned short u16;

extern unsigned int Card_GetIcon(int id);

int func_ov000_021be350(const u16 *a, const u16 *b) {
    return Card_GetIcon(*a) - Card_GetIcon(*b);
}
