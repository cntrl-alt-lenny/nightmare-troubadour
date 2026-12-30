extern void func_ov020_021e04ec(unsigned int command, int a, int b);

int Ov020_TriggerAreaEffectById(int player, int value) {
    func_ov020_021e04ec(((player << 31) & 0x80000000) | 0x500000 | (value & 0xffff), 0, 0);
    return 0;
}
