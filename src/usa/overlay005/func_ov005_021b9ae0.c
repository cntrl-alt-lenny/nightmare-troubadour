#include "../game/ov005_shared.h"
#include "../game/script_player.h"

int func_ov005_021b9ae0(Ov005_021c087c *self) {
    void *object;
    int i;
    Ov005_021c0508 *entry = data_ov005_021be398;

    for (i = 0; i < 14; i++, entry++) {
        if (entry->unk8 >= 10) {
            if (self->unk208 == 0 || (Script_GetSharedValue(0) & 1)) {
                ScriptObject_SetValue(Script_FindObject(self->script, 5, entry->unk8 + 15), 0, 0);
            } else {
                object = Script_FindObject(self->script, 5, entry->unk8 + 15);
                if (entry->unk8 == 13) {
                    ScriptObject_SetValue(object, 3, self->unk1ec * 168 / (self->unk1a4 - 5) + 22);
                }
                ScriptObject_SetValue(object, 0, 0x71);
            }
        }
    }
    return 1;
}
