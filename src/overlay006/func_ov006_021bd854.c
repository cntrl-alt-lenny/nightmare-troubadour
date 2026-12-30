#include "game/ov006_shared.h"
#include "game/script_player.h"

int func_ov006_021bd854(Ov006_021bb7dc *self) {
    void *object = Script_FindObject(self->script, 5, 0x18);
    int flags = ScriptObject_GetValueThunk(object, 0) | 0x80;

    ScriptObject_SetValue(object, 0xc, 0);
    ScriptObject_SetValue(object, 0xd, 0x22);
    ScriptObject_SetValue(object, 0, flags);
    return 1;
}
