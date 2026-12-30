extern unsigned int data_020961dc[];

int func_ov020_02261804(int bonus) {
    if (bonus <= 7) {
        return 0;
    }
    if (bonus >= 0x58) {
        return 0;
    }
    return !((data_020961dc[bonus / 32] >> (bonus % 32)) & 1);
}
