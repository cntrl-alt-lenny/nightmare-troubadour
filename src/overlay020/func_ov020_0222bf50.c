extern void func_ov020_021e04ec(unsigned int command, int a, int b);

int func_ov020_0222bf50(int player, int value) {
    func_ov020_021e04ec((((unsigned int)player << 31) & 0x80000000) | 0x500000 | (value & 0xffff), 0, 0);
    return 0;
}
