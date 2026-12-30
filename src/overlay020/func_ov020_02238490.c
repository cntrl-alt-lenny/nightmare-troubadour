typedef unsigned int u32;

extern int Ov020_GetSlotEffectValue(int player, int slot, int effectId);
extern int func_ov020_021e04ec(u32 packed, int copy, int value);
extern void Ov020_QueueRemoveSlotEffect(int player, int slot, int effectId, int value);

int func_ov020_02238490(int player) {
    if (Ov020_GetSlotEffectValue(player, 0xb, 0x140c) >= 0) {
        if (func_ov020_021e04ec((((unsigned int)player << 31) & 0x80000000) | (0x450u << 16) | 0x140cu, 0, 0) == 0) {
            Ov020_QueueRemoveSlotEffect(player, 0xb, 0x140c, 0);
        }
        return 0;
    }
    return 1;
}
