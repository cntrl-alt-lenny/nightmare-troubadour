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

typedef struct {
    const char *path[3];
} PathTable;

extern const PathTable data_ov015_02269f70;
extern int func_0201bafc(GraphicsLoadRequest *load);
extern void *func_02006d98(const char *path, int mode);
extern int GraphicsLoad_Run(GraphicsLoadRequest *load);
extern void func_02006d70(void *arg0);

void func_ov015_022660b8(int index) {
    GraphicsLoadRequest load;
    PathTable paths = data_ov015_02269f70;

    func_0201bafc(&load);
    if (index >= 2) {
        index = 2;
    }
    load.file = func_02006d98(paths.path[index], 4);
    load.layer = 6;
    load.map = -1;
    load.tileOffset = -1;
    load.paletteOffset = 0x80;
    load.unk14_4 = 0;
    GraphicsLoad_Run(&load);
    func_02006d70(load.file);
}
