typedef unsigned char u8;

extern u8 gOv020_CardList[0x310];

int func_ov020_021b9e2c(void) {
    return *(int *)(gOv020_CardList + 0xc);
}
