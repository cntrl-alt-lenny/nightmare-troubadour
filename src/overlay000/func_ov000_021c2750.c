#include "game/main_shared.h"

typedef unsigned int u32;

extern Main_02019a88 *func_02019a88(void);
extern int func_ov000_021bfdd4(void);

int func_ov000_021c2750(void) {
    if (!func_02019a88()->unk494_22) {
        return 0;
    }
    return func_ov000_021bfdd4();
}
