#include "game/ov006_shared.h"
#include "game/script_player.h"

extern Ov006_021bf234 data_ov006_021bf234[];

int func_ov006_021bb7dc(Ov006_021bb7dc *self) {
    int value;
    void *object;
    int i;
    Ov006_021bf234 *entry = data_ov006_021bf234;

    for (i = 0; i < 5; i++, entry++) {
        if (entry->unk8 >= 2) {
            value = self->unk4C != 0 ? 0xe1 : 0;
            object = Script_FindObject(self->script, 5, entry->unk8 + 0x18);

            if (entry->unk8 == 4) {
                ScriptObject_SetValue(object, 4,
                    (self->unk24 == 0 ? self->unk30 : self->unk34) * 0x57 / (self->unk70 - 9) + 0x38);
            }
            ScriptObject_SetValue(object, 0, value);
        }
    }
    return 1;
}
