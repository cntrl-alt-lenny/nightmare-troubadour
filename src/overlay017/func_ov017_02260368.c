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
    ImageProxy unk0[2];
    PaletteProxy unk48[2];
} Struct_ov017_02260770;

typedef struct {
    char pad0[0x2c];
    char *unk2c;
} HeapInfo;

extern Struct_ov017_02260770 data_ov017_02260770;
extern const char data_ov017_022606a0[];
extern const char data_ov017_022606b8[];
extern const char data_ov017_022606d0[];
extern const char data_ov017_022606e8[];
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

void func_ov017_02260368(AnimationBank **bank, CellBank **cellBank, CellAnimation **animations, int imageOffset,
    int paletteOffset, int engine)
{
    PictureData *picture;
    PaletteData *palette;
    ImageProxy *image;
    PaletteProxy *proxy;
    void *file;
    int i;
    Struct_ov017_02260770 *state = &data_ov017_02260770;
    int index = 0;

    switch (engine) {
    case 1:
        break;
    case 2:
        index = 1;
        break;
    }
    image = &state->unk0[index];
    proxy = &state->unk48[index];
    NNS_G2dInitImageProxy(image->unk0);
    func_02036278(proxy);
    func_0201bf60(cellBank, data_ov017_022606a0);
    func_0201befc(bank, data_ov017_022606b8);
    for (i = 0; i < (*bank)->count; i++) {
        animations[i] = func_0201bfd4(1);
        NNS_G2dInitCellAnimation(animations[i], NNS_G2dGetAnimSequenceByIdx(*bank, (unsigned short)i), *cellBank);
    }
    file = func_0201be98(&picture, data_ov017_022606d0);
    NNS_G2dLoadImage1DMapping(picture, imageOffset, engine, image->unk0);
    func_02007320(file);
    NNS_FndFreeToExpHeap(data_02096f64.unk2c, (int)file);
    file = func_0201be34(&palette, data_ov017_022606e8);
    palette->unk4 = 1;
    func_0201bd54(palette, paletteOffset, engine, proxy, palette->unk8);
    func_02007320(file);
    NNS_FndFreeToExpHeap(data_02096f64.unk2c, (int)file);
}
