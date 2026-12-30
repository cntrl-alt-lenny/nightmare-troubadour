#include "../game/script_objects.h"
typedef unsigned char u8;
typedef unsigned short u16;

extern int func_02023ee8(ScriptBackground *background);

int func_0202497c(ScriptBackground *background) {
    if (background->state.pc == 0) {
        return 0;
    }
    if (background->unkce_2) {
        func_02023ee8(background);
    }
    background->state.pc = 0;
    return 1;
}
