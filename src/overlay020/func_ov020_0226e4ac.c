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
    int visible;
    int unk8;
    int turnPlayer;
} Ov020StatusPanel;

typedef struct {
    int randomSeed;
    int localPlayer;
} Ov020DuelInfo;

extern Ov020DuelInfo gOv020_DuelInfo;
extern const char data_ov020_0227f4a8[];
extern const char data_ov020_0227f4c4[];
extern int OS_SPrintf(char *dst, const char *format, ...);
extern void *func_02006d98(const char *path, int mode);
extern int func_0201bafc(GraphicsLoadRequest *load);
extern int GraphicsLoad_Run(GraphicsLoadRequest *load);
extern void func_02006d70(void *arg0);

void func_ov020_0226e4ac(Ov020StatusPanel *panel, int player) {
    if (panel->visible == 0) {
        return;
    }
    if (panel->turnPlayer < 0) {
        return;
    }
    {
        char path[32];
        GraphicsLoadRequest load;
        void *file;

        OS_SPrintf(path, data_ov020_0227f4a8, player == (gOv020_DuelInfo.localPlayer ^ 1));
        file = func_02006d98(path, 4);
        func_0201bafc(&load);
        load.file = file;
        load.layer = 4;
        load.tileOffset = 0x2a80;
        load.paletteOffset = -1;
        GraphicsLoad_Run(&load);
        func_02006d70(file);
    }
    {
        char path[32];
        GraphicsLoadRequest load;
        void *file;

        OS_SPrintf(path, data_ov020_0227f4c4, player == (gOv020_DuelInfo.localPlayer ^ 1));
        file = func_02006d98(path, 4);
        func_0201bafc(&load);
        load.file = file;
        load.layer = 4;
        load.tileOffset = 0x3080;
        load.paletteOffset = -1;
        GraphicsLoad_Run(&load);
        func_02006d70(file);
    }
}
