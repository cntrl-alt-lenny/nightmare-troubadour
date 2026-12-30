typedef unsigned short u16;

extern int Ov020_StartScreenCommand(int kind, int a, int b, int c);

void func_ov020_021b886c(int text, int low, int high) {
    Ov020_StartScreenCommand(0x31, 7, text, (u16)low | ((unsigned int)(u16)high << 16));
}
