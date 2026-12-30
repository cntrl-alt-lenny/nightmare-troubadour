#include "../game/ov000_object.h"
#include "../game/ov011_shared.h"
#include "../game/object3d.h"
#include "../game/ov000_shared.h"

typedef struct {
    Ov000Object unk0;
    Ov000Object unkdc;
    Ov000Object unk1b8;
    Ov000Texture *unk294;
    u16 unk298;
    u16 unk29a;
    u32 unk29c_0 : 4;
    u32 unk29c_4 : 8;
    u32 unk29c_12 : 8;
    u32 unk29c_20 : 12;
} Entry;

extern int func_ov000_021bba2c(int id, Ov000Texture **out);
extern void func_ov000_021bb9b0(int id);
extern void func_ov000_021b9514(Ov000Object *model, int width, int height);
extern void func_ov000_021b7fc8(Ov000Object *model, Ov000Texture *texture);
/* Its definition names only the first parameter; r1 and r2 are set for it here. */
extern void func_ov000_021b95c4(Ov000Object *model, int x, int y);
extern void func_ov000_021b957c(Ov000Object *model, int x, int y, int width, int height);
extern void func_02038aa8(Model *model, int value);
extern void func_ov000_021b95e0(Ov000Object *model, u32 value);
/* Its definition names only the first parameter; r1 is set for it here. */
extern void func_ov000_021b9664(Ov000Object *model, int value);
extern void func_ov000_021b7f30(Ov000Object *model);

int func_ov011_02279770(Ov011_02262328 *record, int message)
{
    Entry *entry = (Entry *)record;
    Ov011_0227269c *list = &data_ov011_022894dc;
    Ov000Object *model = &entry->unk0;
    int x;
    int y;

    switch (message) {
    case 1:
        func_ov000_021bba2c(entry->unk298, &entry->unk294);
        break;
    case -1:
        if (entry->unk29a != 0) {
            func_ov000_021bb9b0(entry->unk29a);
        }
        entry->unk29a = entry->unk298;
        break;
    case -2:
        func_ov000_021b9608(model, 0);
        break;
    case 2:
        x = entry->unk29c_4 + list->unk69e4_16;
        y = entry->unk29c_12 + list->unk69e8_0;
        func_ov000_021b7fc8(model, entry->unk294);
        func_ov000_021b9514(model, 0x12000, 0x18000);
        func_ov000_021b95c4(model, x << 12, y << 12);
        func_ov000_021b952c(model, 0x69);
        func_ov000_021b957c(model, 0, 0, 0x20000, 0x20000);
        func_02038aa8(model->unk54, 0x7fff);
        func_ov000_021b9608(model, 1);
        func_ov000_021b95e0(model, 1);
        func_ov000_021b9664(model, 0x1f);
        break;
    case 5:
        x = entry->unk29c_4 + list->unk69e4_16;
        y = entry->unk29c_12 + list->unk69e8_0;
        func_ov000_021b95c4(model, x << 12, y << 12);
        func_ov000_021b9608(model, 1);
        func_ov000_021b95e0(model, 1);
        func_02038aa8(model->unk54, 0x7fff);
        return 1;
    case 10:
        func_ov000_021b7f30(model);
        if (entry->unk29a != 0) {
            func_ov000_021bb9b0(entry->unk29a);
        }
        return 1;
    default:
        return 1;
    }
    return 0;
}
