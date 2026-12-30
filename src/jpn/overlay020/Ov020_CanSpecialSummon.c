extern int func_ov020_021c23c8(int player, int cardId);
extern int func_ov020_021c7c3c(int player);

int Ov020_CanSpecialSummon(int player) {
    if (func_ov020_021c23c8(player, 0x13ff) != 0) {
        return 0;
    }
    return func_ov020_021c7c3c(player);
}
