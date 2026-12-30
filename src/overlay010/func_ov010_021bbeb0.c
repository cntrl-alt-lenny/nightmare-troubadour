#include "game/ov010_shared.h"
#include "game/script_player.h"

extern Ov010_021bfb20 data_ov010_021bfb20[];

int func_ov010_021bbeb0(Ov010_021bbeb0 *arg0) {
    void *object;
    int value;
    int i;
    Ov010_021bfb20 *entry = data_ov010_021bfb20;

    for (i = 0; i < 7; entry++, i++) {
        if (entry->unk8 >= 0) {
            if (entry->unk8 >= 4 && arg0->unk40 == 0) {
                value = 0;
            } else {
                value = 0x321;
            }
            object = Script_FindObject(arg0->script, 5, entry->unk8 + 2);
            ScriptObject_SetValue(object, 2, entry->unk8);
            ScriptObject_SetValue(object, 3, entry->unk0);
            ScriptObject_SetValue(object, 4, entry->unk8 == 6 ? arg0->unk18 * 0x54 / (arg0->unk4c - 6) + 0x3a : entry->unk2);
            ScriptObject_SetValue(object, 0x11, entry->unk4);
            ScriptObject_SetValue(object, 0x12, entry->unk6);
            ScriptObject_SetValue(object, 0xc, 0);
            ScriptObject_SetValue(object, 0xd, entry->unkc);
            ScriptObject_SetValue(object, 0, value);
        }
    }
    return 1;
}
