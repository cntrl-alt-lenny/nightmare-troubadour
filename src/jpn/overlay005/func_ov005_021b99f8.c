#include "../game/ov005_shared.h"
#include "../game/script_player.h"

int func_ov005_021b99f8(Ov005_021c087c *self) {
    int i;
    Ov005_021c0508 *entry = data_ov005_021be1b8;
    void *object;

    for (i = 0; i < 14; i++, entry++) {
        if (entry->unk8 >= 0) {
            object = Script_FindObject(self->script, 5, entry->unk8 + 15);
            ScriptObject_SetValue(object, 3, entry->unk0);
            ScriptObject_SetValue(object, 4, entry->unk2);
            ScriptObject_SetValue(object, 15, entry->unk4);
            ScriptObject_SetValue(object, 16, entry->unk6);
            ScriptObject_SetValue(object, 12, 0);
            ScriptObject_SetValue(object, 13, entry->unkc);
            ScriptObject_SetValue(object, 0, 0x71);
        }
    }
    return 1;
}
