typedef struct {
    char pad0[0x374];
    int unk374;
    int unk378;
    int unk37c;
    int unk380;
} Work;

extern char data_ov011_0226cc9c[];

extern void func_ov011_0225f994(int unk0, int unk1, int *a, int *b, int *c, int *d);
extern void func_ov011_0225fa74(Work *work, int a, int b, int c, int d, int unk5);

void func_ov011_0225f914(int value) {
    int a;
    int b;
    int c;
    int d;
    Work *work;

    work = (Work *)data_ov011_0226cc9c;
    func_ov011_0225f994(value, 0, &a, &b, &c, &d);
    func_ov011_0225fa74(work, a, b, c, d, 0);
    work->unk374 = a;
    work->unk378 = b;
    work->unk37c = c;
    work->unk380 = d;
}
