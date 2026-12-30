#include "game/ov005_shared.h"
#include "game/script_player.h"

extern int func_ov005_021beb4c(Ov005_021c0a94 *arg0, int show);

int func_ov005_021bebb4(Ov005_021c0a94 *arg0) {
    int i;

    ScriptObject_SetValue(Script_FindObject(arg0->script, 5, 0), 0, 0);
    for (i = 0; i < 5; i++) {
        ScriptObject_SetValue(Script_FindObject(arg0->script, 5, i + 2), 0, 0);
    }
    for (i = 0; i < 5; i++) {
        ScriptObject_SetValue(Script_FindObject(arg0->script, 5, i + 7), 0, 0);
    }
    func_ov005_021beb4c(arg0, 0);
    return 1;
}
