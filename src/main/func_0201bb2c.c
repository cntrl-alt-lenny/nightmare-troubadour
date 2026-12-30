typedef unsigned short u16;

typedef struct {
    char pad0[0x2c];
    void *unk2c;
} HeapInfo;

typedef struct {
    u16 count;
} AnimationBank;

typedef struct CellBank CellBank;
typedef struct PictureData PictureData;

typedef struct {
    char pad0[0x54];
} CellAnimation;

typedef struct {
    int format;
    int extended;
    int unk8;
    void *data;
} SpritePalette;

typedef struct {
    int format;
    int extended;
    int location[3];
} SpritePaletteLocation;

typedef struct {
    const char *cells;
    const char *animations;
    const char *picture;
    const char *palette;
} SpriteFiles;

extern HeapInfo data_02096f64;

extern void NNS_G2dInitImageProxy(int *p);
extern void func_02036278(SpritePaletteLocation *proxy);
extern void *func_0201bf60(void*colours, const char *path);
extern void *func_0201befc(void*colours, const char *path);
extern CellAnimation *func_0201bfd4(int count);
extern void *NNS_G2dGetAnimSequenceByIdx(AnimationBank *bank, unsigned int index);
extern void NNS_G2dInitCellAnimation(CellAnimation *animation, const void *sequence, CellBank *cellBank);
extern void *func_0201be98(void*colours, const char *path);
extern void NNS_G2dLoadImage1DMapping(PictureData *h, int offset, int mode, int *out);
extern void func_02007320(void *p);
extern void NNS_FndFreeToExpHeap(void *heap, void *p);
extern void *func_0201be34(void*colours, const char *path);
extern void func_0201bd54(SpritePalette *palette, int offset, int engine,
    SpritePaletteLocation *location, int size);

void func_0201bb2c(AnimationBank **animations, CellBank **cells, CellAnimation **sprites,
    int pictureOffset, int paletteOffset, int engine, const SpriteFiles *files, int extended,
    int paletteSize, void **loaded) {
    PictureData *picture;
    SpritePalette *colours;
    int imageLocation[9];
    SpritePaletteLocation paletteLocation;
    void *file;
    int i;

    NNS_G2dInitImageProxy(imageLocation);
    func_02036278(&paletteLocation);
    if (files->cells != 0 && files->animations != 0) {
        loaded[0] = func_0201bf60(cells, files->cells);
        loaded[1] = func_0201befc(animations, files->animations);
        for (i = 0; i < (*animations)->count; i++) {
            sprites[i] = func_0201bfd4(1);
            NNS_G2dInitCellAnimation(sprites[i], NNS_G2dGetAnimSequenceByIdx(*animations, (u16)i), *cells);
        }
    }
    if (files->picture != 0) {
        file = func_0201be98(&picture, files->picture);
        NNS_G2dLoadImage1DMapping(picture, pictureOffset, engine, imageLocation);
        func_02007320(file);
        NNS_FndFreeToExpHeap(data_02096f64.unk2c, file);
    }
    if (files->palette != 0) {
        file = func_0201be34(&colours, files->palette);
        colours->extended = extended;
        func_0201bd54(colours, paletteOffset, engine, &paletteLocation, paletteSize);
        func_02007320(file);
        NNS_FndFreeToExpHeap(data_02096f64.unk2c, file);
    }
}
