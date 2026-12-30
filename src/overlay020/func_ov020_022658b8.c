typedef unsigned short u16;
typedef unsigned int u32;

typedef struct GraphicsLoadRequest {
    void *file;
    int unk4;
    int map;
    int tileOffset;
    short paletteOffset;
    unsigned short spriteCount;
    unsigned short layer : 4;
    unsigned short unk14_4 : 1;
    unsigned short unk14_5 : 11;
    unsigned short unk16;
    u32 unk18_0 : 14;
    u32 unk18_14 : 3;
    u32 unk18_17 : 15;
    int unk1c;
    int unk20;
} GraphicsLoadRequest;

typedef struct {
    char pad0[4];
    u32 unk4_0 : 3;
    u32 unk4_3 : 1;
} Struct_02096fa8;

#define REG_DB_DISPCNT (*(volatile u32 *)0x04001000)
#define REG_DB_BG1CNT (*(volatile u16 *)0x0400100a)
#define REG_DB_BG1OFS (*(volatile u32 *)0x04001014)

extern Struct_02096fa8 data_02096fa8;
extern const char data_ov020_0227ee8c[];
extern const char data_ov020_0227eea4[];
extern int func_0201bafc(GraphicsLoadRequest *load);
extern void *func_02006d98(const char *path, int mode);
extern int GraphicsLoad_Run(GraphicsLoadRequest *load);
extern void func_02006d70(void *arg0);

void func_ov020_022658b8(void *arg0) {
    GraphicsLoadRequest load;
    u32 planes;

    REG_DB_BG1OFS = 0;
    REG_DB_BG1CNT = (REG_DB_BG1CNT & ~3) | 3;
    REG_DB_BG1CNT = (REG_DB_BG1CNT & 0x43) | 0x184;
    func_0201bafc(&load);
    load.file = func_02006d98(data_02096fa8.unk4_3 ? data_ov020_0227ee8c : data_ov020_0227eea4, 4);
    load.layer = 6;
    load.map = 0;
    load.tileOffset = 0x1400;
    load.unk14_4 = 1;
    load.unk18_14 = 1;
    load.paletteOffset = 0;
    GraphicsLoad_Run(&load);
    func_02006d70(load.file);
    planes = (REG_DB_DISPCNT & 0x1f00) >> 8;
    REG_DB_DISPCNT = (REG_DB_DISPCNT & ~0x1f00) | ((planes | 2) << 8);
}
