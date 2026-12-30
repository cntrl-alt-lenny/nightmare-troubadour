#include "../game/ov000_object.h"
#include "../game/ov000_shared.h"

typedef struct {
    int unk0[8];
} Offsets;

extern Offsets data_ov011_02282f08;
extern int data_ov011_02292504;

extern int func_ov000_021b917c(Ov000Object *obj);
extern u32 func_ov000_021b963c(Ov000Object *self);
extern void func_ov000_021b95a8(Ov000Object *self, int x, int y);

void func_ov011_02280eb4(Ov000Object *objs, int x, int y, int stepX, int stepY) {
    Offsets offsets = data_ov011_02282f08;
    int i;

    for (i = 0; i < sizeof(offsets.unk0) / sizeof(offsets.unk0[0]) / 2; i++) {
        Ov000Object *obj = &objs[i];
        int offsetX = (data_ov011_02292504 & 8) ? 0 : offsets.unk0[i * 2];
        int offsetY = (data_ov011_02292504 & 8) ? 0 : offsets.unk0[i * 2 + 1];

        func_ov000_021b9608(obj, 1);
        func_ov000_021b917c(obj);
        if (func_ov000_021b963c(obj) == 0) {
            func_ov000_021b95a8(obj, (x + offsetX + stepX * (i % 2)) << 12,
                                (y + offsetY + stepY * (i / 2)) << 12);
        }
    }
    data_ov011_02292504++;
    data_ov011_02292504 &= 0x1f;
}
