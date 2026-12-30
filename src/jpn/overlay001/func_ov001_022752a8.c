#include "../game/ov000_object.h"
#include "../game/ov001_shared.h"
#include "../game/object3d.h"
#include "../game/ov000_shared.h"

extern int func_ov000_021bb930(int id, Ov000Texture **out);
extern void func_ov000_021bb8b4(int id);
extern void func_ov000_021b7ec8(Ov000Object *model, Ov000Texture *res);
/* The next four pass their arguments on to their callees. */
extern void func_ov000_021b9414(Ov000Object *model, int x, int y);
extern void func_ov000_021b94c4(Ov000Object *model, int x, int y);
extern void func_ov000_021b947c(Ov000Object *model, int x, int y, int z, int w);
extern void func_02038a68(Model *model, int value);

int func_ov001_022752a8(void *record, int step) {
    Ov001CardPicture *entry = record;
    int x;
    int y;

    switch (step) {
    case 1:
        func_ov000_021bb930(entry->unke0, (Ov000Texture **)&entry->unkdc);
        break;
    case 2:
        if (entry->unke2 != 0) {
            func_ov000_021bb8b4(entry->unke2);
        }
        entry->unke2 = entry->unke0;
        break;
    case 3:
        x = entry->unke5;
        y = entry->unke6;
        func_ov000_021b7ec8(&entry->unk0, (Ov000Texture *)((int *)entry->unkdc));
        func_ov000_021b9414(&entry->unk0, 0x12000, 0x18000);
        func_ov000_021b94c4(&entry->unk0, x << 12, y << 12);
        func_ov000_021b942c(&entry->unk0, 1);
        func_ov000_021b947c(&entry->unk0, 0, 0, 0x20000, 0x20000);
        if (entry->unke7_0) {
            func_02038a68(entry->unk0.unk54, 0x4210);
        } else {
            func_02038a68(entry->unk0.unk54, 0x7fff);
        }
        if (!entry->unke7_1) {
            func_ov000_021b9508(&entry->unk0, 0);
        }
        return 1;
    default:
        return 1;
    }
    return 0;
}
