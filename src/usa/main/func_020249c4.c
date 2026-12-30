#include "../game/script_objects.h"
typedef unsigned char u8;
typedef unsigned short u16;

extern int func_02023f30(ScriptBackground *background);

int func_020249c4(ScriptBackground *background) {
    if (background->state.pc == 0) {
        return 0;
    }
    if (background->unkce_2) {
        func_02023f30(background);
    }
    background->state.pc = 0;
    return 1;
}
