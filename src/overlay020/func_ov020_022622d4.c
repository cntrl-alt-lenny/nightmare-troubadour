typedef struct GraphicsLoadRequest {
    void *file;
    int unk4;
    void *map;
    int tileOffset;
    short paletteOffset;
    unsigned short spriteCount;
    unsigned short layer : 4;
    unsigned short useExtendedPalette : 1;
    unsigned short unk14_5 : 11;
    unsigned short unk16;
    unsigned int unk18_0 : 14;
    unsigned int extendedSlot : 3;
    unsigned int unk18_17 : 15;
    int unk1c;
    int unk20;
} GraphicsLoadRequest;

typedef struct {
    int active;
    char pad4[0x14];
    int pressTicks;
    char pad1c[4];
} Ov020Button;

typedef struct {
    int active;
    char pad4[0x54];
    void *unk58;
    char pad5c[4];
    void *unk60;
    char pad64[0x120];
    int unk184;
    Ov020Button buttons[3];
} Ov020Dialog;

extern int func_0201bafc(void *dest);
extern void *func_02006d98(const char *path, int mode);
extern int GraphicsLoad_Run(GraphicsLoadRequest *load);
extern void func_02006d70(void *arg0);
extern const char *data_ov020_0227e934[];
extern const char data_ov020_0227eca0[];
extern const char data_ov020_0227ecbc[];

void func_ov020_022622d4(Ov020Dialog *dialog) {
    GraphicsLoadRequest background, sprites, shared;
    unsigned int i;
    int j;
    void *file;

    dialog->active = 0;
    dialog->unk58 = 0;
    dialog->unk60 = 0;
    dialog->unk184 = 0;
    for (j = 0; j < 3; j++) {
        dialog->buttons[j].active = 0;
        dialog->buttons[j].pressTicks = 0;
    }
    for (i = 0; i < 6; i++) {
        func_0201bafc(&background);
        background.file = func_02006d98(data_ov020_0227e934[i], 4);
        background.layer = 8;
        background.map = (void *)-1;
        background.tileOffset = -1;
        background.extendedSlot = 3;
        background.paletteOffset = (i + 2) * 0x200;
        background.useExtendedPalette = 1;
        GraphicsLoad_Run(&background);
        background.layer = 7;
        background.extendedSlot = 2;
        background.paletteOffset = (i + 2) * 0x200;
        GraphicsLoad_Run(&background);
        func_02006d70(background.file);
    }
    file = func_02006d98(data_ov020_0227eca0, 4);
    func_0201bafc(&sprites);
    sprites.file = file;
    sprites.layer = 9;
    sprites.tileOffset = -1;
    sprites.useExtendedPalette = 1;
    sprites.paletteOffset = 0xa00;
    GraphicsLoad_Run(&sprites);
    func_02006d70(file);
    func_0201bafc(&shared);
    shared.file = func_02006d98(data_ov020_0227ecbc, 4);
    shared.layer = 7;
    shared.map = (void *)-1;
    shared.tileOffset = -1;
    shared.extendedSlot = 2;
    shared.paletteOffset = 0;
    shared.useExtendedPalette = 1;
    GraphicsLoad_Run(&shared);
    shared.layer = 9;
    shared.extendedSlot = 0;
    shared.paletteOffset = 0xc00;
    GraphicsLoad_Run(&shared);
    func_02006d70(shared.file);
}
