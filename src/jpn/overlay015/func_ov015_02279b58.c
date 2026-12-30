#include "../game/background_load.h"
#include <nitro/mi.h>
#include "../game/ov015_shared.h"

typedef unsigned char u8;
extern void *func_02006c8c(const char *name, int align);

extern const char data_ov015_0227ebb8[];

void func_ov015_02279b58(void) {
    /* A record symbol changes the loads of the table address here. */
    Ov015_0226b854 *table;
    int i;

    MI_CpuClear32(table = Ov015_GetTextTable(), sizeof(*table));
    func_0201b900(&table->load);
    table->load.file = func_02006c8c(data_ov015_0227ebb8, 4);
    table->load.layer = 4;
    table->load.tileOffset = -1;
    table->load.paletteOffset = -1;
    GraphicsLoad_Run(&table->load);
    table->load.tileOffset = 0x2100;
    for (i = 0; i < 16; i++) {
        table->unk24[i] = -1;
    }
}
