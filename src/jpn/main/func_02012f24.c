#include "../game/main_shared.h"
extern Main_02019a88 *func_02019880(void);
extern void func_0201918c(void);
extern unsigned int func_020187d8(void);
extern int func_ov000_021c1e04(int row, int column);
extern void func_02013ae4(Main_020192dc *a);
extern void func_020131b0(Main_020192dc *a);
extern int rand(void);
extern int func_02007bf8(int id);
extern int func_0201377c(int id);
extern int func_0201367c(Main_020192dc *a);
extern void func_02013478(void);
extern void func_02013218(void);
extern int func_020198f0(void);
extern int func_02018734(int a);
extern int func_02013c2c(void);
extern int func_02018708(void);
extern void func_02013368(void);
extern void func_0201327c(void);

Main_020192dc *func_02012f24(void) {
    Main_020192dc copy;
    Main_02019a88 *work = func_02019880();
    Main_020192dc *a = &work->unk3c0;
    int id;

    func_0201918c();
    if (work->unk4ac == 1) {
        unsigned int kind = func_020187d8();

        if (a->unkc & 0x1000) {
            if (kind == 0) {
                a->unk0 = func_ov000_021c1e04(a->unk10_0, 0x14);
            }
        } else {
            a->unk8_0 = 11;
            func_02013ae4(a);
            id = a->unk10_0;
            if (a->unkc == 0) {
                func_020131b0(a);
            } else if (a->unkc & 0x4000) {
                a->unk0 = func_ov000_021c1e04(id, 0x15);
            } else if (a->unkc & 0x8000) {
                if (rand() * 100 / 32768 < 50 && func_02007bf8(id) != 0) {
                    a->unk0 = func_ov000_021c1e04(id, 0x19);
                } else if (func_0201377c(id) != 0) {
                    a->unk0 = func_ov000_021c1e04(id, 0x16);
                } else {
                    func_020131b0(a);
                }
            }
        }
        a->unk4 = 0;
        work->unk4ac = 0;
        a->unkc = 0;
    } else {
        if (a->unkc == 0 && a->unk10_8 == 0) {
            func_02013ae4(a);
        } else if (work->unk494_9 || work->unk494_10 || work->unk494_12) {
            if (func_0201367c(&copy) != 0) {
                func_02013ae4(a);
            } else {
                func_02013478();
            }
            work->unk494_10 = 0;
            work->unk494_9 = 0;
            work->unk494_12 = 0;
        }
        a->unk18_1 = 0;
        if (a->unk10_8 != 0) {
            func_02013218();
            a->unkc = 0;
            a->unk10_8 = 0;
            a->unk18_1 = 1;
        } else {
            id = func_020198f0();
            if (a->unkc & 0x3000) {
                id = a->unk10_0;
            }
            if (func_02018734(id) != 0 || (a->unkc & 0x13000)) {
                func_02013478();
            } else if (a->unkc & 0x40000) {
                func_02013c2c();
            } else if (func_02018708() != 0) {
                func_02013368();
            } else {
                func_0201327c();
            }
        }
        a->unk8_0 = 0;
        a->unk18_0 = 0;
    }
    return a;
}
