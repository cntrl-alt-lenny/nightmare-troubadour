#include "../game/ov011_shared.h"

extern void func_ov011_02279978(void);
extern void func_ov011_02278ed0(void);

void func_ov011_02278dd4(void) {
    switch (data_ov011_0228feac.unk9ec_16) {
    case 0:
    case 1:
        func_ov011_02279978();
        break;
    case 2:
    case 3:
        func_ov011_02278ed0();
        break;
    }
}
