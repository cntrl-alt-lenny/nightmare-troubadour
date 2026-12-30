extern int func_ov020_021c018c(int player, int slot, int a);

int func_ov020_02230e8c(int player) {
    int slot;

    for (slot = 0; slot < 5; slot++) {
        if (func_ov020_021c018c(player, slot, 1) != 0) {
            return 1;
        }
    }
    return 0;
}
