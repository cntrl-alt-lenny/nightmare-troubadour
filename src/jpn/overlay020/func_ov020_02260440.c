#include "../game/background_load.h"
#include "../game/ov020_dialog.h"

typedef struct DialogButtonStyle {
    const char *name;
    int unk4;
} DialogButtonStyle;

extern DialogButtonStyle data_ov020_0227b1a0[];
extern const char data_ov020_0227c698[];

extern int OS_SPrintf(char *dst, const char *format, ...);
extern void *func_02006c8c(const char *path, int mode);
extern void func_02006c64(void *arg0);

void func_ov020_02260440(Ov020DialogButton *button, int x, int y, int label, int tiles, int value) {
    char path[0x20];
    GraphicsLoadRequest load;

    button->active = 1;
    button->pressTicks = 0;
    button->highlight = 0;
    button->unk1c = value;
    button->pressTicks = 0;
    button->x = x;
    button->y = y;
    button->label = label;
    button->tiles = tiles;
    if (label == 14) {
        return;
    }
    OS_SPrintf(path, data_ov020_0227c698, data_ov020_0227b1a0[label].name);
    func_0201b900(&load);
    load.file = func_02006c8c(path, 4);
    load.layer = label >= 15 ? 7 : 8;
    load.map = -1;
    load.tileOffset = tiles;
    load.paletteOffset = -1;
    GraphicsLoad_Run(&load);
    func_02006c64(load.file);
}
