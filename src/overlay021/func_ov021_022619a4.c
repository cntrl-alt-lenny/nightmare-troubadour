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

typedef struct {
    char pad0[0xb94];
    int unkB94;
    char padB98[0x78];
    int unkC10;
} SharedState;

typedef struct {
    char pad0[0x5cc];
    unsigned char unk5cc_0 : 3;
} Struct_02096fa8;

extern SharedState gSharedState;
extern int data_02094cf8[];
extern Struct_02096fa8 data_02096fa8;
extern const char data_ov021_022621c0[];
extern const char data_ov021_022621dc[];
extern const char data_ov021_022621f8[];
extern const char data_ov021_02262210[];

extern int OS_SPrintf(char *dst, const char *format, ...);
extern int func_020070d0(const char *path);
extern void *func_02006d98(const char *path, int mode);
extern int func_0201bafc(GraphicsLoadRequest *load);
extern int GraphicsLoad_Run(GraphicsLoadRequest *load);
extern void func_02006d70(void *arg0);

void func_ov021_022619a4(int side) {
    char path[0x20];
    GraphicsLoadRequest load;
    void *file;
    int id = data_02094cf8[gSharedState.unkC10 ^ side];

    if (id == 0) {
        if (side != 0) {
            OS_SPrintf(path, data_ov021_022621c0, 0x63, gSharedState.unkB94 + 1);
        } else {
            OS_SPrintf(path, data_ov021_022621dc, 0, data_02096fa8.unk5cc_0 + 1);
        }
    } else {
        OS_SPrintf(path, data_ov021_022621f8, id);
        if (!func_020070d0(path)) {
            OS_SPrintf(path, data_ov021_02262210);
        }
    }
    file = func_02006d98(path, 4);
    func_0201bafc(&load);
    load.file = file;
    load.layer = 4;
    load.tileOffset = side * 0x1000 + 0x12c00;
    load.unk14_4 = 1;
    load.paletteOffset = 0x800;
    GraphicsLoad_Run(&load);
    load.layer = 9;
    GraphicsLoad_Run(&load);
    func_02006d70(file);
}
