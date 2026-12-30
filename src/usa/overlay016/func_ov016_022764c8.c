#include "../game/ov016_shared.h"

extern u32 func_020197cc(void);
extern int func_ov000_021c1e7c(int arg0, int arg1);
extern void func_ov000_021c1d68(int arg0);
extern int func_ov000_021c1634(void);
extern void func_ov000_021bfbd8(int value);
extern void func_ov016_0227752c(int arg0);

void func_ov016_022764c8(void) {
    Ov016Work *work = &data_ov016_022800a0;

    if (work->unk890 != 2) {
        return;
    }
    switch (work->unk896) {
    case 0:
        if (func_020197cc() != 0) {
            return;
        }
        func_ov000_021c1d68(func_ov000_021c1e7c(1, 10));
        work->unk896++;
        work->unk895--;
        return;
    case 1:
        if (func_ov000_021c1634() == 0) {
            work->unk895--;
            return;
        }
        work->unk895 = 12;
        work->unk896 = 0;
        func_ov000_021bfbd8(0);
        func_ov016_0227752c(1);
        work->unk891 = -1;
        return;
    }
}
