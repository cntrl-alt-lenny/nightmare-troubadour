extern unsigned int data_02097afc[];

int func_ov020_02263db0(int bonus) {
    if (bonus <= 7) {
        return 0;
    }
    if (bonus >= 0x58) {
        return 0;
    }
    return !((data_02097afc[bonus / 32] >> (bonus % 32)) & 1);
}
