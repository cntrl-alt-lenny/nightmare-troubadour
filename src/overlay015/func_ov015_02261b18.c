typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

#define ARRAY_COUNT(array) (sizeof(array) / sizeof((array)[0]))

#define REG_DISPCNT (*(volatile u32 *)0x04000000)
#define REG_BG0CNT (*(volatile u16 *)0x04000008)
#define REG_BG1CNT (*(volatile u16 *)0x0400000a)
#define REG_DISPCNT_SUB (*(volatile u32 *)0x04001000)
#define REG_BG0CNT_SUB (*(volatile u16 *)0x04001008)
#define REG_BG1CNT_SUB (*(volatile u16 *)0x0400100a)
#define REG_BG2CNT_SUB (*(volatile u16 *)0x0400100c)
#define REG_BG3CNT_SUB (*(volatile u16 *)0x0400100e)
#define REG_BG3PA_SUB_ADDR ((void *)0x04001030)

typedef struct CellAnimation CellAnimation;

struct Mtx22 {
    int m[4];
};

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
    char *unk0[4];
} FileNames;

typedef struct {
    u32 unk0_0 : 3;
    u32 unk0_3 : 4;
    u32 unk0_7 : 9;
    u32 unk0_16 : 9;
    u32 unk0_25 : 7;
    u8 pad4[2];
    u8 unk6;
    u8 unk7;
    u8 unk8;
    u8 unk9;
    u8 padA[0xa];
} Ov015Button;

typedef struct {
    u16 x;
    u16 y;
} Point;

typedef struct {
    u8 unk0;
    u8 unk1;
} Frames;

typedef struct {
    u8 pad0[0x1c];
} UnkStruct_0226505c;

typedef struct {
    u8 pad0[0xeb0];
    Ov015Button unkEB0[4];
    Ov015Button unkF00[1];
    u8 padF14[0x4e0];
    UnkStruct_0226505c unk13F4;
    Ov015Button *unk1410[5];
    u8 pad1424[0x70];
    u32 unk1494_0 : 5;
    u32 unk1494_5 : 21;
    u32 unk1494_26 : 5;
    u32 unk1494_31 : 1;
    u32 unk1498_0 : 8;
    u32 unk1498_8 : 5;
    u32 unk1498_13 : 16;
    u32 unk1498_29 : 3;
    u8 pad149C[8];
    u32 unk14A4_0 : 16;
    u32 unk14A4_16 : 3;
    u32 unk14A4_19 : 13;
} Ov015Work;

typedef struct {
    u8 pad0[0xa4];
    u16 unkA4;
} Ov015Scroll;

typedef struct {
    u8 pad0[0x494];
    u32 unk494_0 : 6;
    u32 unk494_6 : 1;
    u32 unk494_7 : 25;
} UnkStruct_02019a88;

typedef struct UnkStruct_0226b668 UnkStruct_0226b668;

extern Ov015Work data_ov015_0226a4a8;
extern Ov015Scroll data_ov015_0226b8a8;
extern UnkStruct_0226b668 data_ov015_0226b668;
extern const char data_ov015_02269f1c[];
extern const char data_ov015_02269f38[];
extern const FileNames data_ov015_02269d00;
extern int data_ov015_0226a4d0;
extern int data_ov015_0226a4d4;
extern CellAnimation *data_ov015_0226a4d8[];
extern void *data_ov015_0226a4e0;
extern const Point data_ov015_02269784[4];
extern const Point data_ov015_02269774[4];
extern const Frames data_ov015_0226976c[4];
extern const Point data_ov015_02269764[1];
extern const Point data_ov015_02269768[1];
extern const Frames data_ov015_0226975c[1];

