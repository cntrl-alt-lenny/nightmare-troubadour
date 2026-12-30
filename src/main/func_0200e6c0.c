typedef struct {
    char unk0;
    char pad1[3];
    short unk4;
    short unk6;
    void *unk8;
    int unkc;
    void *unk10;
    int unk14;
    int unk18;
    int unk1c;
} ModelTexture;

typedef struct {
    int unk0;
    short unk4;
    short unk6;
    int unk8;
    int unkc;
    int unk10;
    int unk14;
    int unk18;
    int unk1c;
} FileTexture;

int func_0200e6c0(ModelTexture *dst, FileTexture *src, char *base, unsigned int count) {
    unsigned int i;

    for (i = 0; i < count; i++) {
        dst[i].unk0 = src[i].unk0;
        dst[i].unk4 = src[i].unk4;
        dst[i].unk6 = src[i].unk6;
        dst[i].unk8 = base + src[i].unk8;
        dst[i].unkc = src[i].unkc;
        dst[i].unk10 = base + src[i].unk10;
        dst[i].unk14 = src[i].unk14;
        dst[i].unk1c = src[i].unk18;
    }
    return 1;
}
