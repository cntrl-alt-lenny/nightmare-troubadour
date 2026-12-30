#include "../game/main_shared.h"
#include "../game/ov016_shared.h"

typedef unsigned int u32;

extern Main_02019a88 *func_020198c8(void);
extern unsigned char func_020189e4(void);
extern int func_ov000_021c1e7c(int arg0, int arg1);
extern void func_ov000_021c1d68(int arg0);
extern int func_ov000_021c1634(void);
extern void func_ov000_021bfbd8(int value);
extern void func_ov016_0227752c(int arg0);

void func_ov016_0227658c(void) {
    Ov016Work *work = &data_ov016_022800a0;

    switch (work->unk890) {
    case 3:
        switch (work->unk896) {
        case 0:
            if (func_020198c8()->unk494_19) {
                func_ov000_021c1d68(func_ov000_021c1e7c(1, 7));
            } else {
                func_ov000_021c1d68(func_ov000_021c1e7c(1, 4));
            }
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
            work->unk891 = -1;
            func_ov016_0227752c(1);
            return;
        }
        return;
    case 2:
        switch (work->unk896) {
        case 0:
            func_ov000_021c1d68(func_ov000_021c1e7c(1, 5));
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
            work->unk891 = -1;
            func_ov016_0227752c(1);
            return;
        }
        return;
    case 0:
        switch (work->unk896) {
        case 0:
            if (func_020198c8()->unk494_19) {
                return;
            }
            if (func_020189e4() != 0xff) {
                return;
            }
            func_ov000_021c1d68(func_ov000_021c1e7c(1, 9));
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
            work->unk891 = -1;
            return;
        }
        return;
    }
}
