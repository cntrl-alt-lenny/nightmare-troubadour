#include "../game/ov011_work.h"

extern char data_ov011_022818fc[];

extern void func_ov011_022747d4(int unk0, int unk1, int *a, int *b, int *c, int *d);
extern void func_ov011_022748b4(Ov011ObjectGroup *work, int a, int b, int c, int d, int unk5);

void func_ov011_02274754(int value) {
    int a;
    int b;
    int c;
    int d;
    Ov011ObjectGroup *work;

    work = (Ov011ObjectGroup *)data_ov011_022818fc;
    func_ov011_022747d4(value, 0, &a, &b, &c, &d);
    func_ov011_022748b4(work, a, b, c, d, 0);
    work->unk374 = a;
    work->unk378 = b;
    work->unk37c = c;
    work->unk380 = d;
}
