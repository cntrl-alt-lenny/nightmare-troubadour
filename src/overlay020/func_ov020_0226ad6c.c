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
    int unk18;
    int unk1c;
    int unk20;
} GraphicsLoadRequest;

extern const char *data_ov020_0227da28[];
extern const char data_ov020_0227f0bc[];
extern int OS_SPrintf(char *dst, const char *format, ...);
extern void *func_02006d98(const char *path, int mode);
extern int func_0201bafc(GraphicsLoadRequest *load);
extern int GraphicsLoad_Run(GraphicsLoadRequest *load);
extern void func_02006d70(void *arg0);

void func_ov020_0226ad6c(void *unused, int slot, int action) {
    char path[0x20];
    GraphicsLoadRequest load;
    void *file;

    OS_SPrintf(path, data_ov020_0227f0bc, data_ov020_0227da28[action]);
    file = func_02006d98(path, 4);
    func_0201bafc(&load);
    load.file = file;
    load.layer = 9;
    load.tileOffset = (slot << 12) + 0x1800;
    load.paletteOffset = -1;
    GraphicsLoad_Run(&load);
    func_02006d70(file);
}
