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
    char pad0[0xb70];
    int unkB70;
} SharedState;

extern SharedState gSharedState;
extern const char data_ov020_0227f288[];
extern const char data_ov020_0227f448[];
extern const char data_ov020_0227f44c[];
extern const char data_ov020_0227f454[];
extern const char data_ov020_0227f470[];
extern int OS_SPrintf(char *dst, const char *format, ...);
extern void *func_02006d98(const char *path, int mode);
extern int func_0201bafc(GraphicsLoadRequest *load);
extern int GraphicsLoad_Run(GraphicsLoadRequest *load);
extern void func_02006d70(void *arg0);

void func_ov020_0226e2c0(void *unused, int kind, int number) {
    char path[32];
    GraphicsLoadRequest load;
    const char *name = 0;
    void *file;

    if (gSharedState.unkB70 == 3) {
        switch (kind) {
        case 1:
            name = data_ov020_0227f448;
            break;
        case 2:
        case 3:
            name = data_ov020_0227f44c;
            break;
        }
        OS_SPrintf(path, data_ov020_0227f454, name, number);
    } else {
        switch (kind) {
        case 1:
            name = data_ov020_0227f448;
            break;
        case 2:
            name = data_ov020_0227f44c;
            break;
        case 3:
            name = data_ov020_0227f288;
            break;
        }
        OS_SPrintf(path, data_ov020_0227f470, name, number);
    }
    file = func_02006d98(path, 4);
    func_0201bafc(&load);
    load.file = file;
    load.layer = 4;
    load.tileOffset = 0x5080;
    load.paletteOffset = 0;
    GraphicsLoad_Run(&load);
    func_02006d70(file);
}
