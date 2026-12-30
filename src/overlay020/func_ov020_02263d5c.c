extern unsigned int data_02097afc[];

void func_ov020_02263d5c(int bonus) {
    if (bonus <= 7) {
        return;
    }
    data_02097afc[bonus / 32] |= 1u << (bonus % 32);
}
