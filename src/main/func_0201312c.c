typedef struct {
    int unk0;
    int unk4;
    unsigned int unk8_0 : 4;
    unsigned int unk8_4 : 28;
    int unkc;
    unsigned int unk10_0 : 8;
    unsigned int unk10_8 : 16;
    unsigned int unk10_24 : 8;
    int unk14;
    unsigned int unk18_0 : 1;
    unsigned int unk18_1 : 1;
    unsigned int unk18_2 : 5;
    unsigned int unk18_7 : 5;
    unsigned int unk18_12 : 20;
} UnkStruct_020138e4;

typedef struct {
    char pad0[0x3c0];
    UnkStruct_020138e4 unk3c0;
    char pad3dc[0x494 - 0x3dc];
    unsigned int unk494_0 : 9;
    unsigned int unk494_9 : 1;
    unsigned int unk494_10 : 1;
    unsigned int unk494_11 : 1;
    unsigned int unk494_12 : 1;
    unsigned int unk494_13 : 19;
    char pad498[0x4ac - 0x498];
    int unk4ac;
} UnkStruct_02019a88;

extern UnkStruct_02019a88 *func_02019a88(void);
extern void func_02019394(void);
extern unsigned int func_020189e0(void);
extern int func_ov000_021c402c(int row, int column);
extern void func_02013cec(UnkStruct_020138e4 *a);
extern void func_020133b8(UnkStruct_020138e4 *a);
extern int rand(void);
extern int func_02007d04(int id);
extern int func_02013984(int id);
extern int func_02013884(UnkStruct_020138e4 *a);
extern void func_02013680(void);
extern void func_02013420(void);
extern int func_02019af8(void);
extern int func_0201893c(int a);
extern int func_02013e34(void);
extern int func_02018910(void);
extern void func_02013570(void);
extern void func_02013484(void);

UnkStruct_020138e4 *func_0201312c(void) {
    UnkStruct_020138e4 copy;
    UnkStruct_02019a88 *work = func_02019a88();
    UnkStruct_020138e4 *a = &work->unk3c0;
    int id;

    func_02019394();
    if (work->unk4ac == 1) {
        unsigned int kind = func_020189e0();

        if (a->unkc & 0x1000) {
            if (kind == 0) {
                a->unk0 = func_ov000_021c402c(a->unk10_0, 0x14);
            }
        } else {
            a->unk8_0 = 11;
            func_02013cec(a);
            id = a->unk10_0;
            if (a->unkc == 0) {
                func_020133b8(a);
            } else if (a->unkc & 0x4000) {
                a->unk0 = func_ov000_021c402c(id, 0x15);
            } else if (a->unkc & 0x8000) {
                if (rand() * 100 / 32768 < 50 && func_02007d04(id) != 0) {
                    a->unk0 = func_ov000_021c402c(id, 0x19);
                } else if (func_02013984(id) != 0) {
                    a->unk0 = func_ov000_021c402c(id, 0x16);
                } else {
                    func_020133b8(a);
                }
            }
        }
        a->unk4 = 0;
        work->unk4ac = 0;
        a->unkc = 0;
    } else {
        if (a->unkc == 0 && a->unk10_8 == 0) {
            func_02013cec(a);
        } else if (work->unk494_9 || work->unk494_10 || work->unk494_12) {
            if (func_02013884(&copy) != 0) {
                func_02013cec(a);
            } else {
                func_02013680();
            }
            work->unk494_10 = 0;
            work->unk494_9 = 0;
            work->unk494_12 = 0;
        }
        a->unk18_1 = 0;
        if (a->unk10_8 != 0) {
            func_02013420();
            a->unkc = 0;
            a->unk10_8 = 0;
            a->unk18_1 = 1;
        } else {
            id = func_02019af8();
            if (a->unkc & 0x3000) {
                id = a->unk10_0;
            }
            if (func_0201893c(id) != 0 || (a->unkc & 0x13000)) {
                func_02013680();
            } else if (a->unkc & 0x40000) {
                func_02013e34();
            } else if (func_02018910() != 0) {
                func_02013570();
            } else {
                func_02013484();
            }
        }
        a->unk8_0 = 0;
        a->unk18_0 = 0;
    }
    return a;
}
