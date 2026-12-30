#include "game/ov000_object.h"
#include "game/ov000_core.h"
#include "game/ov011_shared.h"

extern int func_ov000_021bb1ec(Ov000Object *obj);
extern void func_ov011_022606b4(void);

int func_ov011_0225fc48(void) {
    Ov011_0226d06c *work = &data_ov011_0226d06c;
    Ov000Button *buttons;
    Ov011Row *row = work->unk0;
    int j;
    u32 i;

    for (i = 0; i < 4; i++, row++) {
        Ov000Object *obj = row->unk0;

        for (j = 0; j < 25; j++, obj++) {
            func_ov000_021bb1ec(obj);
        }
    }
    if (work->unkc9e4_0) {
        func_ov011_022606b4();
    }
    func_ov000_021bb1ec(&work->unkc01c[0]);
    func_ov000_021bb1ec(&work->unkc01c[1]);
    func_ov000_021bb1ec(&work->unkc01c[2]);
    buttons = work->unkc2cc;
    Ov000_DrawButton(&buttons[0]);
    Ov000_DrawButton(&buttons[1]);
    for (i = 0; i < 3; i++) {
        func_ov000_021bb1ec(&work->unkc2f4[i]);
    }
    for (i = 0; i < 40; i++) {
        Ov011_02262328 *entry = &work->unk5630.unk0[i];

        func_ov000_021bb1ec(&entry->unk0);
        func_ov000_021bb1ec(&entry->unkdc);
        func_ov000_021bb1ec(&entry->unk1b8);
    }
    func_ov000_021bb1ec(&work->unk5630.unk6900);
    for (i = 0; i < 4; i++) {
        func_ov000_021bb1ec(&work->unkc58c[i]);
    }
    func_ov000_021bb1ec(&work->unkc8fc);
    return 1;
}
