extern int func_ov020_021be250(int player, int slot);
extern int func_ov020_021bac88(int player, int slot, int sourceId, int mask);

int func_ov020_021bac48(int player, int slot, int sourceId) {
    return func_ov020_021bac88(player, slot, sourceId, func_ov020_021be250(player, slot));
}
