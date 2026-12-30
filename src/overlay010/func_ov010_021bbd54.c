#include "game/ov010_shared.h"
#include "game/script_player.h"

typedef struct {
    Script *script;
    char pad4[0x20];
    int unk24;
    char pad28[0x1c];
    int unk44;
    char pad48[0x270];
    int unk2b8;
} Unk021bb7cc;

extern Ov010_021bfa88 data_ov010_021bfa88[];

int func_ov010_021bbd54(Unk021bb7cc *arg0) {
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
