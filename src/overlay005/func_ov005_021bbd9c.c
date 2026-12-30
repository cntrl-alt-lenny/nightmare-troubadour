#include "game/ov005_shared.h"
#include "game/script_player.h"

typedef struct {
    Script *script;
} UnkStruct;

extern Ov005_021c0508 data_ov005_021c0508[];

int func_ov005_021bbd9c(UnkStruct *self, int value) {
    int i;
    int divisor;
    void *object;
    int j;
    int exponent;
    Ov005_021c0508 *entry = data_ov005_021c0508;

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
