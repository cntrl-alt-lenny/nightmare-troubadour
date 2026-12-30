#include "game/ov006_shared.h"
#include "game/script_player.h"

int func_ov006_021bb794(Ov006_021bb7dc *self) {
    void *object = Script_FindObject(self->script, 4, 1);

    ScriptObject_SetValue(object, 0xe, self->unk24);
    ScriptObject_SetValue(object, 0, 0x101);
    return 1;
}
