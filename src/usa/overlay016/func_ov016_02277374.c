#include "../game/main_shared.h"
#include "../game/ov016_shared.h"

typedef unsigned char u8;
typedef unsigned int u32;

extern int func_ov000_021c1634(void);
extern int func_ov016_02277320(void);
extern void func_0201329c(int id);
extern int func_ov000_021c1738(void);
extern Main_020192dc *func_0201911c(void);
extern void func_ov016_022767c0(void);
extern int func_020137a8(void);
extern int func_02013674(void);
extern void func_ov000_021bfbd8(int value);
extern void func_ov016_02278314(int index);
extern void func_02013450(void);

int func_ov016_02277374(void) {
    Ov016Work *work = &data_ov016_022800a0;

    work->unk895--;
    if (func_ov000_021c1634() != 0) {
        func_0201329c(func_ov016_02277320());
        if (func_ov000_021c1738() != 0 || func_0201911c()->unk4 != 0) {
            func_ov016_022767c0();
            work->unk895 = 10;
        } else if ((func_020137a8() != 0 || func_02013674() != 0) && work->unk898_28 == 0) {
            work->unk896--;
        } else {
            work->unk895 = 5;
            work->unk896 = 0;
            func_ov000_021bfbd8(0);
            if (work->unk890_24 == 0 || work->unk890_16 != 0) {
                func_ov016_02278314(work->unk890_24 != 0 ? work->unk890_16 : work->unk890_0);
            }
            work->unk890_8 = -1;
        }
        work->unk898_28 = 0;
        func_02013450();
        return 1;
    }
    return 0;
}
