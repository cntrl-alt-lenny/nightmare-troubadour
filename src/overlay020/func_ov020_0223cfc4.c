extern int Ov020_FindFreeMonsterZone(int player);
extern int Ov020_CanTribute(int tributingPlayer, int player, int slot);
extern int func_ov020_021c3768(int tributingPlayer, int player, int slot);
extern int func_ov020_021c3a58(int player, int slot);

int func_ov020_0223cfc4(int player, int useGeneralCheck) {
    int slot;

    if (Ov020_FindFreeMonsterZone(player) >= 0) {
        return 1;
    }
    for (slot = 0; slot <= 4; slot++) {
        int canTribute;

        if (useGeneralCheck != 0) {
            canTribute = Ov020_CanTribute(player, player, slot);
        } else {
            canTribute = func_ov020_021c3768(player, player, slot);
        }
        if (canTribute != 0 && func_ov020_021c3a58(player, slot) != 0) {
            return 1;
        }
    }
    return 0;
}
