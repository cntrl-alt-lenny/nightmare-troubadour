#include "../game/ov000_object.h"
#include "../game/ov011_work.h"
#include "../game/ov000_shared.h"
#include "../game/ov011_shared.h"

extern int func_ov011_022762e4(Ov000Object *obj, int, int, int);
/* Its definition names only the first parameter; r1 and r2 are set for it here. */
extern void func_ov000_021b95a8(Ov000Object *obj, int x, int y);
extern void func_ov000_021b92c0(Ov000Object *obj, int x, int y);
extern void func_ov000_021b95e0(Ov000Object *obj, u32 value);

void func_ov011_02276a94(Ov011ObjectGroup *record, int x, int y, int width, int height, int arg5)
{
    Ov011_0226a278 *self = (Ov011_0226a278 *)record;
    Ov000Object *obj = self->unk0;
    int i;
    int base = 0x1a - (self->unk370_17 & 1) * 4;

    for (i = 0; i < sizeof(self->unk0) / sizeof(self->unk0[0]); i++, obj++, base++) {
        if (self->unk370_17 != self->unk370_21) {
            func_ov011_022762e4(obj, 0, base, 0);
        }
        if (arg5) {
            func_ov000_021b95a8(obj, (x + width * (i % 2)) << 12, (y + height * (i / 2)) << 12);
        } else {
            func_ov000_021b92c0(obj, (x + width * (i % 2)) << 12, (y + height * (i / 2)) << 12);
        }
        func_ov000_021b9608(obj, 1);
        func_ov000_021b95e0(obj, 1);
    }
    self->unk370_21 = self->unk370_17;
}
