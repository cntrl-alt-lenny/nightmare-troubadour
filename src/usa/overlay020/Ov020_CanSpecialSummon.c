extern int func_ov020_021c250c(int player, int cardId);
extern int func_ov020_021c7d80(int player);

int Ov020_CanSpecialSummon(int player) {
    if (func_ov020_021c250c(player, 0x13ff) != 0) {
        return 0;
    }
    return func_ov020_021c7d80(player);
}
