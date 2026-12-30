#include "../game/ov000_object.h"
#include "../game/ov011_work.h"

typedef struct {
    int unk0[8];
} Offsets;

extern Offsets data_ov011_022808b8;
extern int data_ov011_02280f40;

extern int func_ov000_021b907c(Ov000Object *obj);
extern u32 func_ov000_021b953c(Ov000Object *self);
extern void func_ov000_021b94a8(Ov000Object *self, int x, int y);

void func_ov011_02274510(Ov011ObjectGroup *group) {
    Offsets offsets = data_ov011_022808b8;
    int x = group->unk374;
    int y = group->unk378;
    int stepX = group->unk37c;
    int stepY = group->unk380;
    int i;

    for (i = 0; i < sizeof(group->unk0) / sizeof(group->unk0[0]); i++) {
        Ov000Object *obj = &group->unk0[i];
        int offsetX = (data_ov011_02280f40 & 8) ? 0 : offsets.unk0[i * 2];
        int offsetY = (data_ov011_02280f40 & 8) ? 0 : offsets.unk0[i * 2 + 1];

        func_ov000_021b907c(obj);
        if (func_ov000_021b953c(obj) == 0) {
            func_ov000_021b94a8(obj, (x + offsetX + stepX * (i % 2)) << 12,
                                (y + offsetY + stepY * (i / 2)) << 12);
        }
    }
    data_ov011_02280f40++;
    data_ov011_02280f40 &= 0x1f;
}
