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
    unsigned int unk18_0 : 14;
    unsigned int unk18_14 : 3;
    unsigned int unk18_17 : 15;
    int unk1c;
    int unk20;
} GraphicsLoadRequest;

#define REG_DISPCNT (*(volatile u32 *)0x4000000)
#define REG_BG1CNT (*(volatile u16 *)0x400000a)
#define REG_BG1OFS (*(volatile u32 *)0x4000014)
#define REG_DB_DISPCNT (*(volatile u32 *)0x4001000)
#define REG_DB_BG1CNT (*(volatile u16 *)0x400100a)
#define REG_DB_BG1OFS (*(volatile u32 *)0x4001014)

extern const char data_ov021_0226229c[];
extern const char data_ov021_022622b4[];
extern int func_0201bafc(GraphicsLoadRequest *load);
extern void *func_02006d98(const char *path, int mode);
extern int GraphicsLoad_Run(GraphicsLoadRequest *load);
extern void func_02006d70(void *arg0);

void func_ov021_02261d48(void) {
    REG_BG1OFS = 0;
    REG_BG1CNT = (REG_BG1CNT & ~3) | 3;
    REG_BG1CNT = (REG_BG1CNT & 0x43) | 0x8084;
    {
        GraphicsLoadRequest load;

        func_0201bafc(&load);
        load.file = func_02006d98(data_ov021_0226229c, 4);
        load.layer = 1;
        load.map = 0;
        load.tileOffset = 0;
        load.paletteOffset = 0;
        GraphicsLoad_Run(&load);
        func_02006d70(load.file);
    }
    REG_DB_BG1OFS = 0;
    REG_DB_BG1CNT = (REG_DB_BG1CNT & ~3) | 3;
    REG_DB_BG1CNT = (REG_DB_BG1CNT & 0x43) | 0x8084;
    {
        GraphicsLoadRequest load;

        func_0201bafc(&load);
        load.file = func_02006d98(data_ov021_022622b4, 4);
        load.layer = 6;
        load.map = 0;
        load.tileOffset = 0;
        load.paletteOffset = 0;
        GraphicsLoad_Run(&load);
        func_02006d70(load.file);
    }
    {
        u32 planes = (REG_DISPCNT & 0x1f00) >> 8;
        REG_DISPCNT = (REG_DISPCNT & ~0x1f00) | ((planes | 2) << 8);
    }
    {
        u32 planes = (REG_DB_DISPCNT & 0x1f00) >> 8;
        REG_DB_DISPCNT = (REG_DB_DISPCNT & ~0x1f00) | ((planes | 2) << 8);
    }
}
