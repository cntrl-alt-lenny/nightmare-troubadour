#include "../game/graphics_file.h"
#include "../game/background_load.h"
#include <nitro/mi.h>
#include "../game/card_text.h"

extern const char *data_020625ec[];
extern const char data_02069094[];
extern int OS_SPrintf(char *dst, const char *format, ...);
extern void *func_02006c8c(const char *name, int align);
extern void func_02006c64(void *arg0);

void func_02028498(int icon) {
    GraphicsLoadRequest load;
    char path[32];

    if (gCardText.unk1c == icon + 22) {
        return;
    }
    gCardText.unk1c = icon + 22;
    if (icon != 0) {
        OS_SPrintf(path, data_02069094, data_020625ec[icon - 1]);
        func_0201b900(&load);
        load.file = func_02006c8c(path, 4);
        load.layer = gCardText.unk60;
        load.map = -1;
        load.tileOffset = 0x1960;
        load.paletteOffset = 0x180;
        GraphicsLoad_Run(&load);
        func_02006c64(load.file);
        return;
    }
    MI_CpuClearFast((char *)Layer_GetTiles(gCardText.unk60) + 0x1960, 0x80);
}
