typedef unsigned short u16;
typedef unsigned int u32;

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

typedef struct {
    int unk0;
    int unk4;
    int unk8;
} UnkInfo;

extern const char *data_ov020_0227daa8[];
extern const char data_ov020_0227f20c[];
extern int OS_SPrintf(char *dst, const char *format, ...);
extern void *func_02006d98(const char *path, int mode);
extern int func_0201bafc(GraphicsLoadRequest *load);
extern int GraphicsLoad_Run(GraphicsLoadRequest *load);
extern void func_02006d70(void *arg0);

void func_ov020_0226bbbc(UnkInfo *info, int kind) {
    char path[0x20];
    GraphicsLoadRequest load;
    void *file;

    if (kind == 0 || info->unk8 == kind) {
        return;
    }
    info->unk8 = kind;
    OS_SPrintf(path, data_ov020_0227f20c, data_ov020_0227daa8[kind - 1]);
    file = func_02006d98(path, 4);
    func_0201bafc(&load);
    load.file = file;
    load.layer = 5;
    load.map = -1;
    load.tileOffset = 0x280;
    load.paletteOffset = 0xe0;
    GraphicsLoad_Run(&load);
    func_02006d70(file);
}
