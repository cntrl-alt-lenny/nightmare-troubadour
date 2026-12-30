#include "../game/main_shared.h"

typedef unsigned int u32;

extern Main_02019a88 *func_020198c8(void);
extern int func_ov000_021bdd28(void);

int func_ov000_021c06bc(void) {
    if (!func_020198c8()->unk494_22) {
        return 0;
    }
    return func_ov000_021bdd28();
}
