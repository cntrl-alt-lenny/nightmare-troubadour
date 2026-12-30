#include "game/ov006_shared.h"
#include "game/script_player.h"

int func_ov006_021bb9bc(Ov006_021bb7dc *self) {
    int row = self->unk24 == 0 ? self->unk28 : self->unk2C;
    void *object = Script_FindObject(self->script, 4, 2);
    int value;

    if (row >= 0 && row < 8) {
        value = 0x21;
        ScriptObject_SetValue(object, 3, 0xb);
        ScriptObject_SetValue(object, 4, row * 16 + 0x30);
    } else {
        value = 0;
    }
    ScriptObject_SetValue(object, 0, value);
    return 1;
}
