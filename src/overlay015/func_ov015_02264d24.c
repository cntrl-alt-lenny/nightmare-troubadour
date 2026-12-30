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
    GraphicsLoadRequest load;
    char unk24[16];
    u8 pad34[0x14];
} Unk0226b854;

extern u8 data_ov015_0226b854[];
extern const char data_ov015_02269f58[];

void func_ov015_02264d24(void) {
    Unk0226b854 *table;
    int i;

    MI_CpuClear32(table = (Unk0226b854 *)data_ov015_0226b854, sizeof(*table));
    func_0201bafc(&table->load);
    table->load.file = func_02006d98(data_ov015_02269f58, 4);
    table->load.layer = 4;
    table->load.tileOffset = -1;
    table->load.paletteOffset = -1;
    GraphicsLoad_Run(&table->load);
    table->load.tileOffset = 0x2100;
    for (i = 0; i < 16; i++) {
        table->unk24[i] = -1;
    }
}
