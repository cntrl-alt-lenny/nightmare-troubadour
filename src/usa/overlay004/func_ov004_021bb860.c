#include "../game/ov004_shared.h"
#include "../game/script_player.h"

int func_ov004_021bb860(Ov004_021bd310 *self, int index) {
    void *object;
    int flags;

    self->unkC = index;
    object = Script_FindObject(self->script, 5, 0);
    flags = ScriptObject_GetValueThunk(object, 0) | 2;
    ScriptObject_SetValue(object, 3, self->unkC * 0x1b + 0x26);
    ScriptObject_SetValue(object, 4, 0x84);
    ScriptObject_SetValue(object, 0, flags);
    return 1;
}
