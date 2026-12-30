#include "../game/ov000_object.h"
#include "../game/ov000_core.h"
#include "../game/ov011_shared.h"

extern int func_ov000_021b9040(Ov000Object *obj);
extern void func_ov011_022754f4(void);

int func_ov011_02274a88(void) {
    Ov011_0226d06c *work = &data_ov011_02281ccc;
    Ov000Button *buttons;
    Ov011Row *row = work->unk0;
    int j;
    u32 i;

    for (i = 0; i < 4; i++, row++) {
        Ov000Object *obj = row->unk0;

        for (j = 0; j < 25; j++, obj++) {
            func_ov000_021b9040(obj);
        }
    }
    if (work->unkc9e4_0) {
        func_ov011_022754f4();
    }
    func_ov000_021b9040(&work->unkc01c[0]);
    func_ov000_021b9040(&work->unkc01c[1]);
    func_ov000_021b9040(&work->unkc01c[2]);
    buttons = work->unkc2cc;
    Ov000_DrawButton(&buttons[0]);
    Ov000_DrawButton(&buttons[1]);
    for (i = 0; i < 3; i++) {
        func_ov000_021b9040(&work->unkc2f4[i]);
    }
    for (i = 0; i < 40; i++) {
        Ov011_02262328 *entry = &work->unk5630.unk0[i];

        func_ov000_021b9040(&entry->unk0);
        func_ov000_021b9040(&entry->unkdc);
        func_ov000_021b9040(&entry->unk1b8);
    }
    func_ov000_021b9040(&work->unk5630.unk6900);
    for (i = 0; i < 4; i++) {
        func_ov000_021b9040(&work->unkc58c[i]);
    }
    func_ov000_021b9040(&work->unkc8fc);
    return 1;
}
