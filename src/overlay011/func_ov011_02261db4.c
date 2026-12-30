#include "game/ov011_shared.h"

extern Ov011_0227906c data_ov011_0227906c;

extern void func_ov011_02262958(void);
extern void func_ov011_02261eb0(void);

void func_ov011_02261db4(void) {
    switch (data_ov011_0227906c.unk9ec_16) {
    case 0:
    case 1:
        func_ov011_02262958();
        break;
    case 2:
    case 3:
        func_ov011_02261eb0();
        break;
    }
}
