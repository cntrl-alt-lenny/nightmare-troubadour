#include "game/ov004_shared.h"
#include "game/script_player.h"

extern Ov004_021be730 data_ov004_021be730[][5];

int func_ov004_021bc284(Ov004_021bb7d0 *self) {
    Ov004_021be730 *entry = &data_ov004_021be730[self->unk18][self->unk14];
    void *object;

    object = Script_FindObject(self->script, 5, 1);
    ScriptObject_SetValue(object, 3, entry->unk0 - 3);
    ScriptObject_SetValue(object, 4, entry->unk2 - 1);
    ScriptObject_SetValue(object, 12, entry->unkC);
    ScriptObject_SetValue(object, 0, 7);
    object = Script_FindObject(self->script, 5, entry->unk4 + 2);
    ScriptObject_SetValue(object, 3, entry->unk0);
    ScriptObject_SetValue(object, 4, entry->unk2 + 1);
    ScriptObject_SetValue(object, 12, 13);
    ScriptObject_SetValue(object, 0, 7);
    return 1;
}
