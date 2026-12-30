#include "game/graphics_file.h"
#include "game/background_load.h"
#include <nitro/mi.h>
#include "game/card_text.h"

extern const char *data_02063330[];
extern const char data_02069d1c[];
extern int OS_SPrintf(char *dst, const char *format, ...);
extern void *func_02006d98(const char *name, int align);
extern void func_02006d70(void *arg0);

void func_02028594(int attribute) {
    char path[32];
    GraphicsLoadRequest load;

    if (gCardText.unk18 == attribute) {
        return;
    }
    gCardText.unk18 = attribute;
    if (attribute != 0) {
        OS_SPrintf(path, data_02069d1c, data_02063330[attribute - 1]);
        func_0201bafc(&load);
        load.file = func_02006d98(path, 4);
        load.layer = gCardText.unk60;
        load.map = -1;
        load.tileOffset = 0x18e0;
        load.paletteOffset = 0x160;
        GraphicsLoad_Run(&load);
        func_02006d70(load.file);
        return;
    }
    MI_CpuClearFast((char *)Layer_GetTiles(gCardText.unk60) + 0x18e0, 0x80);
}
