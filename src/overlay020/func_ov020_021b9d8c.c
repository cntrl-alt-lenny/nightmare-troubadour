typedef unsigned short u16;

extern u16 gOv020_CardListAreas[];

int func_ov020_021b9d8c(int index) {
    return gOv020_CardListAreas[index] & 0x1f;
}
