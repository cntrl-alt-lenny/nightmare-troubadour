#include "../game/ov000_object.h"
#include "../game/ov011_shared.h"

typedef struct {
    u8 unk0;
    u8 unk1;
} Offset;

extern Offset data_ov011_022807c8[];
extern void func_ov000_021b94a8(Ov000Object *self, int x, int y);

void func_ov011_02278ad4(Ov011Row *obj, int all)
{
    Ov000Object *part = obj->unk0;
    int i;
    int x = obj->unk1588 + data_ov011_0228dccc.unk9d8;
    int y = obj->unk1589 + data_ov011_0228dccc.unk9dc;
    Offset *offset = data_ov011_022807c8;

    for (i = 0; i < 25; i++, offset++, part++) {
        if (all == 0 || i != 0) {
            func_ov000_021b94a8(part,(x + offset->unk0) << 12,
                                (y + offset->unk1) << 12);
        }
    }
}
