#include "game/ov000_object.h"

typedef struct {
    int unk0[8];
} Offsets;

extern Offsets data_ov011_0226c0bc;
extern int data_ov011_0227b6c4;

extern void func_ov000_021bb6b4(Ov000Object *obj, unsigned int value);
extern int func_ov000_021bb228(Ov000Object *obj);
extern u32 func_ov000_021bb6e8(Ov000Object *self);
extern void func_ov000_021bb654(Ov000Object *self, int x, int y);

void func_ov011_0226a060(Ov000Object *objs, int x, int y, int stepX, int stepY) {
    Offsets offsets = data_ov011_0226c0bc;
    int i;

    for (i = 0; i < sizeof(offsets.unk0) / sizeof(offsets.unk0[0]) / 2; i++) {
        Ov000Object *obj = &objs[i];
        int offsetX = (data_ov011_0227b6c4 & 8) ? 0 : offsets.unk0[i * 2];
        int offsetY = (data_ov011_0227b6c4 & 8) ? 0 : offsets.unk0[i * 2 + 1];

        func_ov000_021bb6b4(obj, 1);
        func_ov000_021bb228(obj);
        if (func_ov000_021bb6e8(obj) == 0) {
            func_ov000_021bb654(obj, (x + offsetX + stepX * (i % 2)) << 12,
                                (y + offsetY + stepY * (i / 2)) << 12);
        }
    }
    data_ov011_0227b6c4++;
    data_ov011_0227b6c4 &= 0x1f;
}
