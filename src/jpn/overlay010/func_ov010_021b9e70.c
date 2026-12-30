#include "../game/ov010_shared.h"
#include "../game/script_player.h"

int func_ov010_021b9e70(Ov010_021bbeb0 *self) {
    void *object = Script_FindObject(self->script, 4, 3);
    int value;

    if (self->unk14 >= 0 && self->unk14 < 6) {
        value = 0x21;
        ScriptObject_SetValue(object, 3, 0x11);
        ScriptObject_SetValue(object, 4, self->unk14 * 20 + 0x37);
    } else {
        value = 0;
    }
    ScriptObject_SetValue(object, 0, value);
    return 1;
}
