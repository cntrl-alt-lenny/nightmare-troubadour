typedef unsigned short u16;

typedef struct {
    void *file;
    char pad4[8];
    int tileOffset;
    short paletteOffset;
    char pad12[2];
    u16 layer : 4;
    u16 unk14_4 : 12;
    char pad16[0x12];
} GraphicsLoadRequest;

typedef struct {
    u16 unk0;
} Unk_022834ac;

extern Unk_022834ac data_ov020_022834ac;
extern const char data_ov020_0227eed4[];
extern const char data_ov020_0227eef0[];
extern int func_0201bafc(void *dest);
extern int func_ov020_0226ac50(unsigned short *active);
extern void *func_02006d98(const char *path, int mode);
extern int GraphicsLoad_Run(GraphicsLoadRequest *load);
extern void func_02006d70(void *arg0);

void func_ov020_022679d0(void) {
    GraphicsLoadRequest load;
    void *file;

    func_0201bafc(&load);
    if (func_ov020_0226ac50(&data_ov020_022834ac.unk0) != 0) {
        file = func_02006d98(data_ov020_0227eed4, 4);
        load.paletteOffset = -1;
    } else {
        file = func_02006d98(data_ov020_0227eef0, 4);
        load.paletteOffset = 0x60;
    }
    load.file = file;
    load.layer = 9;
    load.tileOffset = 0x8f00;
    GraphicsLoad_Run(&load);
    func_02006d70(file);
}
