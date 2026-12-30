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
    const char *path;
    int offset;
} StatusPicture;

extern const StatusPicture data_ov020_0227dafc[12];
extern void *func_02006d98(const char *path, int mode);
extern int func_0201bafc(GraphicsLoadRequest *load);
extern int GraphicsLoad_Run(GraphicsLoadRequest *load);
extern void func_02006d70(void *arg0);

void func_ov020_0226e73c(int unused) {
    GraphicsLoadRequest load;
    int i;
    void *file;

    for (i = 0; i < sizeof(data_ov020_0227dafc) / sizeof(data_ov020_0227dafc[0]); i++) {
        file = func_02006d98(data_ov020_0227dafc[i].path, 4);
        func_0201bafc(&load);
        load.layer = 4;
        load.tileOffset = data_ov020_0227dafc[i].offset;
        load.file = file;
        load.paletteOffset = -(i > 0);
        GraphicsLoad_Run(&load);
        func_02006d70(file);
    }
}
