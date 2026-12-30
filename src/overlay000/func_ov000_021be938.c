typedef unsigned char u8;
typedef unsigned int u32;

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
    u32 unk18_0 : 7;
    u32 unk18_7 : 7;
    u32 unk18_14 : 3;
    u32 unk18_17 : 15;
    int unk1c;
    int unk20;
} GraphicsLoadRequest;

typedef struct {
    void *unk0;
    void *unk4;
    u8 pad8[0x14];
    u32 unk1c_0 : 21;
    u32 unk1c_21 : 1;
    u32 unk1c_22 : 10;
} Background;

extern Background data_ov000_0225cf3c;

extern int func_0201bafc(GraphicsLoadRequest *load);
extern int GraphicsLoad_Run(GraphicsLoadRequest *load);
extern void func_02006d70(void *arg0);

void func_ov000_021be938(void) {
    Background *background = &data_ov000_0225cf3c;
    GraphicsLoadRequest load;

    if (background->unk0) {
        func_0201bafc(&load);
        load.file = background->unk0;
        load.layer = 5;
        load.unk18_0 = 0;
        load.unk18_7 = 0;
        load.map = -1;
        load.tileOffset = -1;
        load.paletteOffset = 0;
        load.unk14_4 = 1;
        load.unk18_14 = 2;
        GraphicsLoad_Run(&load);
        func_02006d70(load.file);
        background->unk0 = 0;
    }
    if (background->unk1c_21 && background->unk4) {
        func_0201bafc(&load);
        load.file = background->unk4;
        load.layer = 6;
        load.unk18_0 = 0;
        load.unk18_7 = 0;
        load.map = -1;
        load.tileOffset = -1;
        load.paletteOffset = 0x200;
        load.unk14_4 = 1;
        load.unk18_14 = 3;
        GraphicsLoad_Run(&load);
        background->unk1c_21 = 0;
    }
}
