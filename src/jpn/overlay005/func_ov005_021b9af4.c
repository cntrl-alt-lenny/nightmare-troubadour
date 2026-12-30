#include "../game/ov005_shared.h"
#include "../game/script_player.h"

int func_ov005_021b9af4(Ov005_021c087c *self, int value) {
    int i;
    int divisor;
    void *object;
    int j;
    int exponent;
    Ov005_021c0508 *entry = data_ov005_021be1b8;

    for (i = 0; i < 14; entry++, i++) {
        if (entry->unk8 >= 2 && entry->unk8 <= 7) {
            object = Script_FindObject(self->script, 5, entry->unk8 + 15);
            exponent = entry->unk8 - 2;
            divisor = 1;
            for (j = 0; j < exponent; j++) {
                divisor *= 10;
            }
            ScriptObject_SetValue(object, 12, 0);
            ScriptObject_SetValue(object, 13, entry->unkc + value / divisor % 10);
            ScriptObject_SetValue(object, 0, ScriptObject_GetValueThunk(object, 0) | 0x40);
        }
    }
    return 1;
}
