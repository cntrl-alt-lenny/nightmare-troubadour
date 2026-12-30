#include "game/ov000_shared.h"

extern int func_02008274(void);
extern int func_0201e4f8(void);
extern void Scene_SetFunction(int (*scene)(void));
extern int func_02007ef8(void);

int func_ov000_021c30a4(void) {
    Ov000State *state = &data_ov000_0225d1d4;

    if (!func_02008274()) {
        Scene_SetFunction(func_0201e4f8);
    }
    state->unk3c_16 = func_02007ef8();
    return 1;
}
