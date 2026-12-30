typedef unsigned int u32;

extern int Ov020_IsCardActiveAt(int a, int b, u32 c);
extern int Ov020_SlotHasEffect(int player, int slot, int effectId);
extern int Ov020_GetSlotEffectValue(int player, int slot, int effectId);

int func_ov020_021c1150(int player, int slot) {
    if (Ov020_IsCardActiveAt(player, slot, 0x147d) != 0) {
        return 0;
    }
    if (Ov020_SlotHasEffect(player, 11, 0x15ff) != 0) {
        if (Ov020_GetSlotEffectValue(1 - player, 11, 0x15ff) != -1) {
            return 0;
        }
    }
    if (Ov020_SlotHasEffect(player, slot, 0x1619) != 0) {
        return 0;
    }
    if (Ov020_SlotHasEffect(player, slot, 0x1890) != 0) {
        return 0;
    }
    return Ov020_SlotHasEffect(player, 11, 0x1669) == 0;
}
