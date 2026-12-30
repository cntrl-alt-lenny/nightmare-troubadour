typedef unsigned int u32;

extern int func_ov020_021eef38(u32 packed, int copy, int value);

int func_ov020_0222c050(int player, u32 cardId) {
    u32 packed = (((u32)player << 31) & 0x80000000) | 0x500000 | (cardId & 0xffff);
    return func_ov020_021eef38(packed, 0, 0);
}
