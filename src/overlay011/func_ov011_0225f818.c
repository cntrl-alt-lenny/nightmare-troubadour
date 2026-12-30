#include "game/ov000_object.h"
#include "game/ov011_work.h"

typedef struct {
    Ov000Object unk0[4];
    u32 unk370_0 : 1;
    u32 unk370_1 : 4;
    u32 unk370_5 : 4;
    u32 unk370_9 : 8;
    u32 unk370_17 : 4;
    u32 unk370_21 : 4;
    int unk374;
    int unk378;
    int unk37c;
    int unk380;
} Work;

extern void func_ov000_021bb68c(Ov000Object *self, u32 value);
extern void func_ov011_0225f994(int unk0, int unk1, int *a, int *b, int *c, int *d);
extern void func_ov011_0225fa74(Ov011ObjectGroup *work, int a, int b, int c, int d, int unk5);

void func_ov011_0225f818(Work *work) {
    int a;
    int b;
    int c;
    int d;
    Ov000Object *entry = work->unk0;
    u32 i;

    for (i = 0; i < 4; i++, entry++) {
        func_ov000_021bb68c(entry, 1);
    }
    work->unk370_21 = 15;
    work->unk370_1 = 15;
    func_ov011_0225f994(-1, 0, &a, &b, &c, &d);
    func_ov011_0225fa74((Ov011ObjectGroup *)work, a, b, c, d, 1);
    work->unk374 = a;
    work->unk378 = b;
    work->unk37c = c;
    work->unk380 = d;
}
