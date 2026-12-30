#include "../game/ov005_shared.h"
#include "../game/script_player.h"

extern char data_ov005_021be64c[];
extern int sprintf(char *dst, const char *fmt, ...);

int func_ov005_021bd2bc(Ov005_021bf1e8 *self) {
    int i;
    int value;

    if (self->unk380 == 0) {
        if (Script_GetSharedValue(0) & 2) {
            for (i = 0; i < 6; i++) {
                sprintf(self->unk2ac[i], data_ov005_021be64c, i == 0 ? 0 : data_ov005_021be6dc.displayValues[i]);
            }
            self->unk380 = 1;
        }
    } else if (!(Script_GetSharedValue(0) & 2)) {
        self->unk380 = 0;
    }
    for (i = 0; i < self->unk36c; i++) {
        value = 1;
        if (i == self->unk370.value) {
            value |= 4;
        }
        ScriptObject_SetValue(Script_FindObject(self->script, 3, i + 2), 0, value);
    }
    return 1;
}
