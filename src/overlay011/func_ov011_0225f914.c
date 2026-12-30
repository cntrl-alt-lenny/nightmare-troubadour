#include "game/ov011_work.h"

extern char data_ov011_0226cc9c[];

extern void func_ov011_0225f994(int unk0, int unk1, int *a, int *b, int *c, int *d);
extern void func_ov011_0225fa74(Ov011ObjectGroup *work, int a, int b, int c, int d, int unk5);

void func_ov011_0225f914(int value) {
    int a;
    int b;
    int c;
    int d;
    Ov011ObjectGroup *work;

    work = (Ov011ObjectGroup *)data_ov011_0226cc9c;
    func_ov011_0225f994(value, 0, &a, &b, &c, &d);
    func_ov011_0225fa74(work, a, b, c, d, 0);
    work->unk374 = a;
    work->unk378 = b;
    work->unk37c = c;
    work->unk380 = d;
}
