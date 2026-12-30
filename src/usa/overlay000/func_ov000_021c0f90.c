#include "../game/ov000_shared.h"

extern int func_0200817c(void);
extern int func_0201e350(void);
extern void Scene_SetFunction(int (*scene)(void));
extern int func_02007e1c(void);

int func_ov000_021c0f90(void) {
    Ov000State *state = &data_ov000_02274204;

    if (!func_0200817c()) {
        Scene_SetFunction(func_0201e350);
    }
    state->unk3c_16 = func_02007e1c();
    return 1;
}
