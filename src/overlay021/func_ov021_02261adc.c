typedef unsigned short u16;
typedef unsigned int u32;

#define REG_DISPCNT (*(volatile u32 *)0x04000000)
#define REG_DISPCNT_SUB (*(volatile u32 *)0x04001000)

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
    u32 unk18_0 : 14;
    u32 unk18_14 : 3;
    u32 unk18_17 : 15;
    int unk1c;
    int unk20;
} GraphicsLoadRequest;

extern const char data_ov021_02262228[];
extern const char data_ov021_02262240[];
extern const char data_ov021_02262254[];
extern const char data_ov021_0226226c[];
extern const char data_ov021_02262284[];

extern int func_0201bafc(GraphicsLoadRequest *load);
extern void *func_02006d98(const char *path, int mode);
extern int GraphicsLoad_Run(GraphicsLoadRequest *load);
extern void func_02006d70(void *arg0);

static inline int GetVisiblePlane(void) {
    return (REG_DISPCNT & 0x1f00) >> 8;
}

static inline void SetVisiblePlane(int plane) {
    REG_DISPCNT = (REG_DISPCNT & ~0x1f00) | (plane << 8);
}

static inline int GetVisiblePlaneSub(void) {
    return (REG_DISPCNT_SUB & 0x1f00) >> 8;
}

static inline void SetVisiblePlaneSub(int plane) {
    REG_DISPCNT_SUB = (REG_DISPCNT_SUB & ~0x1f00) | (plane << 8);
}

void func_ov021_02261adc(void) {
    GraphicsLoadRequest load;

    func_0201bafc(&load);
    load.file = func_02006d98(data_ov021_02262228, 4);
    load.layer = 4;
    load.map = 0;
    load.tileOffset = 0x10000;
    load.unk14_4 = 1;
    load.paletteOffset = 0x600;
    GraphicsLoad_Run(&load);
    load.layer = 9;
    GraphicsLoad_Run(&load);
    func_02006d70(load.file);

    func_0201bafc(&load);
    load.file = func_02006d98(data_ov021_02262240, 4);
    load.layer = 9;
    load.map = 0;
    load.tileOffset = 0x12000;
    load.unk14_4 = 1;
    load.paletteOffset = -1;
    GraphicsLoad_Run(&load);
    func_02006d70(load.file);

    func_0201bafc(&load);
    load.file = func_02006d98(data_ov021_02262254, 4);
    load.layer = 9;
    load.map = 0;
    load.tileOffset = 0;
    load.unk14_4 = 1;
    load.paletteOffset = -1;
    GraphicsLoad_Run(&load);
    func_02006d70(load.file);

    func_0201bafc(&load);
    load.file = func_02006d98(data_ov021_0226226c, 4);
    load.layer = 9;
    load.map = 0;
    load.tileOffset = 0x4000;
    load.unk14_4 = 1;
    load.paletteOffset = -1;
    GraphicsLoad_Run(&load);
    func_02006d70(load.file);

    func_0201bafc(&load);
    load.file = func_02006d98(data_ov021_02262284, 4);
    load.layer = 4;
    load.map = 0;
    load.tileOffset = 0x14c00;
    load.unk14_4 = 1;
    load.paletteOffset = 0xa00;
    GraphicsLoad_Run(&load);
    load.layer = 9;
    GraphicsLoad_Run(&load);
    func_02006d70(load.file);

    SetVisiblePlane(GetVisiblePlane() | 0x10);
    SetVisiblePlaneSub(GetVisiblePlaneSub() | 0x10);
}
