#include "game/ov000_object.h"
#include "game/ov011_shared.h"

extern void Touch_GetPoint(int *x, int *y);
struct G3dModel;
extern void func_0203aad4(struct G3dModel *model, int value);
extern void func_0203ab1c(void *obj, int value);
extern void func_ov000_021bb5d8(Ov000Object *obj, int value);
extern int func_ov000_021bb1ec(Ov000Object *obj);

void func_ov011_022606b4(void) {
    Ov011_0226d06c *work = &data_ov011_0226d06c;
    Ov011Row *row = &work->unk0[(data_ov011_0227906c.unk9f0_16 + data_ov011_0227906c.unk9e4_1 - 1) & 3];
    Ov000Object *obj = row->unk0;
    Vec3 saved[25];
    int x;
    int y;
    int i;
    void *model;

    Touch_GetPoint(&x, &y);
    for (i = 0; i < 25; i++) {
        saved[i] = row->unk0[i].position;
        row->unk0[i].position.x += (x - row->unk1588 - work->unkc9d8 + work->unkc9e4_5) << 12;
        row->unk0[i].position.y += (work->unkc9e8 + (y - row->unk1589 - work->unkc9dc)) << 12;
    }
    for (i = 0; i < 25; obj++, i++) {
        model = obj->unk54;
        func_0203aad4(model, 0x10);
        func_0203ab1c(model, 1);
        func_ov000_021bb5d8(obj, 10);
        func_ov000_021bb1ec(obj);
        func_0203aad4(model, 0x1f);
        func_0203ab1c(model, 0);
        func_ov000_021bb5d8(obj, 0x6c);
    }
    for (i = 0; i < 25; i++) {
        row->unk0[i].position = saved[i];
    }
}
