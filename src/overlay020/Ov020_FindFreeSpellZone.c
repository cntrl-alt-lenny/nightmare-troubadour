extern int data_ov020_02276594[];
extern int Ov020_CountActiveCards(int id);
extern int func_ov020_021c3eac(int player);
extern int func_ov020_021c3274(int player, int slot);

int Ov020_FindFreeSpellZone(int player) {
    int i;
    int slot;

    if (Ov020_CountActiveCards(0x16df) != 0 && func_ov020_021c3eac(player) >= 5) {
        return -1;
    }
    for (i = 0; i < 5; i++) {
        slot = data_ov020_02276594[i] + 5;
        if (func_ov020_021c3274(player, slot) != 0) {
            return slot;
        }
    }
    return -1;
}
