extern int Ov020_IsZoneFreeIncludingBattle(int player, int slot);
extern int Ov020_CountActiveCards(int id);
extern int func_ov020_021c3eac(int player);

int Ov020_CountFreeMonsterZones(int player) {
    int count = 0;
    int slot;

    for (slot = 0; slot < 5; slot++) {
        if (Ov020_IsZoneFreeIncludingBattle(player, slot) != 0) {
            count++;
        }
    }
    if (Ov020_CountActiveCards(0x16df) != 0) {
        if (count >= 5 - func_ov020_021c3eac(player)) {
            count = 5 - func_ov020_021c3eac(player);
        }
        if (count <= 0) {
            count = 0;
        }
    }
    return count;
}
