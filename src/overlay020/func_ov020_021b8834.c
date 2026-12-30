extern void Ov020_StartScreenCommand(int kind, int a, int b, int c);

void func_ov020_021b8834(int text, int count) {
    Ov020_StartScreenCommand(0x31, 9, text, count);
}
