typedef unsigned short u16;

extern unsigned int Card_GetAttribute(int id);

int func_ov000_021be3f4(const u16 *a, const u16 *b) {
    return Card_GetAttribute(*a) - Card_GetAttribute(*b);
}
