#include "game/background_load.h"
#include "game/ov020_duel_info.h"
#include "game/save.h"
#include "game/shared_scene.h"

typedef struct {
    int unk0;
    int unk4;
    char pad8[0x1c];
    int unk24[2];
    int unk2c[2];
} Ov020DuelStatus;

extern const char *data_ov020_0227f2a8[];
extern const char data_ov020_0227f4e0[];
extern const char data_ov020_0227f4fc[];
extern const char data_ov020_0227f51c[];
extern const char data_ov020_0227f538[];
extern int OS_SPrintf(char *dst, const char *format, ...);
extern int func_020070d0(const char *path);
extern void *func_02006d98(const char *path, int mode);
extern void func_02006d70(void *arg0);

void func_ov020_0226e5d8(Ov020DuelStatus *status, int player, int face) {
    char path[0x20];
    GraphicsLoadRequest load;
    void *file;

    status->unk2c[player] = face;
    if (status->unk4 == 0) {
        return;
    }
    if (status->unk24[player] == 0) {
        if (player == (gOv020_DuelInfo.localPlayer ^ 1)) {
            OS_SPrintf(path, data_ov020_0227f4e0, 0x63, gSharedState.unkb90[1] + 1,
                       data_ov020_0227f2a8[face]);
        } else {
            OS_SPrintf(path, data_ov020_0227f4fc, 0, gSave.nameLanguage + 1,
                       data_ov020_0227f2a8[face]);
        }
    } else {
        OS_SPrintf(path, data_ov020_0227f51c, status->unk24[player], data_ov020_0227f2a8[face]);
        if (!func_020070d0(path)) {
            OS_SPrintf(path, data_ov020_0227f538);
        }
    }
    file = func_02006d98(path, 4);
    func_0201bafc(&load);
    load.file = file;
    load.layer = 4;
    load.tileOffset = (player == gOv020_DuelInfo.localPlayer) ? 0x400 : 0x1400;
    load.paletteOffset = -1;
    GraphicsLoad_Run(&load);
    func_02006d70(file);
}
