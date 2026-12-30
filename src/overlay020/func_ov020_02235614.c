typedef unsigned char u8;
typedef unsigned int u32;

extern int Ov020_GetSlotEffectValue(int player, int slot, int effectId);
extern int func_ov020_021e04ec(u32 packed, int copy, int value);
extern void Ov020_QueueRemoveSlotEffect(int player, int slot, int effectId, int value);

int func_ov020_02235614(int turnPlayer) {
    int i;

    for (i = 0; i < 2; i++) {
        int player = turnPlayer ^ i;
        int value = Ov020_GetSlotEffectValue(player, 0xb, 0x16b9);

        if (value >= 0) {
            if (func_ov020_021e04ec((((unsigned int)player << 31) & 0x80000000) | 0xa4f16b9, (u8)value, 0) == 0) {
                Ov020_QueueRemoveSlotEffect(player, 0xb, 0x16b9, 0);
            }
            return 0;
        }
    }
    return 1;
}
