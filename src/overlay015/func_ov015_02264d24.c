#include "game/background_load.h"
#include "game/memory_clear.h"

typedef unsigned char u8;
extern void *func_02006d98(const char *name, int align);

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
