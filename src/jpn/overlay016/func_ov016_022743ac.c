#include "../game/main_shared.h"
#include "../game/ov016_shared.h"

typedef unsigned int u32;

extern Main_02019a88 *func_02019880(void);
extern unsigned char func_0201899c(void);
extern int func_ov000_021c1d80(int arg0, int arg1);
extern void func_ov000_021c1c6c(int arg0);
extern int func_ov000_021c1538(void);
extern void func_ov000_021bfadc(int value);
extern void func_ov016_0227534c(int arg0);

void func_ov016_022743ac(void) {
    Ov016Work *work = &data_ov016_0227dec0;

    switch (work->unk890) {
    case 3:
        switch (work->unk896) {
        case 0:
            if (func_02019880()->unk494_19) {
                func_ov000_021c1c6c(func_ov000_021c1d80(1, 7));
            } else {
                func_ov000_021c1c6c(func_ov000_021c1d80(1, 4));
            }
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
            work->unk891 = -1;
            func_ov016_0227534c(1);
            return;
        }
        return;
    case 2:
        switch (work->unk896) {
        case 0:
            func_ov000_021c1c6c(func_ov000_021c1d80(1, 5));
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
            work->unk891 = -1;
            func_ov016_0227534c(1);
            return;
        }
        return;
    case 0:
        switch (work->unk896) {
        case 0:
            if (func_02019880()->unk494_19) {
                return;
            }
            if (func_0201899c() != 0xff) {
                return;
            }
            func_ov000_021c1c6c(func_ov000_021c1d80(1, 9));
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
            work->unk891 = -1;
            return;
        }
        return;
    }
}
