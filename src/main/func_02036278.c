typedef struct ImagePaletteProxy {
    unsigned char pad0[8];
    int unk8[3];
} ImagePaletteProxy;

void func_02036278(ImagePaletteProxy *proxy) {
    int i;

    for (i = 0; i < 3; i++) {
        proxy->unk8[i] = -1;
    }
}
