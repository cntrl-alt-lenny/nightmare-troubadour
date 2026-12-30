#include "game/memory_clear.h"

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
    int unk1C;
    int unk20;
} GraphicsLoadRequest;

extern int func_0201bafc(void *dest);
extern void *func_02006d98(const char *name, int align);
extern int GraphicsLoad_Run(GraphicsLoadRequest *load);

typedef struct {
    void *unk0;
    u8 pad4[0x38];
} Unk0226b988;

extern Unk0226b988 data_ov015_0226b988;
extern const char data_ov015_0226a044[];
extern void func_02006d70(void *arg0);

void func_ov015_022651fc(void *arg0) {
    GraphicsLoadRequest load;

    MI_CpuClear32(&data_ov015_0226b988, sizeof(data_ov015_0226b988));
    data_ov015_0226b988.unk0 = arg0;
    func_0201bafc(&load);
    load.file = func_02006d98(data_ov015_0226a044, 4);
    load.layer = 6;
    load.unk18_0 = 0;
    load.unk18_7 = 0;
    load.map = -1;
    load.tileOffset = -1;
    load.paletteOffset = 0x400;
    load.unk18_14 = 3;
    load.unk14_4 = 1;
    GraphicsLoad_Run(&load);
    func_02006d70(load.file);
}
