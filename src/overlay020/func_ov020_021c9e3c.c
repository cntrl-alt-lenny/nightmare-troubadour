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
extern int Ov020_CountActiveCards(int id);
extern int Ov020_SlotHasCurrentTurnEffect(int player, int slot, int effectId);
extern int Ov020_SlotHasEffectValue(int player, int slot, int effectId, int value);

int func_ov020_021c9e3c(int player) {
    if ((func_ov020_021ca8b8(player, 11)->unk14 >> 21) & 1) {
        return 0;
    }
    if (Ov020_CountActiveCards(0x147f) != 0) {
        return 0;
    }
    if (Ov020_CountActiveCards(0x12b1) != 0) {
        return 0;
    }
    if (Ov020_SlotHasCurrentTurnEffect(player, 11, 0x15ad) != 0) {
        return 0;
    }
    return Ov020_SlotHasEffectValue(player, 11, 0x1679, 1) == 0;
}
