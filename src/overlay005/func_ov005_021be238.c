typedef struct GraphicsLoadRequest {
    void *file;
    int unk4;
    int map;
    int tileOffset;
    short paletteOffset;
    unsigned short spriteCount;
    unsigned short layer : 4;
    unsigned short unk14_4 : 12;
    unsigned short unk16;
    int unk18;
    int unk1c;
    int unk20;
    int unk24;
} GraphicsLoadRequest;

extern int OS_SPrintf(char *dst, const char *format, ...);
extern void *func_02006d98(const char *path, int mode);
extern void func_02006d70(void *arg0);
extern int func_0201bafc(GraphicsLoadRequest *load);
extern int GraphicsLoad_Run(GraphicsLoadRequest *load);
extern char data_ov005_021c0760[];

int func_ov005_021be238(int unused) {
    char path[32];
    GraphicsLoadRequest load;
    void *file;

    OS_SPrintf(path, data_ov005_021c0760);
    file = func_02006d98(path, 4);
    func_0201bafc(&load);
    load.file = file;
    load.layer = 8;
    load.map = -1;
    load.tileOffset = 0x3dc0;
    load.paletteOffset = 0x1a0;
    GraphicsLoad_Run(&load);
    func_02006d70(file);
    return 1;
}
