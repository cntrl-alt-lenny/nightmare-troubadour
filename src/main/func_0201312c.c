#include "game/main_shared.h"
extern Main_02019a88 *func_02019a88(void);
extern void func_02019394(void);
extern unsigned int func_020189e0(void);
extern int func_ov000_021c402c(int row, int column);
extern void func_02013cec(Main_020192dc *a);
extern void func_020133b8(Main_020192dc *a);
extern int rand(void);
extern int func_02007d04(int id);
extern int func_02013984(int id);
extern int func_02013884(Main_020192dc *a);
extern void func_02013680(void);
extern void func_02013420(void);
extern int func_02019af8(void);
extern int func_0201893c(int a);
extern int func_02013e34(void);
extern int func_02018910(void);
extern void func_02013570(void);
extern void func_02013484(void);

Main_020192dc *func_0201312c(void) {
    Main_020192dc copy;
    Main_02019a88 *work = func_02019a88();
    Main_020192dc *a = &work->unk3c0;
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
