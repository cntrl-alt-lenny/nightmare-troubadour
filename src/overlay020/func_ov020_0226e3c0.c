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
    const char *name[6];
} NameTable;

typedef struct {
    int randomSeed;
    int localPlayer;
} Ov020DuelInfo;

typedef struct {
    int unk0;
    int unk4;
    int unk8;
    int unkC;
} Ov020StatusPanel;

extern Ov020DuelInfo gOv020_DuelInfo;
extern const NameTable data_ov020_0227f374;
extern const char data_ov020_0227f48c[];
extern int OS_SPrintf(char *dst, const char *format, ...);
extern void *func_02006d98(const char *path, int mode);
extern int func_0201bafc(GraphicsLoadRequest *load);
extern int GraphicsLoad_Run(GraphicsLoadRequest *load);
extern void func_02006d70(void *arg0);

void func_ov020_0226e3c0(Ov020StatusPanel *self, int index) {
    NameTable names;
    char path[32];
    GraphicsLoadRequest load;
    int player;
    void *file;

    if (self->unk4 == 0) {
        return;
    }
    player = self->unkC;
    if (player < 0) {
        return;
    }
    if (index == 7) {
        return;
    }
    names = data_ov020_0227f374;
    OS_SPrintf(path, data_ov020_0227f48c, names.name[index],
            player == (gOv020_DuelInfo.localPlayer ^ 1));
    file = func_02006d98(path, 4);
    func_0201bafc(&load);
    load.file = file;
    load.layer = 4;
    load.tileOffset = 0x3580;
    load.paletteOffset = -1;
    GraphicsLoad_Run(&load);
    func_02006d70(file);
}
