typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

#define REG_BG0CNT (*(volatile u16 *)0x04000008)
#define REG_BG1CNT (*(volatile u16 *)0x0400000a)
#define REG_BG2CNT (*(volatile u16 *)0x0400000c)
#define REG_DISPCNT_SUB (*(volatile u32 *)0x04001000)
#define REG_BG0CNT_SUB (*(volatile u16 *)0x04001008)
#define REG_BG1CNT_SUB (*(volatile u16 *)0x0400100a)

typedef struct {
    unsigned short count;
} AnimationBank;

typedef struct CellBank CellBank;
typedef struct CellAnimation CellAnimation;

typedef struct {
    int unk0[9];
} ImageProxy;

typedef struct {
    int unk0[5];
} PaletteProxy;

typedef struct {
    ImageProxy unk0[2];
    PaletteProxy unk48[2];
    AnimationBank *unk70[2];
    CellBank *unk78[2];
    CellAnimation *unk80[5];
    CellAnimation *unk94[5];
    int unka8[2];
    int unkb0[2];
    CellAnimation *unkb8[10];
    CellAnimation *unke0[10];
    void *unk108[2];
    void *unk110[2];
    u8 pad118[0x64];
    CellAnimation *unk17c[6];
} Struct_ov017_02260770;

typedef struct GraphicsLoadRequest {
    void *file;
    int unk4;
    int map;
    int tileOffset;
    short paletteOffset;
    u16 spriteCount;
    u16 layer : 4;
    u16 unk14_4 : 1;
    u16 unk14_5 : 11;
    u16 unk16;
    u32 unk18_0 : 7;
    u32 unk18_7 : 7;
    u32 unk18_14 : 3;
    u32 unk18_17 : 15;
    int unk1c;
    int unk20;
} GraphicsLoadRequest;

typedef struct {
    int unk0;
    u32 unk4_0 : 3;
    u32 unk4_3 : 1;
    u32 unk4_4 : 28;
} Struct_02096fa8;

typedef struct {
    char pad0[0x2c];
    void *unk2c;
} HeapInfo;

typedef struct {
    char *unk0[4];
} FileNames;

extern Struct_ov017_02260770 data_ov017_02260770;
extern AnimationBank *data_ov017_022607e0;
extern AnimationBank *data_ov017_022607e4;
extern CellBank *data_ov017_022607e8;
extern CellBank *data_ov017_022607ec;
extern CellAnimation *data_ov017_022607f0[];
extern CellAnimation *data_ov017_02260804[];
extern Struct_02096fa8 data_02096fa8;
extern HeapInfo data_02096f64;
extern const FileNames data_ov017_02260564;
extern GraphicsLoadRequest data_ov017_02260704;
extern GraphicsLoadRequest data_ov017_02260728;
extern GraphicsLoadRequest data_ov017_0226074c;
extern const char data_ov017_022605f8[];
extern const char data_ov017_02260610[];
extern const char data_ov017_02260628[];
extern const char data_ov017_02260640[];
extern const char data_ov017_02260658[];
extern const char data_ov017_02260670[];

extern void Layer_SetSpriteMapping(int layer, int mapping);
extern void func_0201c2f8(void);
extern void func_ov017_02260368(AnimationBank **bank, CellBank **cellBank, CellAnimation **animations, int imageOffset, int paletteOffset, int engine);
extern void func_0201bb2c(int *arg0, int *arg1, void *arg2, int arg3, int arg4, int arg5, char **arg6, int arg7, int arg8, void **arg9);
extern CellAnimation *func_0201bfd4(int arg0);
extern void *NNS_G2dGetAnimSequenceByIdx(AnimationBank *bank, unsigned int index);
extern void NNS_G2dInitCellAnimation(CellAnimation *animation, const void *sequence, CellBank *cellBank);
extern int func_0201bafc(GraphicsLoadRequest *load);
extern void *func_02006d98(const char *path, int mode);
extern int GraphicsLoad_Run(GraphicsLoadRequest *load);
extern void func_02006d70(void *arg0);
extern int func_0201b798(void *file);
extern void *NNS_FndAllocFromExpHeapEx(void *heap, int requested, int align);
extern void func_02007564(void *arg0, int arg1);
extern void Palette_MakeGradient(u16 *palette, u16 to, u16 from);
extern void DC_StoreRange(const void *start, u32 size);
extern void GX_LoadBGPltt(void *src, int offset, unsigned int size);
extern void GXS_LoadBGPltt(const void *src, unsigned int offset, unsigned int size);
extern void func_02007320(void *p);
extern void NNS_FndFreeToExpHeap(void *heap, void *p);
extern void func_ov017_0225fcec(void);
extern void func_ov017_0225f71c(int force);
extern void Ov000_FadeIn(int white, int frames);
extern void GX_DispOn(void);

