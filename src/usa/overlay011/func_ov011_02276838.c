#include "../game/ov000_object.h"
#include "../game/ov011_work.h"

extern void func_ov000_021b95e0(Ov000Object *self, u32 value);
extern void func_ov011_022769b4(int unk0, int unk1, int *a, int *b, int *c, int *d);
extern void func_ov011_02276a94(Ov011ObjectGroup *work, int a, int b, int c, int d, int unk5);

void func_ov011_02276838(Ov011ObjectGroup *work) {
    int a;
    int b;
    int c;
    int d;
    Ov000Object *entry = work->unk0;
    u32 i;

    for (i = 0; i < 4; i++, entry++) {
        func_ov000_021b95e0(entry, 1);
    }
    work->unk370_21 = 15;
    work->unk370_1 = 15;
    func_ov011_022769b4(-1, 0, &a, &b, &c, &d);
    func_ov011_02276a94((Ov011ObjectGroup *)work, a, b, c, d, 1);
    work->unk374 = a;
    work->unk378 = b;
    work->unk37c = c;
    work->unk380 = d;
}
