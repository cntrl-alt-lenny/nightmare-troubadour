typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

#define REG_DISPCNT (*(volatile u32 *)0x04000000)
#define REG_BG0CNT (*(volatile u16 *)0x04000008)
#define REG_BG1CNT (*(volatile u16 *)0x0400000a)
#define REG_BG2CNT (*(volatile u16 *)0x0400000c)
#define REG_BG3CNT (*(volatile u16 *)0x0400000e)
#define REG_BG1OFS (*(volatile u32 *)0x04000014)
#define REG_DISPCNT_SUB (*(volatile u32 *)0x04001000)
#define REG_BG0CNT_SUB (*(volatile u16 *)0x04001008)
#define REG_BG1CNT_SUB (*(volatile u16 *)0x0400100a)

typedef struct {
    unsigned short count;
} AnimationBank;

typedef struct CellBank CellBank;
typedef struct CellAnimation CellAnimation;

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
    u8 unk20;
    u8 unk21;
    u8 unk22;
    u8 unk23;
} GraphicsLoadRequest;

typedef struct {
    const char *unk0;
    const char *unk4;
    const char *unk8;
    const char *unkc;
} FileNames;

typedef struct {
    FileNames unk0[3];
} FileNameTable;

typedef struct {
    char pad0[0x2c8];
    u32 unk2c8_0 : 8;
    u32 unk2c8_8 : 1;
    u32 unk2c8_9 : 16;
    u32 unk2c8_25 : 7;
    u16 unk2cc;
} Struct_ov018_022602c0;

typedef struct {
    char pad0[0x3c];
} Struct_02027eb8;

typedef struct {
    int unk0;
    u32 unk4_0 : 3;
    u32 unk4_3 : 29;
} Struct_02096fa8;

typedef struct {
    char pad0[0x2c];
    char *unk2c;
} HeapInfo;

extern Struct_ov018_022602c0 data_ov018_022602c0;
extern const FileNameTable data_ov018_02260210;
extern AnimationBank *data_ov018_02260368;
extern AnimationBank *data_ov018_0226036c;
extern AnimationBank *data_ov018_02260370;
extern CellBank *data_ov018_02260374;
extern CellBank *data_ov018_02260378;
extern CellBank *data_ov018_0226037c;
extern CellAnimation *data_ov018_02260380[];
extern CellAnimation *data_ov018_02260384[];
extern CellAnimation *data_ov018_02260390[];
extern const char data_ov018_02260240[];
extern const char data_ov018_02260258[];
extern const char data_ov018_02260270[];
extern const char data_ov018_02260288[];
extern Struct_02027eb8 data_ov018_022603b0;
extern Struct_02096fa8 data_02096fa8;
extern HeapInfo data_02096f64;

extern void Layer_SetSpriteMapping(int layer, int mapping);
extern void func_0201c2f8(void);
extern void func_ov018_0225f024(AnimationBank **bank, CellBank **cellBank, CellAnimation **animations, int imageOffset,
    int paletteOffset, int engine, FileNames *names, int format);
extern int func_0201bafc(GraphicsLoadRequest *load);
extern void *func_02006d98(const char *path, int mode);
extern int GraphicsLoad_Run(GraphicsLoadRequest *load);
extern int func_0201b798(void *file);
extern void func_02006d70(void *arg0);
extern void func_02027eb8(Struct_02027eb8 *arg0);
extern void func_02026fd4(int arg0);
extern void func_02005c1c(int arg);
extern void *NNS_FndAllocFromExpHeapEx(void *heap, int requested, int align);
extern void func_02007564(void *arg0, int arg1);
extern void Palette_MakeGradient(u16 *palette, u16 to, u16 from);
extern void DC_StoreRange(const void *start, u32 size);
extern void GX_LoadBGPltt(void *src, int offset, unsigned int size);
extern void func_02007320(void *p);
extern void NNS_FndFreeToExpHeap(char *o, void *p);
extern void func_ov018_0225ffa0(void);
extern void func_ov018_0225feb4(u32 id);
extern void GX_DispOn(void);