int func_ov017_0225f194(void) {
    Struct_ov017_02260770 *work = &data_ov017_02260770;

    REG_DISPCNT_SUB = (REG_DISPCNT_SUB & 0xffcfffef) | 0x10;
    Layer_SetSpriteMapping(4, 2);
    Layer_SetSpriteMapping(9, 2);
    func_0201c2f8();
    func_ov017_02260368(&data_ov017_022607e0, &data_ov017_022607e8, data_ov017_022607f0, 0x80, 0, 1);
    func_ov017_02260368(&data_ov017_022607e4, &data_ov017_022607ec, data_ov017_02260804, 0x80, 0, 2);
    if (data_02096fa8.unk4_0 != 0) {
        FileNames files = data_ov017_02260564;

        func_0201bb2c(&work->unka8[0], &work->unkb0[0], work->unkb8, 0x5800, 0x200, 1, files.unk0, 1, 0x200, work->unk108);
        func_0201bb2c(&work->unka8[1], &work->unkb0[1], work->unke0, 0x5800, 0x200, 2, files.unk0, 1, 0x200, work->unk110);
    }
    {
        u32 i;
        AnimationBank *bank = work->unk70[0];
        CellBank *cellBank = work->unk78[0];

        for (i = 0; i < 6; i++) {
            work->unk17c[i] = func_0201bfd4(1);
            NNS_G2dInitCellAnimation(work->unk17c[i], NNS_G2dGetAnimSequenceByIdx(bank, 1), cellBank);
        }
    }

    REG_BG0CNT = (REG_BG0CNT & 0x43) | 0x84;
    REG_BG1CNT = (REG_BG1CNT & 0x43) | 0x114;
    REG_BG2CNT = (REG_BG2CNT & 0x43) | 0x21c;
    REG_BG0CNT = (REG_BG0CNT & ~3) | 2;
    REG_BG1CNT &= ~3;
    REG_BG2CNT &= ~3;

    func_0201bafc(&data_ov017_02260704);
    if (data_02096fa8.unk4_0 == 0) {
        data_ov017_02260704.file = func_02006d98(data_ov017_022605f8, 4);
    } else {
        data_ov017_02260704.file = func_02006d98(data_ov017_02260610, 4);
    }
    data_ov017_02260704.unk18_0 = 0;
    data_ov017_02260704.unk18_7 = 0;
    data_ov017_02260704.map = 0;
    data_ov017_02260704.tileOffset = 0x80;
    data_ov017_02260704.unk14_4 = 1;
    data_ov017_02260704.unk18_14 = 0;
    GraphicsLoad_Run(&data_ov017_02260704);
    func_02006d70(data_ov017_02260704.file);

    func_0201bafc(&data_ov017_02260728);
    data_ov017_02260728.file = func_02006d98(data_ov017_02260628, 4);
    data_ov017_02260728.layer = 2;
    data_ov017_02260728.unk18_0 = 0;
    data_ov017_02260728.unk18_7 = 0;
    data_ov017_02260728.map = 0;
    data_ov017_02260728.tileOffset = 0x20;
    data_ov017_02260728.unk14_4 = 0;
    data_ov017_02260728.unk18_14 = 0;
    data_ov017_02260728.paletteOffset = 0x20;
    GraphicsLoad_Run(&data_ov017_02260728);
    func_02006d70(data_ov017_02260728.file);

    REG_BG0CNT_SUB = (REG_BG0CNT_SUB & 0x43) | 0x84;
    REG_BG1CNT_SUB = (REG_BG1CNT_SUB & 0x43) | 0x114;
    REG_BG0CNT_SUB = (REG_BG0CNT_SUB & ~3) | 1;
    REG_BG1CNT_SUB &= ~3;

    func_0201bafc(&data_ov017_0226074c);
    if (data_02096fa8.unk4_0 == 0) {
        data_ov017_0226074c.file = func_02006d98(data_ov017_02260640, 4);
    } else {
        data_ov017_0226074c.file = func_02006d98(data_ov017_02260658, 4);
    }
    data_ov017_0226074c.layer = 5;
    data_ov017_0226074c.unk18_0 = 0;
    data_ov017_0226074c.unk18_7 = 0;
    data_ov017_0226074c.map = 0;
    data_ov017_0226074c.tileOffset = 0x80;
    data_ov017_0226074c.paletteOffset = 0x200;
    data_ov017_0226074c.unk14_4 = 1;
    data_ov017_0226074c.unk18_14 = 0;
    GraphicsLoad_Run(&data_ov017_0226074c);
    func_0201b798(data_ov017_0226074c.file);
    func_02006d70(data_ov017_0226074c.file);

    {
        u16 *palette = NNS_FndAllocFromExpHeapEx(data_02096f64.unk2c, 0x20, 4);

        if (palette != 0) {
            func_02007564(palette, 0);
        }
        Palette_MakeGradient(palette, 0x24e5, 0x6f7b);
        DC_StoreRange(palette, 0x20);
        GX_LoadBGPltt(palette, 0x1e0, 0x20);
        GXS_LoadBGPltt(palette, 0x1e0, 0x20);
        func_02007320(palette);
        NNS_FndFreeToExpHeap(data_02096f64.unk2c, palette);
    }
    {
        GraphicsLoadRequest load;

        func_0201bafc(&load);
        load.file = func_02006d98(data_ov017_02260670, 4);
        load.layer = 5;
        load.map = load.tileOffset = -1;
        load.paletteOffset = 0x1c0;
        load.unk14_4 = 0;
        load.unk18_14 = 0;
        load.unk18_7 = 0x19;
        GraphicsLoad_Run(&load);
        load.layer = 0;
        GraphicsLoad_Run(&load);
        func_02006d70(load.file);
    }

    func_ov017_0225fcec();
    func_ov017_0225f71c(1);
    Ov000_FadeIn(0, 0x10);
    REG_DISPCNT_SUB |= 0x10000;
    GX_DispOn();
    return 1;
}
