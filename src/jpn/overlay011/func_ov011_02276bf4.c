#include "../game/ov011_shared.h"

extern void func_ov011_02277798(void);
extern void func_ov011_02276cf0(void);

void func_ov011_02276bf4(void) {
    switch (data_ov011_0228dccc.unk9ec_16) {
    case 0:
    case 1:
        func_ov011_02277798();
        break;
    case 2:
    case 3:
        func_ov011_02276cf0();
        break;
    }
}
