extern void Ov020_StartScreenCommand(int kind, int a, int b, int c);

void func_ov020_021b89c8(int text) {
    Ov020_StartScreenCommand(0x31, 2, text, 0);
}