extern int func_ov015_0226212c(void);
extern void NNS_G3dGlbLightVector(unsigned int a, int x, int y, int z);
extern void NNS_G3dGlbLightColor(unsigned int a, unsigned int b);
extern void G3d_SetDefaultPolygonAttributes(int lights, int polygonMode, int cull, int polygonId, int alpha, int miscFlags);
extern void func_ov015_02262528(void);
extern int func_0201bafc(GraphicsLoadRequest *load);
extern void *func_02006d98(const char *path, int mode);
extern int GraphicsLoad_Run(GraphicsLoadRequest *load);
extern void func_02006d70(void *arg0);
extern void Ov000_ShowPlanes(int screen, int planes);
extern void GXS_SetGraphicsMode(unsigned int v);
extern void SpriteList_MakeMatrix(int scaleX, int scaleY, int angle, int *matrix);
extern void G2x_SetBGyAffine_(void *reg, const struct Mtx22 *mtx, int centerX, int centerY, int scrollX, int scrollY);
extern void VBlank_SetCallback(void (*callback)(void));
extern void func_ov000_021bffc4(void);
extern void func_ov015_02266148(int arg0);
extern void func_ov015_022651fc(UnkStruct_0226b668 *arg0);
extern void Layer_SetSpriteMapping(int layer, int mapping);
extern void func_0201c2f8(void);
extern void func_0201bb2c(int *arg0, int *arg1, void *arg2, int arg3, int arg4, int arg5, char **arg6, int arg7, int arg8, void **arg9);
extern void func_ov015_02264d24(void);
extern void func_ov000_021b6678(Ov015Button *work, int x, int y, int width, int height);
extern void func_ov000_021b6664(Ov015Button *work, int (*callback)(Ov015Button *work));
extern void func_ov000_021b666c(Ov015Button *work, int arg1, int arg2);
extern void func_ov015_02264a0c(void);
extern int func_02013010(void);
extern u8 func_ov015_02264dec(int row, int column);
extern UnkStruct_02019a88 *func_02019a88(void);
extern void func_ov000_021bfeb0(int arg0, int arg1, int arg2);
extern void Ov000_FadeIn(int white, int frames);
extern void Ov000_UpdateScreens(void);
extern void func_ov015_02260d20(int arg0);
extern int func_ov015_0226505c(UnkStruct_0226505c *arg0);
extern void GX_DispOn(void);
extern void func_ov015_0226517c(void);
extern void func_ov015_02264dbc(void);
extern int func_ov015_022632f0(Ov015Button *button);
extern int func_ov015_022631c8(Ov015Button *button);

