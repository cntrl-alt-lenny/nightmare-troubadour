#include "game/ov010_shared.h"
#include "game/script_player.h"

int func_ov010_021bbd54(Ov010_021bbeb0 *arg0) {
    void *object;
    int value;
    int i;
    Ov010_021bfa88 *entry = data_ov010_021bfa88;

    for (i = 0; i < 4; entry++, i++) {
        if (entry->unk8 >= 0) {
            if (entry->unk8 >= 4 && arg0->unk44 == 0) {
                value = 0;
            } else {
                value = 0x321;
            }
            object = Script_FindObject(arg0->script, 5, entry->unk8 + 2);
            ScriptObject_SetValue(object, 2, entry->unk8);
            ScriptObject_SetValue(object, 3, entry->unk0);
            ScriptObject_SetValue(object, 4, entry->unk8 == 6 ? arg0->unk24 * 0x67 / (arg0->unk2b8 - 5) + 0x2c : entry->unk2);
            ScriptObject_SetValue(object, 0x11, entry->unk4);
            ScriptObject_SetValue(object, 0x12, entry->unk6);
            ScriptObject_SetValue(object, 0xc, 0);
            ScriptObject_SetValue(object, 0xd, entry->unkc);
            ScriptObject_SetValue(object, 0, value);
        }
    }
    return 1;
}
