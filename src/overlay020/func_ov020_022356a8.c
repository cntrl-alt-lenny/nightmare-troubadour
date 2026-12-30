typedef unsigned int u32;

extern int Ov020_GetSlotEffectValue(int player, int slot, int effectId);
extern int func_ov020_021e04ec(u32 packed, int copy, int value);
extern void Ov020_QueueRemoveSlotEffect(int player, int slot, int effectId, int value);

int func_ov020_022356a8(int turnPlayer) {
    int side;

    for (side = 0; side < 2; side++) {
        int player = turnPlayer ^ side;
        if (Ov020_GetSlotEffectValue(player, 0xb, 0x15b8) >= 0) {
            if (func_ov020_021e04ec((((u32)player << 31) & 0x80000000) | 0xa5015b8, 0, 0) == 0) {
                Ov020_QueueRemoveSlotEffect(player, 0xb, 0x15b8, 0);
            }
            return 0;
        }
    }
    return 1;
}
