typedef unsigned int u32;

typedef struct {
    u32 unk0 : 13;
    u32 unk0_13 : 19;
    u32 pad4[2];
    int unkC;
    u32 pad10;
    u32 unk14;
} Unk_021ca8b8;

extern Unk_021ca8b8 *func_ov020_021ca8b8(int player, int slot);
extern int Ov020_GetSlotEffectValue(int player, int slot, int effectId);

int func_ov020_02235e90(int player) {
    int slot;

    for (slot = 0; slot <= 4; slot++) {
        if (func_ov020_021ca8b8(player, slot)->unk0 != 0) {
            if (Ov020_GetSlotEffectValue(player, slot, 0x151e) == 1) {
                return slot;
            }
        }
    }
    return -1;
}
