extern int Ov020_IsZoneFreeIncludingBattle(int player, int slot);
extern int Ov020_CountActiveCards(int id);
extern int Ov020_CountFieldCardsIncludingBattle(int player);

int Ov020_CountFreeMonsterZones(int player) {
    int count = 0;
    int slot;

    for (slot = 0; slot < 5; slot++) {
        if (Ov020_IsZoneFreeIncludingBattle(player, slot) != 0) {
            count++;
        }
    }
    if (Ov020_CountActiveCards(0x16df) != 0) {
        if (count >= 5 - Ov020_CountFieldCardsIncludingBattle(player)) {
            count = 5 - Ov020_CountFieldCardsIncludingBattle(player);
        }
        if (count <= 0) {
            count = 0;
        }
    }
    return count;
}
