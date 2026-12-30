#include "../game/background_load.h"

typedef struct {
    void *file;
    unsigned int layer : 4;
} Struct_0226c500;

extern Struct_0226c500 data_ov015_02283310[];
extern void func_02006c94(void *arg0);

void func_ov015_0228024c(void) {
    Struct_0226c500 *entry = data_ov015_02283310;
    unsigned int i;
    int paletteOffset;

    for (i = 0, paletteOffset = 0x200; i < 2; i++, entry++, paletteOffset += 0x200) {
        if (entry->file != 0) {
            GraphicsLoadRequest load;

            func_0201b948(&load);
            load.file = entry->file;
            load.layer = entry->layer;
            load.x = 0;
            load.y = 0;
            load.map = -1;
            load.tileOffset = -1;
            load.paletteOffset = paletteOffset;
            load.useExtendedPalette = 1;
            load.extendedSlot = i + 2;
            GraphicsLoad_Run(&load);
            func_02006c94(load.file);
            entry->file = 0;
        }
    }
}
