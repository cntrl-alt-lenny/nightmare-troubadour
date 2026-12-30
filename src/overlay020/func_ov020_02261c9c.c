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

typedef struct {
    const char *path;
    int tileOffset;
} SpriteFile;

extern void *func_02006d98(const char *path, int mode);
extern void func_02006d70(void *arg0);
extern int func_0201bafc(GraphicsLoadRequest *load);
extern int GraphicsLoad_Run(GraphicsLoadRequest *load);
extern SpriteFile data_ov020_0227ea78[];

void func_ov020_02261c9c(int unused) {
    GraphicsLoadRequest load;
    unsigned int i;

    for (i = 0; i < 14; i++) {
        func_0201bafc(&load);
        load.file = func_02006d98(data_ov020_0227ea78[i].path, 4);
        load.layer = 9;
        load.tileOffset = data_ov020_0227ea78[i].tileOffset;
        load.paletteOffset = -1;
        GraphicsLoad_Run(&load);
        func_02006d70(load.file);
    }
}
