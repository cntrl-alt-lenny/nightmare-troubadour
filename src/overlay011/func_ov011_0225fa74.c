#include "game/ov000_object.h"
#include "game/ov011_work.h"
#include "game/ov000_shared.h"
#include "game/ov011_shared.h"

extern int func_ov011_0225f2c4(Ov000Object *obj, int, int, int);
/* Its definition names only the first parameter; r1 and r2 are set for it here. */
extern void func_ov000_021bb654(Ov000Object *obj, int x, int y);
extern void func_ov000_021bb36c(Ov000Object *obj, int x, int y);
extern void func_ov000_021bb68c(Ov000Object *obj, u32 value);

void func_ov011_0225fa74(Ov011ObjectGroup *record, int x, int y, int width, int height, int arg5)
{
    Ov011_0226a278 *self = (Ov011_0226a278 *)record;
    Ov000Object *obj = self->unk0;
    int i;
    int base = 0x1a - (self->unk370_17 & 1) * 4;

    for (i = 0; i < sizeof(self->unk0) / sizeof(self->unk0[0]); i++, obj++, base++) {
        if (self->unk370_17 != self->unk370_21) {
            func_ov011_0225f2c4(obj, 0, base, 0);
        }
        if (arg5) {
            func_ov000_021bb654(obj, (x + width * (i % 2)) << 12, (y + height * (i / 2)) << 12);
        } else {
            func_ov000_021bb36c(obj, (x + width * (i % 2)) << 12, (y + height * (i / 2)) << 12);
        }
        func_ov000_021bb6b4(obj, 1);
        func_ov000_021bb68c(obj, 1);
    }
    self->unk370_21 = self->unk370_17;
}
