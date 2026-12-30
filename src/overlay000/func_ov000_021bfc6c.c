typedef short s16;
typedef unsigned short u16;
typedef unsigned int u32;

typedef struct {
    void *file;
    int unk4;
    int map;
    int tileOffset;
    s16 paletteOffset;
    u16 unk12;
    u16 layer : 4;
    u16 useExtendedPalette : 1;
    u16 unk14_5 : 11;
    u32 x : 7;
    u32 y : 7;
    u32 unk18_14 : 18;
    int unk1c;
    int unk20;
} GraphicsLoadRequest;

typedef struct {
    const char *paths[6];
} WipeFiles;

typedef struct {
    void *unk0;
    char pad4[0x18];
    u32 wipeTime : 8;
    u32 wipePattern : 4;
    u32 wipeUncovers : 1;
    u32 unk1c_13 : 19;
} Background;

typedef struct {
    char pad0[0x130];
    u32 unk130_0 : 16;
    u32 loaded : 1;
    u32 unk130_17 : 15;
} Story;

#define REG_DB_BG2CNT (*(volatile u16 *)0x0400100c)
#define REG_DB_BG2OFS (*(volatile u32 *)0x04001018)

extern const WipeFiles data_ov000_02257fe4;
extern Background data_ov000_0225cf3c;
extern Story data_ov000_0225cf5c;

extern void func_ov000_021b7c9c(int screen, int first, int second);
extern int func_0201bafc(void *dest);
extern void *func_02006d98(const char *path, int mode);
extern int GraphicsLoad_Run(GraphicsLoadRequest *load);
extern void Ov000_ShowPlanes(int screen, int planes);

void func_ov000_021bfc6c(int pattern, int uncovers) {
    GraphicsLoadRequest load;
    WipeFiles files = data_ov000_02257fe4;

    data_ov000_0225cf5c.loaded = 0;
    data_ov000_0225cf3c.wipeUncovers = uncovers;
    data_ov000_0225cf3c.wipePattern = pattern;
    REG_DB_BG2CNT = (REG_DB_BG2CNT & 0x43) | 0x408;
    func_ov000_021b7c9c(1, 4, 0);
    func_0201bafc(&load);
    load.file = func_02006d98(files.paths[data_ov000_0225cf3c.wipePattern], 4);
    load.layer = 7;
    load.x = 0;
    load.y = 0;
    load.map = -1;
    load.tileOffset = 0;
    load.paletteOffset = 0xe0;
    load.useExtendedPalette = 0;
    GraphicsLoad_Run(&load);
    Ov000_ShowPlanes(1, 4);
    data_ov000_0225cf3c.wipeTime = 255;
    REG_DB_BG2OFS = 0;
}
