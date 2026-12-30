extern int func_ov020_021c0448(int player, int slot);
extern int func_ov020_021bce80(int player, int slot, int sourceId, int mask);

int func_ov020_021bce40(int player, int slot, int sourceId) {
    return func_ov020_021bce80(player, slot, sourceId, func_ov020_021c0448(player, slot));
}
