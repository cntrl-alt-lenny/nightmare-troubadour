extern void func_ov020_0224839c(int player, int slot, int *stats);
extern void func_ov020_02248210(int player, int slot, int *stats);

int func_ov020_02244db8(int viewer, int player) {
    int stats[6];
    int slot;
    int sum = 0;

    for (slot = 0; slot < 5; slot++) {
        if (viewer == player) {
            func_ov020_0224839c(player, slot, stats);
        } else {
            func_ov020_02248210(player, slot, stats);
        }
        sum += stats[4];
    }
    return sum;
}
