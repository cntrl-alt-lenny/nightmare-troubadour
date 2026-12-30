extern int Ov020_SlotHasEffectValue(int player, int slot, int effect, int value);

int func_ov020_021c7efc(int player) {
    return Ov020_SlotHasEffectValue(player, 0xb, 0x1679, 2) == 0;
}
