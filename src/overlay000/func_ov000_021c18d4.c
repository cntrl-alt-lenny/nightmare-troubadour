typedef unsigned short u16;
typedef unsigned int u32;

typedef struct {
    int unk0[5];
} PaletteProxy;

typedef struct {
    char pad0[0x70];
    void *unk70;
    void *unk74;
    int unk78;
    int unk7c;
    int unk80;
    int unk84;
    char pad88[0x10];
    u32 unk98_0 : 8;
    u32 unk98_8 : 4;
    u32 unk98_12 : 5;
    u32 unk98_17 : 2;
    u32 unk98_19 : 5;
    u32 unk98_24 : 3;
    u32 unk98_27 : 1;
    u32 unk98_28 : 1;
    u32 unk98_29 : 1;
    u32 unk98_30 : 2;
    u16 unk9c;
    u16 unk9e;
} Portrait;

typedef struct {
    char pad0[0x2c];
    char *unk2c;
} HeapInfo;

extern HeapInfo data_02096f64;

extern void NNS_G2dInitImageProxy(int *p);
extern void func_02036278(PaletteProxy *proxy);
extern int func_0201bd28(int layer);
extern void func_0201bd54(void *colours, int offset, int engine, PaletteProxy *proxy, int size);
extern void func_02007320(void *p);
extern void NNS_FndFreeToExpHeap(char *o, int p);

void func_ov000_021c18d4(Portrait *portrait) {
    int image[9];
    PaletteProxy palette;
    void *file;

    if (!portrait->unk98_29) {
        return;
    }
    if (portrait->unk70 == 0) {
        return;
    }
    NNS_G2dInitImageProxy(image);
    func_02036278(&palette);
    func_0201bd54(portrait->unk74, portrait->unk7c, func_0201bd28(portrait->unk98_12), &palette,
        portrait->unk9e);
    file = portrait->unk70;
    func_02007320(file);
    NNS_FndFreeToExpHeap(data_02096f64.unk2c, (int)file);
    portrait->unk70 = 0;
}
