typedef unsigned int u32;
typedef unsigned short u16;
typedef unsigned char u8;

typedef struct GraphicsLoadRequest {
    void *file;
    int unk4;
    union {
        void *map;
        int mapOffset;
    } unk8;
    int tileOffset;
    short paletteOffset;
    unsigned short spriteCount;
    unsigned short layer : 4;
    unsigned short useExtendedPalette : 1;
    unsigned short unk14_5 : 11;
    unsigned short unk16;
    u32 unk18_0 : 14;
    u32 extendedSlot : 3;
    u32 unk18_17 : 15;
    int unk1c;
    int unk20;
} GraphicsLoadRequest;

typedef struct {
    u8 pad0[8];
    u32 unk8;
    u8 padc[0x1c];
    int unk28;
    u8 pad2c[0x58];
    u8 unk84[3][0x40];
} Ov020Dialog;

extern int func_0201bafc(void *dest);
extern void *func_02006d98(const char *path, int mode);
extern int GraphicsLoad_Run(GraphicsLoadRequest *load);
extern void func_02006d70(void *arg0);
extern int G2S_GetBG3ScrPtr(void);
extern const char data_ov020_0227ea5c[];
extern const char data_ov020_0227ebb8[];

void func_ov020_02260edc(Ov020Dialog *self) {
    GraphicsLoadRequest load;
    int i, j, k;
    int offset, x;

    func_0201bafc(&load);
    load.file = func_02006d98(data_ov020_0227ea5c, 4);
    load.layer = 8;
    load.unk8.mapOffset = self->unk28 * 64 + 8;
    load.tileOffset = 0xa040;
    load.extendedSlot = 7;
    load.paletteOffset = 0xa00;
    load.useExtendedPalette = 1;
    GraphicsLoad_Run(&load);
    func_02006d70(load.file);
    func_0201bafc(&load);
    load.file = func_02006d98(data_ov020_0227ebb8, 4);
    load.layer = 8;
    load.unk8.map = self->unk84;
    load.tileOffset = 0xb840;
    load.extendedSlot = 7;
    load.paletteOffset = 0xa00;
    load.useExtendedPalette = 1;
    GraphicsLoad_Run(&load);
    func_02006d70(load.file);
    for (i = 0, offset = 0, x = 4; i < 7; i++, offset += 4, x += 4) {
        if ((self->unk8 >> i) & 1) {
            for (j = 0; j < 4; j++) {
                for (k = 0; k < 4; k++) {
                    ((u16(*)[32])G2S_GetBG3ScrPtr())[self->unk28 + j][k + x] =
                            (k + offset + 0x2e1 + j * 24) | 0x5000;
                }
            }
        }
    }
}
