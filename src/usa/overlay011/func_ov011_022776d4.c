#include "../game/ov000_object.h"
#include "../game/ov011_shared.h"
#include "../game/object3d.h"
#include "../game/ov000_shared.h"

extern void Touch_GetPoint(int *x, int *y);
struct G3dModel;
extern void func_02038988(struct G3dModel *model, int value);
extern void func_020389d0(Model *model, int value);
extern int func_ov000_021b9140(Ov000Object *obj);

void func_ov011_022776d4(void) {
    Ov011_0226d06c *work = &data_ov011_02283eac;
    Ov011Row *row = &work->unk0[(data_ov011_0228feac.unk9f0_16 + data_ov011_0228feac.unk9e4_1 - 1) & 3];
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
        func_02038988(model, 0x10);
        func_020389d0(model, 1);
        func_ov000_021b952c(obj, 10);
        func_ov000_021b9140(obj);
        func_02038988(model, 0x1f);
        func_020389d0(model, 0);
        func_ov000_021b952c(obj, 0x6c);
    }
    for (i = 0; i < 25; i++) {
        row->unk0[i].position = saved[i];
    }
}
