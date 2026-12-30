#include "../game/main_shared.h"

typedef unsigned int u32;

extern Main_02019a88 *func_02019880(void);
extern int func_ov000_021c0548(void);

int func_ov000_021c0510(void) {
    if (!func_02019880()->unk494_22) {
        return 0;
    }
    return func_ov000_021c0548();
}
