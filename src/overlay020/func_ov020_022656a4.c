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
    int unk0;
    int unk4;
    int unk8;
} Ov020Banner;

extern const char data_ov020_0227ee74[];
extern int func_0201bafc(GraphicsLoadRequest *load);
extern void *func_02006d98(const char *path, int mode);
extern int GraphicsLoad_Run(GraphicsLoadRequest *load);
extern void func_02006d70(void *arg0);

void func_ov020_022656a4(Ov020Banner *banner) {
    GraphicsLoadRequest load;
    void *file;

    banner->unk0 = 0;
    banner->unk4 = 0;
    banner->unk8 = 0;
    file = func_02006d98(data_ov020_0227ee74, 4);
    func_0201bafc(&load);
    load.file = file;
    load.map = -1;
    load.tileOffset = -1;
    load.layer = 7;
    load.unk14_4 = 1;
    load.unk18_14 = 2;
    load.paletteOffset = 0x200;
    GraphicsLoad_Run(&load);
    func_0201bafc(&load);
    load.map = -1;
    load.tileOffset = -1;
    load.layer = 8;
    load.unk14_4 = 1;
    load.unk18_14 = 3;
    load.file = file;
    load.paletteOffset = 0x200;
    GraphicsLoad_Run(&load);
    func_02006d70(load.file);
}
