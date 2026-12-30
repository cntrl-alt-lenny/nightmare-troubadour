extern unsigned int data_0209623c[];

void func_ov020_02261a44(int bonus) {
    if (bonus <= 7) {
        return;
    }
    data_0209623c[bonus / 32] |= 1u << (bonus % 32);
}
