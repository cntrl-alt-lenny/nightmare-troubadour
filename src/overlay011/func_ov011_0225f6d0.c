#include "game/ov000_object.h"

typedef struct {
    Ov000Object unk0[4];
    char pad370[4];
    int unk374;
    int unk378;
    int unk37c;
    int unk380;
} ObjGroup;

typedef struct {
    int unk0[8];
} Offsets;

extern Offsets data_ov011_0226bc58;
extern int data_ov011_0226c2e0;

extern int func_ov000_021bb228(Ov000Object *obj);
extern u32 func_ov000_021bb6e8(Ov000Object *self);
extern void func_ov000_021bb654(Ov000Object *self, int x, int y);

void func_ov011_0225f6d0(ObjGroup *group) {
    Offsets offsets = data_ov011_0226bc58;
    int x = group->unk374;
    int y = group->unk378;
    int stepX = group->unk37c;
    int stepY = group->unk380;
    int i;

    for (i = 0; i < sizeof(group->unk0) / sizeof(group->unk0[0]); i++) {
        Ov000Object *obj = &group->unk0[i];
        int offsetX = (data_ov011_0226c2e0 & 8) ? 0 : offsets.unk0[i * 2];
        int offsetY = (data_ov011_0226c2e0 & 8) ? 0 : offsets.unk0[i * 2 + 1];

        func_ov000_021bb228(obj);
        if (func_ov000_021bb6e8(obj) == 0) {
            func_ov000_021bb654(obj, (x + offsetX + stepX * (i % 2)) << 12,
                                (y + offsetY + stepY * (i / 2)) << 12);
        }
    }
    data_ov011_0226c2e0++;
    data_ov011_0226c2e0 &= 0x1f;
}
