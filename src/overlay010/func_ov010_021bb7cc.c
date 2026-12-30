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

int func_ov010_021bb7cc(Unk021bb7cc *arg0) {
    int value;
    void *object;
    int i;
    Ov010_021bfa88 *entry = data_ov010_021bfa88;

    for (i = 0; i < 4; i++, entry++) {
        if (entry->unk8 >= 4) {
            value = arg0->unk44 ? 0x321 : 0;
            object = Script_FindObject(arg0->script, 5, entry->unk8 + 2);
            if (entry->unk8 == 6) {
                ScriptObject_SetValue(object, 3, entry->unk0);
                ScriptObject_SetValue(object, 4, arg0->unk24 * 0x67 / (arg0->unk2b8 - 5) + 0x2c);
            }
            ScriptObject_SetValue(object, 0, value);
        }
    }
    return 1;
}
