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

extern void *func_02006d98(const char *path, int mode);
extern void func_02006d70(void *arg0);
extern int func_0201bafc(GraphicsLoadRequest *load);
extern int GraphicsLoad_Run(GraphicsLoadRequest *load);
extern char data_ov020_0227e7a0[];

void func_ov020_0225ad18(void) {
    GraphicsLoadRequest load;
    void *file;

    file = func_02006d98(data_ov020_0227e7a0, 4);
    func_0201bafc(&load);
    load.file = file;
    load.layer = 9;
    load.tileOffset = 0x800;
    load.paletteOffset = 0x40;
    GraphicsLoad_Run(&load);
    func_02006d70(file);
}
