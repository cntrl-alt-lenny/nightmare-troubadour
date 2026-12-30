#include "game/ov010_shared.h"
#include "game/script_player.h"

typedef struct {
    Script *script;
    char pad4[0x14];
    int unk18;
    char pad1c[0x24];
    int unk40;
    char pad44[8];
    int unk4c;
} Unk021bb89c;

extern Ov010_021bfb20 data_ov010_021bfb20[];

int func_ov010_021bb89c(Unk021bb89c *arg0) {
    int value;
    void *object;
    int i;
    Ov010_021bfb20 *entry = data_ov010_021bfb20;

    for (i = 0; i < 7; i++, entry++) {
        if (entry->unk8 >= 4) {
            value = arg0->unk40 ? 0x321 : 0;
            object = Script_FindObject(arg0->script, 5, entry->unk8 + 2);
            if (entry->unk8 == 6) {
                ScriptObject_SetValue(object, 3, entry->unk0);
                ScriptObject_SetValue(object, 4, arg0->unk18 * 0x54 / (arg0->unk4c - 6) + 0x3a);
            }
            ScriptObject_SetValue(object, 0, value);
        }
    }
    return 1;
}
