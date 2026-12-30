#include "../game/ov010_shared.h"
#include "../game/script_player.h"

int func_ov010_021b9f6c(Ov010_021bbeb0 *arg0, int arg1) {
    int value;
    void *object = Script_FindObject(arg0->script, 5, 0);

    if (arg0->unk20 >= 0 && arg0->unk20 < 5) {
        value = 0x321;
        ScriptObject_SetValue(object, 3, arg0->unk1c * 0x13 + 7);
        ScriptObject_SetValue(object, 4, arg0->unk20 * 0x1e + 0x22);
        ScriptObject_SetValue(object, 0x11, 1);
        ScriptObject_SetValue(object, 0x12, 0);
        ScriptObject_SetValue(object, 0xc, 0);
        ScriptObject_SetValue(object, 0xd, arg1 ? 1 : 0);
    } else {
        value = 0;
    }
    ScriptObject_SetValue(object, 0, value);
    return 1;
}
