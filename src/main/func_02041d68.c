#include "game/library_objects.h"
typedef unsigned char u8;

extern FndList data_021b2790;

extern void func_02041d20(SndArcStrmPlayer *player);
extern int FS_CloseFile(void *arg);
extern void func_02041cac(void *list, struct SndArcStrmPlayer *target);
extern void func_02041e78(SndArcStrmPlayer *self);

void func_02041d68(SndArcStrmPlayer *player) {
    if (player->active == 0) {
        return;
    }
    func_02041d20(player);
    FS_CloseFile(player->file);
    func_02041cac(&data_021b2790, player);
    if (data_021b22d4 != 0) {
        func_02041cac(&data_021b22d4->unk4AC, player);
    }
    func_02041e78(player);
}
