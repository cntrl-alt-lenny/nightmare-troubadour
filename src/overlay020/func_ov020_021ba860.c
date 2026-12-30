extern int func_ov020_021c45c8(int player, int cardId);
extern int func_ov020_021c4ac8(int player, int cardId);

int func_ov020_021ba860(int player) {
    if (func_ov020_021c45c8(player, 0x1468) == 0) {
        return 0;
    }
    if (func_ov020_021c4ac8(player, 0x1497) < 0) {
        return 0;
    }
    if (func_ov020_021c4ac8(player, 0x1498) < 0) {
        return 0;
    }
    if (func_ov020_021c4ac8(player, 0x1499) < 0) {
        return 0;
    }
    return func_ov020_021c4ac8(player, 0x149a) >= 0;
}
