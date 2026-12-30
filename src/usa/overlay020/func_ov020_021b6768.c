typedef unsigned short u16;

extern int func_ov020_02255320(int kind, int a, int b, int c);

void func_ov020_021b6768(int text, int low, int high) {
    func_ov020_02255320(0x31, 10, text, (u16)low | ((unsigned int)(u16)high << 16));
}
