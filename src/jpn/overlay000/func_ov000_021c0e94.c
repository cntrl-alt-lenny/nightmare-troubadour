#include "../game/ov000_shared.h"

extern int func_0200814c(void);
extern int func_0201e308(void);
extern void Scene_SetFunction(int (*scene)(void));
extern int func_02007dec(void);

int func_ov000_021c0e94(void) {
    Ov000State *state = &data_ov000_02272024;

    if (!func_0200814c()) {
        Scene_SetFunction(func_0201e308);
    }
    state->unk3c_16 = func_02007dec();
    return 1;
}
