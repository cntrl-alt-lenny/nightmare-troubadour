typedef unsigned int u32;
typedef unsigned char u8;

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
    u32 unk18_0 : 14;
    u32 extendedSlot : 3;
    u32 unk18_17 : 15;
    int unk1c;
    int unk20;
    int unk24;
} GraphicsLoadRequest;

typedef struct {
    u8 pad0[0x28];
    int unk28;
    u8 pad2c[0x58];
    u8 unk84[3][0x40];
} Ov020Dialog;

extern int func_0201bafc(void *dest);
extern void *func_02006d98(const char *path, int mode);
extern int GraphicsLoad_Run(GraphicsLoadRequest *load);
extern void func_02006d70(void *arg0);
extern int G2S_GetBG3ScrPtr(void);
extern void MIi_CpuCopyFast(const void *src, void *dst, u32 size);
extern const char data_ov020_0227eb10[];
extern const char data_ov020_0227eb2c[];

void func_ov020_022608cc(Ov020Dialog *self, int lines) {
    int i;
    int top;
    int offset;
    u8 *line;
    GraphicsLoadRequest load;

    func_0201bafc(&load);
    load.file = func_02006d98(data_ov020_0227eb10, 4);
    load.map = self->unk84;
    offset = 0xc440;
    load.tileOffset = offset;
    load.layer = 8;
    load.extendedSlot = 7;
    load.paletteOffset = 0x600;
    load.useExtendedPalette = 1;
    GraphicsLoad_Run(&load);
    func_02006d70(load.file);
    func_0201bafc(&load);
    load.file = func_02006d98(data_ov020_0227eb2c, 4);
    load.layer = 9;
    load.tileOffset = 0x9f00;
    load.paletteOffset = -1;
    GraphicsLoad_Run(&load);
    func_02006d70(load.file);
    top = self->unk28 + 2;
    MIi_CpuCopyFast(self->unk84[0], (u8 *)G2S_GetBG3ScrPtr() + top * 0x40, 0x40);
    for (i = 0; i < lines; i++) {
        line = (u8 *)G2S_GetBG3ScrPtr() + (top + 1 + i) * 0x40;
        MIi_CpuCopyFast(self->unk84[1], line, 0x40);
    }
    line = (u8 *)G2S_GetBG3ScrPtr() + (top + 1 + i) * 0x40;
    MIi_CpuCopyFast(self->unk84[2], line, 0x40);
}