int func_ov018_0225eb44(void)
{
    Struct_ov018_022602c0 *state = &data_ov018_022602c0;

    REG_DISPCNT = (REG_DISPCNT & 0xffcfffef) | 0x200010;
    REG_DISPCNT_SUB = (REG_DISPCNT_SUB & 0xffcfffef) | 0x200010;
    Layer_SetSpriteMapping(4, 2);
    Layer_SetSpriteMapping(9, 2);
    {
        FileNameTable files = data_ov018_02260210;

        func_0201c2f8();
        func_ov018_0225f024(&data_ov018_02260368, &data_ov018_02260374, data_ov018_02260380, 0, 0, 1, &files.unk0[0], 1);
        func_ov018_0225f024(&data_ov018_0226036c, &data_ov018_02260378, data_ov018_02260384, 0x4000, 0x200, 1, &files.unk0[1], 1);
        func_ov018_0225f024(&data_ov018_02260370, &data_ov018_0226037c, data_ov018_02260390, 0x8000, 0x400, 1, &files.unk0[2], 1);
    }

    REG_BG0CNT = (REG_BG0CNT & 0x43) | 0x84;
    REG_BG1CNT = (REG_BG1CNT & 0x43) | 0x214;
    REG_BG0CNT = (REG_BG0CNT & ~3) | 3;
    REG_BG1CNT = (REG_BG1CNT & ~3) | 2;
    REG_BG2CNT &= ~3;
    REG_BG3CNT &= ~3;
    {
        GraphicsLoadRequest load;

        func_0201bafc(&load);
        load.file = func_02006d98(data_ov018_02260240, 4);
        load.unk18_0 = 0;
        load.unk18_7 = 0;
        load.unk18_14 = 0;
        load.map = 0;
        load.tileOffset = 0x80;
        load.unk14_4 = 1;
        GraphicsLoad_Run(&load);
        func_0201b798(load.file);
        func_02006d70(load.file);
    }
    {
        GraphicsLoadRequest load;

        func_0201bafc(&load);
        load.file = func_02006d98(data_ov018_02260258, 4);
        load.layer = 1;
        load.unk18_0 = 0xb;
        load.unk18_7 = 1;
        load.unk18_14 = 0;
        load.map = 0;
        load.tileOffset = 0x20;
        load.unk14_4 = 0;
        GraphicsLoad_Run(&load);
        func_0201b798(load.file);
        func_02006d70(load.file);
    }

    REG_BG0CNT_SUB = (REG_BG0CNT_SUB & 0x43) | 0xc084;
    REG_BG1CNT_SUB = (REG_BG1CNT_SUB & 0x43) | 0x294;
    REG_BG0CNT_SUB &= ~3;
    REG_BG1CNT_SUB &= ~3;
    {
        GraphicsLoadRequest load;

        func_0201bafc(&load);
        load.file = func_02006d98(data_ov018_02260270, 4);
        load.layer = 6;
        load.unk18_0 = 0;
        load.unk18_7 = 0;
        load.map = 0;
        load.tileOffset = 0x80;
        load.paletteOffset = 0;
        load.unk14_4 = 1;
        load.unk18_14 = 1;
        GraphicsLoad_Run(&load);
        func_02006d70(load.file);
    }
    {
        GraphicsLoadRequest load;

        func_0201bafc(&load);
        load.file = func_02006d98(data_ov018_02260288, 4);
        load.layer = 5;
        load.unk18_0 = 0;
        load.unk18_7 = 0;
        load.unk20 = 0;
        load.unk21 = 0;
        load.unk22 = 0x40;
        load.unk23 = 0x40;
        load.map = 0;
        load.tileOffset = 0x80;
        load.paletteOffset = 0;
        load.unk14_4 = 1;
        GraphicsLoad_Run(&load);
        func_02006d70(load.file);
    }

    REG_BG1OFS = 0xb;
    func_02027eb8(&data_ov018_022603b0);
    func_02026fd4(data_02096fa8.unk4_0);
    func_02005c1c(4);
    {
        u16 *palette = NNS_FndAllocFromExpHeapEx(data_02096f64.unk2c, 0x20, 4);

        if (palette != 0) {
            func_02007564(palette, 0);
        }
        Palette_MakeGradient(palette, 0x24e5, 0x6f7b);
        DC_StoreRange(palette, 0x20);
        GX_LoadBGPltt(palette, 0x1a0, 0x20);
        func_02007320(palette);
        NNS_FndFreeToExpHeap(data_02096f64.unk2c, palette);
    }
    func_ov018_0225ffa0();
    state->unk2cc = 6;
    func_ov018_0225feb4(1);
    REG_DISPCNT_SUB |= 0x10000;
    GX_DispOn();
    return 1;
}
