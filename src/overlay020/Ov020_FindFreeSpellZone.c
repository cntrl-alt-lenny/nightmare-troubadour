extern int data_ov020_02276594[];
extern int Ov020_CountActiveCards(int id);
extern int Ov020_CountFieldCardsIncludingBattle(int player);
extern int Ov020_IsZoneEmptyAndUsable(int player, int slot);

int Ov020_FindFreeSpellZone(int player) {
    int i;
    int slot;

    if (Ov020_CountActiveCards(0x16df) != 0 && Ov020_CountFieldCardsIncludingBattle(player) >= 5) {
        return -1;
    }
    for (i = 0; i < 5; i++) {
        slot = data_ov020_02276594[i] + 5;
        if (Ov020_IsZoneEmptyAndUsable(player, slot) != 0) {
            return slot;
        }
    }
    return -1;
}
