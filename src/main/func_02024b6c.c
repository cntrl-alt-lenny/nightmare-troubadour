#include "game/script_objects.h"
typedef unsigned char u8;
typedef unsigned short u16;

extern int func_020240d8(ScriptBackground *background);

int func_02024b6c(ScriptBackground *background) {
    if (background->state.pc == 0) {
        return 0;
    }
    if (background->unkce_2) {
        func_020240d8(background);
    }
    background->state.pc = 0;
    return 1;
}
