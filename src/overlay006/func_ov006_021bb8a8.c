#include "game/ov006_shared.h"
#include "game/script_player.h"

extern Ov006_021bf234 data_ov006_021bf234[];

int func_ov006_021bb8a8(Ov006_021bb7dc *self) {
    int i;
    Ov006_021bf234 *entry = data_ov006_021bf234;
    void *object;

    for (i = 0; i < 5; entry++, i++) {
        if (entry->unk8 >= 0) {
            object = Script_FindObject(self->script, 5, entry->unk8 + 24);
            ScriptObject_SetValue(object, 2, i);
            ScriptObject_SetValue(object, 3, entry->unk0);
            ScriptObject_SetValue(object, 4, entry->unk2);
            ScriptObject_SetValue(object, 15, entry->unk4);
            ScriptObject_SetValue(object, 16, entry->unk6);
            ScriptObject_SetValue(object, 12, 0);
            ScriptObject_SetValue(object, 13, entry->unkc);
            ScriptObject_SetValue(object, 0, 0xe1);
        }
    }
    return 1;
}
