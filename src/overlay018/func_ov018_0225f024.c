typedef struct {
    unsigned short count;
} AnimationBank;

typedef struct CellBank CellBank;
typedef struct CellAnimation CellAnimation;
typedef struct PictureData PictureData;

typedef struct {
    int unk0[9];
} ImageProxy;

typedef struct {
    int unk0[5];
} PaletteProxy;

typedef struct {
    int unk0;
    int unk4;
    int unk8;
} PaletteData;

typedef struct {
    ImageProxy unk0[3];
    PaletteProxy unk6c[2];
} Struct_ov018_022602c0;

typedef struct {
    const char *unk0;
    const char *unk4;
    const char *unk8;
    const char *unkc;
} FileNames;

typedef struct {
    char pad0[0x2c];
    char *unk2c;
} HeapInfo;

extern Struct_ov018_022602c0 data_ov018_022602c0;
extern HeapInfo data_02096f64;

extern void NNS_G2dInitImageProxy(int *p);
extern void func_02036278(PaletteProxy *proxy);
extern int func_0201bf60(CellBank **arg0, const char *arg1);
extern int func_0201befc(AnimationBank **arg0, const char *arg1);
extern CellAnimation *func_0201bfd4(int arg0);
extern void *NNS_G2dGetAnimSequenceByIdx(AnimationBank *bank, unsigned int index);
extern void NNS_G2dInitCellAnimation(CellAnimation *animation, const void *sequence, CellBank *cellBank);
extern void *func_0201be98(PictureData **out, const char *name);
extern void *func_0201be34(PaletteData **out, const char *name);
extern void NNS_G2dLoadImage1DMapping(PictureData *h, int offset, int mode, int *out);
extern void func_0201bd54(void *colours, int offset, int engine, PaletteProxy *proxy, int size);
extern void func_02007320(void *p);
extern void NNS_FndFreeToExpHeap(char *o, int p);

void func_ov018_0225f024(AnimationBank **bank, CellBank **cellBank, CellAnimation **animations, int imageOffset,
    int paletteOffset, int engine, FileNames *names, int format)
{
    PictureData *picture;
    PaletteData *palette;
    ImageProxy *image;
    PaletteProxy *proxy;
    void *file;
    int i;
    Struct_ov018_022602c0 *state = &data_ov018_022602c0;
    int index = 0;

    switch (engine) {
    case 1:
        break;
    case 2:
        index = 1;
        break;
    }
    image = &state->unk0[index];
    proxy = &state->unk6c[index];
    NNS_G2dInitImageProxy(image->unk0);
    func_02036278(proxy);
    func_0201bf60(cellBank, names->unk0);
    func_0201befc(bank, names->unk4);
    for (i = 0; i < (*bank)->count; i++) {
        animations[i] = func_0201bfd4(1);
        NNS_G2dInitCellAnimation(animations[i], NNS_G2dGetAnimSequenceByIdx(*bank, (unsigned short)i), *cellBank);
    }
    file = func_0201be98(&picture, names->unk8);
    NNS_G2dLoadImage1DMapping(picture, imageOffset, engine, image->unk0);
    func_02007320(file);
    NNS_FndFreeToExpHeap(data_02096f64.unk2c, (int)file);
    file = func_0201be34(&palette, names->unkc);
    palette->unk4 = format;
    func_0201bd54(palette, paletteOffset, engine, proxy, palette->unk8);
    func_02007320(file);
    NNS_FndFreeToExpHeap(data_02096f64.unk2c, (int)file);
}