int func_ov015_02261b18(void) {
    Ov015Work *work = &data_ov015_0226a4a8;

    func_ov015_0226212c();
    NNS_G3dGlbLightVector(0, 0, -0x1000, 0);
    NNS_G3dGlbLightVector(1, -0x93d, -0x93d, 0x93d);
    NNS_G3dGlbLightVector(2, 0x93d, -0x93d, 0x93d);
    NNS_G3dGlbLightVector(3, 0, -0x1000, 0);
    NNS_G3dGlbLightColor(0, 0x7fff);
    NNS_G3dGlbLightColor(1, 0x7fff);
    NNS_G3dGlbLightColor(2, 0x7fff);
    NNS_G3dGlbLightColor(3, 0x7fff);
    G3d_SetDefaultPolygonAttributes(7, 0, 2, 0, 0x1f, 0x800);
    func_ov015_02262528();

    REG_BG1CNT = (REG_BG1CNT & 0x43) | 0x2700;
    REG_BG0CNT = (REG_BG0CNT & ~3) | 3;
    REG_BG1CNT &= ~3;
    {
        GraphicsLoadRequest load;

        func_0201bafc(&load);
        load.file = func_02006d98(data_ov015_02269f1c, 4);
        load.layer = 1;
        load.unk18_0 = 0;
        load.unk18_7 = 0;
        load.map = 0;
        load.paletteOffset = 0;
        load.tileOffset = 0x20;
        GraphicsLoad_Run(&load);
        func_02006d70(load.file);
    }
    Ov000_ShowPlanes(0, 2);

    REG_BG0CNT_SUB = (REG_BG0CNT_SUB & 0x43) | 0x2694;
    REG_BG1CNT_SUB = (REG_BG1CNT_SUB & 0x43) | 0x2104;
    REG_BG2CNT_SUB = (REG_BG2CNT_SUB & 0x43) | 0x208;
    GXS_SetGraphicsMode(3);
    REG_BG3CNT_SUB = (REG_BG3CNT_SUB & 0x43) | 0x430c;
    {
        struct Mtx22 matrix;

        SpriteList_MakeMatrix(0x1000, 0x1000, 0, matrix.m);
        G2x_SetBGyAffine_(REG_BG3PA_SUB_ADDR, &matrix, 0x80, 0x60, 0, 0);
    }
    REG_BG0CNT_SUB = (REG_BG0CNT_SUB & ~3) | 3;
    REG_BG1CNT_SUB = (REG_BG1CNT_SUB & ~3) | 1;
    REG_BG2CNT_SUB = (REG_BG2CNT_SUB & ~3) | 1;
    REG_BG3CNT_SUB &= ~3;
    VBlank_SetCallback(func_ov015_02264dbc);
    func_ov000_021bffc4();
    func_ov015_02266148(data_ov015_0226b8a8.unkA4);
    func_ov015_022651fc(&data_ov015_0226b668);
    {
        GraphicsLoadRequest load;

        func_0201bafc(&load);
        load.file = func_02006d98(data_ov015_02269f38, 4);
        load.layer = 5;
        load.paletteOffset = 0x20;
        GraphicsLoad_Run(&load);
        load.paletteOffset = 0;
        GraphicsLoad_Run(&load);
        load.paletteOffset = 0x40;
        GraphicsLoad_Run(&load);
        func_02006d70(load.file);
    }
    Ov000_ShowPlanes(1, 0xd);

    REG_DISPCNT = (REG_DISPCNT & 0xffcfffef) | 0x10;
    REG_DISPCNT_SUB = (REG_DISPCNT_SUB & 0xffcfffef) | 0x200010;
    Layer_SetSpriteMapping(4, 0);
    Layer_SetSpriteMapping(9, 2);
    {
        FileNames files = data_ov015_02269d00;

        func_0201c2f8();
        func_0201bb2c(&data_ov015_0226a4d0, &data_ov015_0226a4d4, data_ov015_0226a4d8, 0x80, 0, 1, files.unk0, 0, 0x200, &data_ov015_0226a4e0);
    }
    func_ov015_02264d24();
    {
        int i;

        for (i = 0; i < ARRAY_COUNT(work->unkEB0); i++) {
            Ov015Button *button = &work->unkEB0[i];

            func_ov000_021b6678(button, data_ov015_02269774[i].x, data_ov015_02269774[i].y, data_ov015_02269784[i].x, data_ov015_02269784[i].y);
            func_ov000_021b6664(button, func_ov015_022632f0);
            func_ov000_021b666c(button, data_ov015_0226976c[i].unk0, data_ov015_0226976c[i].unk1);
            button->unk8 = i;
            work->unk1410[i + 1] = button;
        }
    }
    {
        int i;

        for (i = 0; i < ARRAY_COUNT(work->unkF00); i++) {
            Ov015Button *button = &work->unkF00[i];

            func_ov000_021b6678(button, data_ov015_02269768[i].x, data_ov015_02269768[i].y, data_ov015_02269764[i].x, data_ov015_02269764[i].y);
            func_ov000_021b6664(button, func_ov015_022631c8);
            func_ov000_021b666c(button, data_ov015_0226975c[i].unk0, data_ov015_0226975c[i].unk1);
            button->unk8 = i;
            work->unk1410[i] = button;
        }
    }
    func_ov015_02264a0c();
    {
        int value = func_02013010();
        int row = work->unk1494_0;
        int column = work->unk1494_26;
        int index = func_ov015_02264dec(row, column);

        if (func_02019a88()->unk494_6) {
            func_ov000_021bfeb0(2, 10, 0);
        } else {
            func_ov000_021bfeb0(row, func_ov015_02264dec(row, column), value);
        }
        work->unk14A4_16 = value;
        work->unk1498_13 = value;
        work->unk1498_8 = index;
    }
    Ov000_FadeIn(0, 0x10);
    Ov000_UpdateScreens();
    func_ov015_02260d20(1);
    func_ov015_0226505c(&work->unk13F4);
    GX_DispOn();
    REG_DISPCNT_SUB |= 0x10000;
    func_ov015_0226517c();
    return 1;
}
