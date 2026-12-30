#include "game/ov000_shared.h"

extern Ov000State data_ov000_0225d1d4;

extern int func_02008274(void);
extern int func_0201e4f8(void);
extern void func_02005ffc(void (*callback)(void));
extern int func_02007ef8(void);

int func_ov000_021c30a4(void) {
    Ov000State *state = &data_ov000_0225d1d4;

    if (!func_02008274()) {
        func_02005ffc((void (*)(void))func_0201e4f8);
    }
    state->unk3c_16 = func_02007ef8();
    return 1;
}
