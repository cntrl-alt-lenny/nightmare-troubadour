extern int Ov020_CountActiveCards(int id);
extern int func_ov020_021c0bfc(int player, int slot);

int func_ov020_021c76a0(int player, int slot) {
    int count = Ov020_CountActiveCards(0x138e);

    if (count > 0 && func_ov020_021c0bfc(player, slot) > 0) {
        return count;
    }
    return 0;
}
