extern int func_ov020_021c018c(int player, int slot, int mode);
extern int Ov020_CanAttackDirectlyWithoutBlockers(int player, int slot);
extern int func_ov020_021bea58(int player, int slot);
extern int Ov020_CanAttackMonster(int player, int slot, int other, int otherSlot, int arg4);

int func_ov020_021c0254(int player, int slot, int mode) {
    int target;

    if (func_ov020_021c018c(player, slot, mode) == 0) {
        return 0;
    }
    if (Ov020_CanAttackDirectlyWithoutBlockers(player, slot) != 0) {
        return 1;
    }
    if (func_ov020_021bea58(player, slot) != 0) {
        return 1;
    }
    for (target = 0; target <= 4; target++) {
        if (Ov020_CanAttackMonster(player, slot, 1 - player, target, 1) != 0) {
            return 1;
        }
    }
    return 0;
}
