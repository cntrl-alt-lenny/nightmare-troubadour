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
    int unk0;
    int unk4;
    int unk8;
    int unkC;
} Ov020CardInfo;

extern const char *data_ov020_0227da84[];
extern const char *data_ov020_0227daa8[];
extern const char data_ov020_0227f1f4[];
extern const char data_ov020_0227f20c[];
extern int OS_SPrintf(char *dst, const char *format, ...);
extern void *func_02006d98(const char *path, int mode);
extern int func_0201bafc(GraphicsLoadRequest *load);
extern int GraphicsLoad_Run(GraphicsLoadRequest *load);
extern void func_02006d70(void *arg0);

void func_ov020_0226b97c(Ov020CardInfo *info, int choice) {
    char path[0x20];
    GraphicsLoadRequest load;
    void *file;

    if (choice == 0) {
        return;
    }
    if (info->unkC == choice) {
        return;
    }
    info->unkC = choice;
    if (choice < 7) {
        OS_SPrintf(path, data_ov020_0227f1f4, data_ov020_0227da84[choice - 1]);
    } else {
        OS_SPrintf(path, data_ov020_0227f20c, data_ov020_0227daa8[choice - 8]);
    }
    file = func_02006d98(path, 4);
    func_0201bafc(&load);
    load.file = file;
    load.layer = 5;
    load.map = -1;
    load.tileOffset = 0x380;
    load.paletteOffset = 0x140;
    GraphicsLoad_Run(&load);
    func_02006d70(file);
}
