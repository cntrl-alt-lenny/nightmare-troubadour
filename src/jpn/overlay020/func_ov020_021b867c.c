extern int func_ov020_021c23c8(int player, int cardId);
extern int Ov020_FindFaceUpSpellOrTrap(int player, int cardId);

int func_ov020_021b867c(int player) {
    if (func_ov020_021c23c8(player, 0x1468) == 0) {
        return 0;
    }
    if (Ov020_FindFaceUpSpellOrTrap(player, 0x1497) < 0) {
        return 0;
    }
    if (Ov020_FindFaceUpSpellOrTrap(player, 0x1498) < 0) {
        return 0;
    }
    if (Ov020_FindFaceUpSpellOrTrap(player, 0x1499) < 0) {
        return 0;
    }
    return Ov020_FindFaceUpSpellOrTrap(player, 0x149a) >= 0;
}
