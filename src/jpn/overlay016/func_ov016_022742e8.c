#include "../game/ov016_shared.h"

extern u32 func_02019784(void);
extern int func_ov000_021c1d80(int arg0, int arg1);
extern void func_ov000_021c1c6c(int arg0);
extern int func_ov000_021c1538(void);
extern void func_ov000_021bfadc(int value);
extern void func_ov016_0227534c(int arg0);

void func_ov016_022742e8(void) {
    Ov016Work *work = &data_ov016_0227dec0;

    if (work->unk890 != 2) {
        return;
    }
    switch (work->unk896) {
    case 0:
        if (func_02019784() != 0) {
            return;
        }
        func_ov000_021c1c6c(func_ov000_021c1d80(1, 10));
        work->unk896++;
        work->unk895--;
        return;
    case 1:
        if (func_ov000_021c1538() == 0) {
            work->unk895--;
            return;
        }
        work->unk895 = 12;
        work->unk896 = 0;
        func_ov000_021bfadc(0);
        func_ov016_0227534c(1);
        work->unk891 = -1;
        return;
    }
}
