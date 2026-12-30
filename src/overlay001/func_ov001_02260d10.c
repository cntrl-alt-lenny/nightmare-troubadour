typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

#define REG_POWCNT (*(volatile u16 *)0x04000304)
#define REG_DISPCNT_SUB (*(volatile u32 *)0x04001000)
#define REG_BG0CNT_SUB (*(volatile u16 *)0x04001008)
#define REG_BG1CNT_SUB (*(volatile u16 *)0x0400100a)
#define REG_BG2CNT_SUB (*(volatile u16 *)0x0400100c)
#define REG_BG3CNT_SUB (*(volatile u16 *)0x0400100e)
#define REG_BG0OFS_SUB (*(volatile u32 *)0x04001010)
#define BG_PALETTE_SUB_15 ((void *)0x050005e0)

typedef struct CellAnimation CellAnimation;
typedef struct Ov000Texture Ov000Texture;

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
    int unk0;
    u32 unk4;
    u32 unk8;
} UnkTexture;

typedef struct {
    u8 pad0[0xdc];
} Ov000Object;

typedef struct {
    Ov000Object unk0;
    u8 paddc[0xc];
} UnkModel;

typedef struct {
    Ov000Object unk0[5];
    int unk44c;
} UnkRow;

typedef struct {
    int unk0;
    int *unk4;
    int unk8;
    u8 padc[0x3f44];
    UnkModel unk3f50[110];
    u8 pada300[0x3c];
    UnkTexture unka33c;
    UnkTexture unka348;
    u8 pada354[0x74];
    UnkRow unka3c8[6];
} UnkOv001;

typedef struct {
    char *unk0[4];
} FileNames;

extern UnkOv001 data_ov001_022631e8;
extern GraphicsLoadRequest data_ov001_022631c4;
extern Struct_02096fa8 data_02096fa8;
extern const FileNames data_ov001_02262dec;
extern const FileNames data_ov001_02262d9c;
extern const FileNames data_ov001_02262dbc;
extern const FileNames data_ov001_02262dcc;
extern const FileNames data_ov001_02262dac;
extern void *data_ov001_02263260;
extern int data_ov001_022631f8;
extern int data_ov001_022631fc;
extern int data_ov001_02263200;
extern int data_ov001_02263204;
extern int data_ov001_02263208;
extern int data_ov001_0226320c;
extern int data_ov001_02263210;
extern int data_ov001_02263214;
extern int data_ov001_02263218;
extern int data_ov001_0226321c;
extern CellAnimation *data_ov001_02263220[];
extern CellAnimation *data_ov001_02263224[];
extern CellAnimation *data_ov001_02263234[];
extern CellAnimation *data_ov001_02263244[];
extern CellAnimation *data_ov001_02263248[];
extern const char data_ov001_022630e0[];
extern const char data_ov001_022630f8[];
extern const char data_ov001_02263118[];
extern const char data_ov001_0226313c[];
extern const char data_ov001_02263158[];
extern const char data_ov001_02263178[];
extern int data_ov001_02262d2c[];
extern int data_ov001_02262d24[];
extern u16 data_02060934[];

extern void Layer_SetSpriteMapping(int layer, int mapping);
extern void func_0201c2f8(void);
extern void func_0201bb2c(int *arg0, int *arg1, void *arg2, int arg3, int arg4, int arg5, char **arg6, int arg7, int arg8, void **arg9);
extern void *func_02006d98(const char *path, int mode);
extern int func_0201bafc(GraphicsLoadRequest *load);
extern int GraphicsLoad_Run(GraphicsLoadRequest *load);
extern void func_02006d70(void *arg0);
extern void GXS_LoadBGPltt(const void *src, unsigned int offset, unsigned int size);
extern void Palette_MakeGradient(u16 *palette, u16 to, u16 from);
extern void MIi_CpuCopyFast(const void *src, void *dst, u32 size);
extern void func_ov001_02261708(UnkTexture *texture, const char *path, int size);
extern void NNS_G3dGlbLightVector(unsigned int a, int x, int y, int z);
extern void NNS_G3dGlbLightColor(unsigned int a, unsigned int b);
extern void G3d_SetDefaultPolygonAttributes(int lights, int polygonMode, int cull, int polygonId, int alpha, int miscFlags);
extern void *func_ov000_021bdbbc(void);
extern void func_ov000_021bb318(Ov000Object *obj, Ov000Texture *texture);
extern void func_ov000_021bb6b4(Ov000Object *obj, int value);
extern void func_ov000_021bb5d8(Ov000Object *obj, int z);
extern void func_ov000_021bb6cc(Ov000Object *self, u32 value);
extern void func_ov001_02261ab4(void);
extern void func_ov001_0226179c(int force);
extern void func_ov000_021ba600(void);
extern void GX_DispOn(void);

