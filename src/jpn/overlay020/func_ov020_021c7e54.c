extern int Ov020_CountActiveCards(int id);
extern int func_ov020_021c7d7c(int player);
extern int Ov020_SlotHasCurrentTurnEffect(int player, int slot, int effectId);
extern int Ov020_SlotHasEffectValue(int player, int slot, int effectId, int value);
extern int Ov020_SlotHasEffect(int player, int slot, int effectId);

int func_ov020_021c7e54(int player) {
    if (Ov020_CountActiveCards(0x135d) != 0 && func_ov020_021c7d7c(player) == 0) {
        return 0;
    }
    if (Ov020_SlotHasCurrentTurnEffect(player, 11, 0x15ad) != 0) {
        return 0;
    }
    if (Ov020_SlotHasEffectValue(player, 11, 0x1679, 1) != 0) {
        return 0;
    }
    return Ov020_SlotHasEffect(player, 11, 0x1578) == 0;
}
