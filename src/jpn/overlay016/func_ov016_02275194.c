#include "../game/main_shared.h"
#include "../game/ov016_shared.h"

typedef unsigned char u8;
typedef unsigned int u32;

extern int func_ov000_021c1538(void);
extern int func_ov016_02275140(void);
extern void func_02013254(int id);
extern int func_ov000_021c163c(void);
extern Main_020192dc *func_020190d4(void);
extern void func_ov016_022745e0(void);
extern int func_02013760(void);
extern int func_0201362c(void);
extern void func_ov000_021bfadc(int value);
extern void func_ov016_02276134(int index);
extern void func_02013408(void);

int func_ov016_02275194(void) {
    Ov016Work *work = &data_ov016_0227dec0;

    work->unk895--;
    if (func_ov000_021c1538() != 0) {
        func_02013254(func_ov016_02275140());
        if (func_ov000_021c163c() != 0 || func_020190d4()->unk4 != 0) {
            func_ov016_022745e0();
            work->unk895 = 10;
        } else if ((func_02013760() != 0 || func_0201362c() != 0) && work->unk898_28 == 0) {
            work->unk896--;
        } else {
            work->unk895 = 5;
            work->unk896 = 0;
            func_ov000_021bfadc(0);
            if (work->unk890_24 == 0 || work->unk890_16 != 0) {
                func_ov016_02276134(work->unk890_24 != 0 ? work->unk890_16 : work->unk890_0);
            }
            work->unk890_8 = -1;
        }
        work->unk898_28 = 0;
        func_02013408();
        return 1;
    }
    return 0;
}
