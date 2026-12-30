extern void func_ov020_021c73f0(int player, int slot, int *stats);

int func_ov020_021c6fc0(int player, int slot) {
    int stats[6];

    func_ov020_021c73f0(player, slot, stats);
    return stats[5];
}
