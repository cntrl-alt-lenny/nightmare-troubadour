typedef struct {
    void *unk0;
    int unk4;
    int unk8;
} ModelPalette;

typedef struct {
    int unk0;
    int unk4;
} FilePalette;

int func_0200e4c8(ModelPalette *dest, FilePalette *src, char *base, unsigned int count) {
    unsigned int i;

    for (i = 0; i < count; i++) {
        dest->unk0 = base + src[i].unk0;
        dest->unk4 = src[i].unk4;
        dest++;
    }
    return 1;
}
