#include "game/save.h"
#include "game/shared_scene.h"

extern SceneStack data_020974f0;

extern int func_0200a044(void);

int func_02009fb4(void) {
    SceneStack *stack = &data_020974f0;
    int depth = stack->depth;
    SavedScene *caller;
    int mode;

    if (depth == 0) {
        return 0;
    }
    caller = &stack->scenes[depth - 1];
    gSharedState.result = caller->result;
    gSharedState.choice = caller->choice;
    gSharedState.unk038 = caller->unk0c;
    gSharedState.unkb50 = caller[1].mode - 1;

    while ((mode = gSharedState.unkb50 + 1) == 0x21 || mode == 9 || mode == 0xd) {
        gSharedState.unkb50 = func_0200a044() - 1;
    }
    return 1;
}
