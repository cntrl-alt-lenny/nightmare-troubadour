typedef unsigned short u16;

typedef struct {
    void *file;
    char pad4[8];
    int tileOffset;
    u16 paletteOffset;
    u16 unk12;
    u16 layer : 4;
    u16 useExtendedPalette : 1;
    u16 unk14_5 : 11;
    char pad16[0x12];
} GraphicsLoadRequest;

extern const char data_ov020_0227e78c[];
extern void *func_02006d98(const char *path, int mode);
extern int func_0201bafc(void *dest);
extern int GraphicsLoad_Run(GraphicsLoadRequest *load);
extern void func_02006d70(void *arg0);

void func_ov020_0225a214(void) {
    GraphicsLoadRequest load;
    void *file = func_02006d98(data_ov020_0227e78c, 4);

    func_0201bafc(&load);
    load.layer = 9;
    load.file = file;
    load.tileOffset = 0x400;
    load.useExtendedPalette = 1;
    load.paletteOffset = 0x200;
    GraphicsLoad_Run(&load);
    func_02006d70(file);
}
