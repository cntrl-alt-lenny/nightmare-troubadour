typedef unsigned int u32;
typedef unsigned short u16;

extern int func_ov020_021bc178(int player, int slot, int effectId);
extern void Ov020_QueueUpdateEffectNodeToClear(int player, int slot, int effectId, int value);
extern int func_ov020_021e04ec(u32 packed, int copy, int value);

int func_ov020_02237a04(int player, int effectId) {
    int value = func_ov020_021bc178(player, 0xb, effectId);

    if (value >= 0) {
        u32 packed;

        Ov020_QueueUpdateEffectNodeToClear(player, 0xb, effectId, value);
        packed = (((unsigned int)player << 31) & 0x80000000) | (0x44eu << 16);
        packed |= effectId & 0xffff;
        func_ov020_021e04ec(packed, (u16)value, 0);
        return 0;
    }
    return 1;
}
