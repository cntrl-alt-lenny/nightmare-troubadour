extern int func_ov020_021be394(int player, int slot);
extern int func_ov020_021badcc(int player, int slot, int sourceId, int mask);

int func_ov020_021bad8c(int player, int slot, int sourceId) {
    return func_ov020_021badcc(player, slot, sourceId, func_ov020_021be394(player, slot));
}
