typedef unsigned char u8;
typedef unsigned int u32;

typedef struct {
    u8 pad0[0xd0];
    u32 unkD0 : 8;
    u32 unkD1 : 8;
    u32 unkD2_0 : 1;
    u32 unkD2_1 : 1;
    u32 unkD2_2 : 1;
    u32 unkD2_3 : 1;
    u8 padD4[8];
} UnkStruct;

typedef struct {
    UnkStruct unk0[4];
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

extern void func_ov000_021bb68c(UnkStruct *self, u32 value);
extern void func_ov011_0225f994(int unk0, int unk1, int *a, int *b, int *c, int *d);
extern void func_ov011_0225fa74(Work *work, int a, int b, int c, int d, int unk5);

void func_ov011_0225f818(Work *work) {
    int a;
    int b;
    int c;
    int d;
    UnkStruct *entry = work->unk0;
    u32 i;

    for (i = 0; i < 4; i++, entry++) {
        func_ov000_021bb68c(entry, 1);
    }
    work->unk370_21 = 15;
    work->unk370_1 = 15;
    func_ov011_0225f994(-1, 0, &a, &b, &c, &d);
    func_ov011_0225fa74(work, a, b, c, d, 1);
    work->unk374 = a;
    work->unk378 = b;
    work->unk37c = c;
    work->unk380 = d;
}
