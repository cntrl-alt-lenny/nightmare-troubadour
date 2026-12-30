#include "../game/main_shared.h"
extern Main_02019a88 *func_020198c8(void);
extern void func_020191d4(void);
extern unsigned int func_02018820(void);
extern int func_ov000_021c1f00(int row, int column);
extern void func_02013b2c(Main_020192dc *a);
extern void func_020131f8(Main_020192dc *a);
extern int rand(void);
extern int func_02007c28(int id);
extern int func_020137c4(int id);
extern int func_020136c4(Main_020192dc *a);
extern void func_020134c0(void);
extern void func_02013260(void);
extern int func_02019938(void);
extern int func_0201877c(int a);
extern int func_02013c74(void);
extern int func_02018750(void);
extern void func_020133b0(void);
extern void func_020132c4(void);

Main_020192dc *func_02012f6c(void) {
    Main_020192dc copy;
    Main_02019a88 *work = func_020198c8();
    Main_020192dc *a = &work->unk3c0;
    int id;

    func_020191d4();
    if (work->unk4ac == 1) {
        unsigned int kind = func_02018820();

        if (a->unkc & 0x1000) {
            if (kind == 0) {
                a->unk0 = func_ov000_021c1f00(a->unk10_0, 0x14);
            }
        } else {
            a->unk8_0 = 11;
            func_02013b2c(a);
            id = a->unk10_0;
            if (a->unkc == 0) {
                func_020131f8(a);
            } else if (a->unkc & 0x4000) {
                a->unk0 = func_ov000_021c1f00(id, 0x15);
            } else if (a->unkc & 0x8000) {
                if (rand() * 100 / 32768 < 50 && func_02007c28(id) != 0) {
                    a->unk0 = func_ov000_021c1f00(id, 0x19);
                } else if (func_020137c4(id) != 0) {
                    a->unk0 = func_ov000_021c1f00(id, 0x16);
                } else {
                    func_020131f8(a);
                }
            }
        }
        a->unk4 = 0;
        work->unk4ac = 0;
        a->unkc = 0;
    } else {
        if (a->unkc == 0 && a->unk10_8 == 0) {
            func_02013b2c(a);
        } else if (work->unk494_9 || work->unk494_10 || work->unk494_12) {
            if (func_020136c4(&copy) != 0) {
                func_02013b2c(a);
            } else {
                func_020134c0();
            }
            work->unk494_10 = 0;
            work->unk494_9 = 0;
            work->unk494_12 = 0;
        }
        a->unk18_1 = 0;
        if (a->unk10_8 != 0) {
            func_02013260();
            a->unkc = 0;
            a->unk10_8 = 0;
            a->unk18_1 = 1;
        } else {
            id = func_02019938();
            if (a->unkc & 0x3000) {
                id = a->unk10_0;
            }
            if (func_0201877c(id) != 0 || (a->unkc & 0x13000)) {
                func_020134c0();
            } else if (a->unkc & 0x40000) {
                func_02013c74();
            } else if (func_02018750() != 0) {
                func_020133b0();
            } else {
                func_020132c4();
            }
        }
        a->unk8_0 = 0;
        a->unk18_0 = 0;
    }
    return a;
}
