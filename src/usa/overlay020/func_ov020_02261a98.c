extern unsigned int data_0209623c[];

int func_ov020_02261a98(int bonus) {
    if (bonus <= 7) {
        return 0;
    }
    if (bonus >= 0x58) {
        return 0;
    }
    return !((data_0209623c[bonus / 32] >> (bonus % 32)) & 1);
}
