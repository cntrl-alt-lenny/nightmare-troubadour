extern unsigned int data_020961dc[];

void func_ov020_022617b0(int bonus) {
    if (bonus <= 7) {
        return;
    }
    data_020961dc[bonus / 32] |= 1u << (bonus % 32);
}
