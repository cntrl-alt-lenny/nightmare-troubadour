#include "game/ov000_object.h"
#include "game/ov011_shared.h"

typedef struct {
    Ov000Object unk0[25];
    int *unk157c;
    char pad1580[4];
    unsigned short unk1584;
    unsigned short unk1586;
} Obj;

extern Ov011_0226d06c data_ov011_0226d06c;
extern int func_ov000_021bdad8(int id, Ov000Texture **out);
extern void func_ov000_021ba074(Ov000Object *model, Ov000Texture *res);
extern void func_ov000_021bda5c(int id);
/* The sources of the next three declare no parameters, but the registers
   are set here and handed on. */
extern void func_ov000_021bb5c0(Ov000Object *model, int x, int y);
extern void func_ov000_021bb5d8(Ov000Object *model, int value);
extern void func_ov000_021bb6b4(Ov000Object *model, int value);
extern void func_ov000_021bb628(Ov000Object *model, int x, int y, int z, int w);
extern void func_0203abf4(void *obj, int value);

int func_ov011_02263f34(Ov011Row *record, int step)
{
    Obj *obj = (Obj *)record;
    Ov011_0226d06c *work = &data_ov011_0226d06c;

    switch (step) {
    case 1:
        func_ov000_021bdad8(obj->unk1584, (Ov000Texture **)&obj->unk157c);
        break;
    case 2:
        func_ov000_021ba074(&obj->unk0[0], (Ov000Texture *)obj->unk157c);
        if (obj->unk1586 != 0) {
            func_ov000_021bda5c(obj->unk1586);
        }
        func_ov000_021bb5c0(&obj->unk0[0], 0x12000, 0x18000);
        func_ov000_021bb5d8(&obj->unk0[0], work->unkc9e0);
        func_ov000_021bb628(&obj->unk0[0], 0, 0, 0x20000, 0x20000);
        func_ov000_021bb6b4(&obj->unk0[0], 1);
        func_0203abf4(obj->unk0[0].unk54, 0x7fff);
        return 1;
    default:
        return 1;
    }
    return 0;
}