int func_ov001_02260d10(void) {
    UnkOv001 *work = &data_ov001_022631e8;

    REG_DISPCNT_SUB = (REG_DISPCNT_SUB & 0xffcfffef) | 0x200010;
    Layer_SetSpriteMapping(9, 2);
    func_0201c2f8();
    {
        FileNames files = data_ov001_02262dec;

        func_0201bb2c(&data_ov001_022631f8, &data_ov001_0226320c, data_ov001_02263220, 0, 0, 2, files.unk0, 1, 0x200, &data_ov001_02263260);
    }
    {
        FileNames files = data_ov001_02262d9c;

        func_0201bb2c(&data_ov001_022631fc, &data_ov001_02263210, data_ov001_02263224, 0x4000, 0x200, 2, files.unk0, 1, 0x200, &data_ov001_02263260);
    }
    {
        FileNames files = data_ov001_02262dbc;

        func_0201bb2c(&data_ov001_02263200, &data_ov001_02263214, data_ov001_02263234, 0xc000, 0x400, 2, files.unk0, 1, 0x200, &data_ov001_02263260);
    }
    {
        FileNames files = data_ov001_02262dcc;

        func_0201c2f8();
        func_0201bb2c(&data_ov001_02263204, &data_ov001_02263218, data_ov001_02263244, 0x14000, 0x600, 2, files.unk0, 1, 0x200, &data_ov001_02263260);
    }
    {
        FileNames files = data_ov001_02262dac;

        func_0201c2f8();
        func_0201bb2c(&data_ov001_02263208, &data_ov001_0226321c, data_ov001_02263248, 0x18400, 0xa00, 2, files.unk0, 1, 0x200, &data_ov001_02263260);
    }
    {
        GraphicsLoadRequest load;
        void *file = func_02006d98(data_ov001_022630e0, 4);

        func_0201bafc(&load);
        load.file = file;
        load.layer = 9;
        load.tileOffset = 0x18000;
        load.paletteOffset = 0x800;
        load.unk14_4 = 1;
        GraphicsLoad_Run(&load);
        func_02006d70(file);
    }

    REG_BG0CNT_SUB = (REG_BG0CNT_SUB & 0x43) | 0x2084;
    REG_BG1CNT_SUB = (REG_BG1CNT_SUB & 0x43) | 0x2214;
    REG_BG2CNT_SUB = (REG_BG2CNT_SUB & 0x43) | 0x418;
    REG_BG3CNT_SUB = (REG_BG3CNT_SUB & 0x43) | 0x61c;
    REG_BG0CNT_SUB = (REG_BG0CNT_SUB & ~3) | 2;
    REG_BG1CNT_SUB = (REG_BG1CNT_SUB & ~3) | 1;
    REG_BG2CNT_SUB &= ~3;
    REG_BG3CNT_SUB &= ~3;

    func_0201bafc(&data_ov001_022631c4);
    if (work->unk0 == 0) {
        if (data_02096fa8.unk4_0 == 0) {
            data_ov001_022631c4.file = func_02006d98(data_ov001_022630f8, 4);
        } else {
            data_ov001_022631c4.file = func_02006d98(data_ov001_02263118, 4);
        }
        work->unk4 = data_ov001_02262d2c;
        work->unk8 = 3;
    } else {
        data_ov001_022631c4.file = func_02006d98(data_ov001_0226313c, 4);
        work->unk4 = data_ov001_02262d24;
        work->unk8 = 2;
    }
    data_ov001_022631c4.layer = 5;
    data_ov001_022631c4.unk18_0 = 0;
    data_ov001_022631c4.unk18_7 = 0;
    data_ov001_022631c4.map = 0;
    data_ov001_022631c4.tileOffset = 0x80;
    data_ov001_022631c4.unk14_4 = 1;
    data_ov001_022631c4.unk18_14 = 2;
    GraphicsLoad_Run(&data_ov001_022631c4);
    func_02006d70(data_ov001_022631c4.file);
    GXS_LoadBGPltt(data_02060934, 0, 0x20);
    {
        u16 palette[16];

        Palette_MakeGradient(palette, 0x24e6, 0x6b5b);
        MIi_CpuCopyFast(palette, BG_PALETTE_SUB_15, sizeof(palette));
    }

    func_ov001_02261708(&work->unka33c, data_ov001_02263158, 0x100);
    NNS_G3dGlbLightVector(0, 0, 0, -0x1000);
    NNS_G3dGlbLightVector(1, -0x93d, -0x93d, 0x93d);
    NNS_G3dGlbLightVector(2, 0x93d, -0x93d, 0x93d);
    NNS_G3dGlbLightVector(3, 0, -0x1000, 0);
    NNS_G3dGlbLightColor(0, 0x7fff);
    NNS_G3dGlbLightColor(1, 0x7fff);
    NNS_G3dGlbLightColor(2, 0x7fff);
    NNS_G3dGlbLightColor(3, 0x7fff);
    G3d_SetDefaultPolygonAttributes(7, 0, 2, 0, 0x1f, 0x800);
    {
        u32 i;

        for (i = 0; i < 110; i++) {
            func_ov000_021bb318(&work->unk3f50[i].unk0, func_ov000_021bdbbc());
            func_ov000_021bb6b4(&work->unk3f50[i].unk0, 0);
            func_ov000_021bb5d8(&work->unk3f50[i].unk0, 1);
        }
    }

    func_ov001_02261708(&work->unka348, data_ov001_02263178, 0x80);
    {
        u32 i;
        int j;

        for (i = 0; i < 6; i++) {
            for (j = 0; j < 5; j++) {
                func_ov000_021bb318(&work->unka3c8[i].unk0[j], 0);
                func_ov000_021bb6cc(&work->unka3c8[i].unk0[j], 1);
                func_ov000_021bb5d8(&work->unka3c8[i].unk0[j], 0);
            }
        }
    }
    func_ov001_02261ab4();
    func_ov001_0226179c(1);
    REG_BG0OFS_SUB = 0;
    func_ov000_021ba600();
    REG_POWCNT |= 0x8000;
    REG_DISPCNT_SUB |= 0x10000;
    GX_DispOn();
    return 1;
}
