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
    unsigned short tiles[32];
} ScreenRow;

typedef struct {
    char pad0[4];
    int mode;
    char pad8[0x24];
    int height;
    char pad30[0x54];
    ScreenRow frameRows[3];
} Ov020Dialog;

extern int func_0201bafc(void *dest);
extern void *func_02006d98(const char *path, int mode);
extern int GraphicsLoad_Run(GraphicsLoadRequest *load);
extern void func_02006d70(void *arg0);
extern ScreenRow *G2S_GetBG3ScrPtr(void);
extern void MIi_CpuCopyFast(const void *src, void *dst, unsigned int size);
extern const char data_ov020_0227ea40[];
extern const char data_ov020_0227ebd4[];
extern const char data_ov020_0227ea24[];
extern const char data_ov020_0227ea08[];
extern const char data_ov020_0227e91c[];

void func_ov020_02261088(Ov020Dialog *dialog, int rows) {
    GraphicsLoadRequest load;
    int direct = 0;
    int paletteSlot;
    const char *path;
    int i;
    ScreenRow *dest;

    func_0201bafc(&load);
    switch (dialog->mode) {
    case 2:
        path = data_ov020_0227ea40;
        paletteSlot = 4;
        break;
    case 0x20:
        dialog->height = 2;
        path = data_ov020_0227ebd4;
        paletteSlot = 4;
        break;
    case 0xb:
        dialog->height = 0x16;
        path = data_ov020_0227ea24;
        paletteSlot = 7;
        direct = 1;
        break;
    default:
        if (dialog->mode < 0) {
            dialog->height = 0x15;
            path = data_ov020_0227e91c;
            paletteSlot = 6;
            direct = 1;
        } else {
            path = data_ov020_0227ea08;
            paletteSlot = 3;
        }
        break;
    }
    load.file = func_02006d98(path, 4);
    load.layer = 8;
    load.map = direct ? G2S_GetBG3ScrPtr() : &dialog->frameRows[0];
    load.tileOffset = 0xdc40;
    load.extendedSlot = 7;
    load.paletteOffset = paletteSlot << 9;
    load.useExtendedPalette = 1;
    GraphicsLoad_Run(&load);
    func_02006d70(load.file);
    if (direct) {
        return;
    }
    if (dialog->mode == 0x20) {
        MIi_CpuCopyFast(&dialog->frameRows[0], G2S_GetBG3ScrPtr(), 0x80);
        return;
    }
    dialog->height = rows;
    MIi_CpuCopyFast(&dialog->frameRows[0], G2S_GetBG3ScrPtr(), 0x40);
    rows -= 2;
    for (i = 0; i < rows; i++) {
        dest = G2S_GetBG3ScrPtr() + (i + 1);
        MIi_CpuCopyFast(&dialog->frameRows[1], dest, 0x40);
    }
    dest = G2S_GetBG3ScrPtr() + (i + 1);
    MIi_CpuCopyFast(&dialog->frameRows[2], dest, 0x40);
}
