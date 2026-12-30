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
extern int Ov020_SlotHasEffectValue(int player, int slot, int effectId, int value);
extern int Ov020_SlotHasEffect(int player, int slot, int effectId);

int Ov020_CanTribute(int tributingPlayer, int player, int slot) {
    if (func_ov020_021ca8b8(player, slot)->unk0 == 0) {
        return 0;
    }
    if (slot >= 5) {
        return 0;
    }
    if (Ov020_CountActiveCards(0x13f2) > 0) {
        return 0;
    }
    if (tributingPlayer != player) {
        if (Ov020_SlotHasEffectValue(player, slot, 0x13eb, tributingPlayer) == 0) {
            return 0;
        }
    }
    if (Ov020_SlotHasEffect(player, slot, 0x16a4) != 0) {
        return 0;
    }
    return Ov020_SlotHasEffect(player, slot, 0x12d1) == 0;
}
