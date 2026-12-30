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
extern int func_0201bafc(void *dest);
extern int GraphicsLoad_Run(GraphicsLoadRequest *load);
extern char data_ov020_0227eebc[];

void func_ov020_02267704(void *unused) {
    char path[32];
    GraphicsLoadRequest load;
    void *file;

    OS_SPrintf(path, data_ov020_0227eebc);
    file = func_02006d98(path, 4);
    func_0201bafc(&load);
    load.file = file;
    load.layer = 9;
    load.tileOffset = 0x9f00;
    load.paletteOffset = -1;
    GraphicsLoad_Run(&load);
    func_02006d70(file);
}
