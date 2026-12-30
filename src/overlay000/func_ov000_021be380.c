typedef unsigned short u16;
typedef unsigned int u32;

extern int data_ov000_021c7bc4[];
extern u32 Card_GetKind(int id);

int func_ov000_021be380(const u16 *a, const u16 *b) {
    u32 kind = Card_GetKind(*a);
    return data_ov000_021c7bc4[kind] - data_ov000_021c7bc4[Card_GetKind(*b)];
}
