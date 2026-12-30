extern int Ov020_CountActiveCards(int id);
extern int func_ov020_021c0d40(int player, int slot);

int func_ov020_021c77e4(int player, int slot) {
    int count = Ov020_CountActiveCards(0x138e);

    if (count > 0 && func_ov020_021c0d40(player, slot) > 0) {
        return count;
    }
    return 0;
}
