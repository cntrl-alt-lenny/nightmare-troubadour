#include "../game/ov020_status.h"
#include "../game/background_load.h"
#include "../game/ov020_duel_info.h"

extern const char data_ov020_0227d0f0[];
extern const char data_ov020_0227d10c[];
extern int OS_SPrintf(char *dst, const char *format, ...);
extern void *func_02006cbc(const char *path, int mode);
extern void func_02006c94(void *arg0);

void func_ov020_0226c13c(Ov020DuelStatus *panel, int player) {
    if (panel->visible == 0) {
        return;
    }
    if (panel->turnPlayer < 0) {
        return;
    }
    {
        char path[32];
        GraphicsLoadRequest load;
        void *file;

        OS_SPrintf(path, data_ov020_0227d0f0, player == (gOv020_DuelInfo.localPlayer ^ 1));
        file = func_02006cbc(path, 4);
        func_0201b948(&load);
        load.file = file;
        load.layer = 4;
        load.tileOffset = 0x2a80;
        load.paletteOffset = -1;
        GraphicsLoad_Run(&load);
        func_02006c94(file);
    }
    {
        char path[32];
        GraphicsLoadRequest load;
        void *file;

        OS_SPrintf(path, data_ov020_0227d10c, player == (gOv020_DuelInfo.localPlayer ^ 1));
        file = func_02006cbc(path, 4);
        func_0201b948(&load);
        load.file = file;
        load.layer = 4;
        load.tileOffset = 0x3080;
        load.paletteOffset = -1;
        GraphicsLoad_Run(&load);
        func_02006c94(file);
    }
}
