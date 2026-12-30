#include "../game/ov000_object.h"
#include "../game/ov011_shared.h"
#include "../game/object3d.h"
#include "../game/ov000_shared.h"

typedef struct {
    Ov000Object unk0[25];
    int *unk157c;
    char pad1580[4];
    unsigned short unk1584;
    unsigned short unk1586;
} Obj;

extern int func_ov000_021bb930(int id, Ov000Texture **out);
extern void func_ov000_021b7ec8(Ov000Object *model, Ov000Texture *res);
extern void func_ov000_021bb8b4(int id);
extern void func_ov000_021b9414(Ov000Object *model, int x, int y);
extern void func_ov000_021b947c(Ov000Object *model, int x, int y, int z, int w);
extern void func_02038a68(Model *model, int value);

int func_ov011_02278d74(Ov011Row *record, int step)
{
    Obj *obj = (Obj *)record;
    Ov011_0226d06c *work = &data_ov011_02281ccc;

    switch (step) {
    case 1:
        func_ov000_021bb930(obj->unk1584, (Ov000Texture **)&obj->unk157c);
        break;
    case 2:
        func_ov000_021b7ec8(&obj->unk0[0], (Ov000Texture *)obj->unk157c);
        if (obj->unk1586 != 0) {
            func_ov000_021bb8b4(obj->unk1586);
        }
        func_ov000_021b9414(&obj->unk0[0], 0x12000, 0x18000);
        func_ov000_021b942c(&obj->unk0[0], work->unkc9e0);
        func_ov000_021b947c(&obj->unk0[0], 0, 0, 0x20000, 0x20000);
        func_ov000_021b9508(&obj->unk0[0], 1);
        func_02038a68(obj->unk0[0].unk54, 0x7fff);
        return 1;
    default:
        return 1;
    }
    return 0;
}
