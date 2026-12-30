extern int func_ov020_021c0448(int player, int slot);

int func_ov020_021c0420(int player, int slot, int opposing) {
    return ((opposing + 1) & func_ov020_021c0448(player, slot)) > 0;
}
