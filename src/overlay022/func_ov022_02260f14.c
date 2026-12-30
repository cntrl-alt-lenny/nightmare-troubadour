#include <runtime/string.h>
#include "game/ov022_shared.h"
#include "game/save.h"
#include "game/shared_scene.h"

typedef struct {
    char pad0[0x14];
    u16 unk14;
} Unk02094e60;

extern Unk02094e60 data_02094e60;
extern char data_02094d0a[];
extern char data_02094d22[];
extern char data_02097575[];

extern int func_ov022_02261044(int index, Ov022_02267e44Part9C *row);
extern int func_020275d8(int id);
extern void func_02019f5c(int index);

void func_ov022_02260f14(int index) {
    Ov022_02267e44Part9C row;
    Ov022_02267e44 *scene = &data_ov022_02267e44;

    func_ov022_02261044(index, &row);
    if (row.unk0 >= 0xfa0) {
        if (func_020275d8(row.unk0) < 3) {
            data_02094e60.unk14 = row.unk0;
            gSharedState.newCards = 3 - func_020275d8(row.unk0);
            scene->unk40 = 8;
        } else {
            Sound_PlayEffect(0x46, -1, 0, 1);
            return;
        }
    } else {
        gSharedState.nameLanguages[0] = row.unk4;
        gSharedState.nameLanguages[1] = gSave.unk5cc_3;
        strcpy(data_02094d0a, row.unk6);
        strcpy(data_02094d22, data_02097575);
        func_02019f5c(index);
        scene->unk6c = index;
        scene->unk9c[scene->unk6c % 4].unk0 = 3;
        scene->unk58 = 0;
        scene->unk60 = 0;
        scene->unk5c = 0;
        scene->unk48 = 2;
    }
    Sound_PlayEffect(0x3a, -1, 0, 1);
}
