#include "../game/ov005_shared.h"
#include "../game/script_player.h"
#include "../game/angle_tables.h"

int func_ov005_021bceec(Ov005_021bf1e8 *self) {
    void *object;
    int step;
    int angle;
    int i;

    if (self->unk370.value == 0 && self->unk374.value == self->unk36c - 1) {
        step = 1;
    } else if (self->unk370.value == self->unk36c - 1 && self->unk374.value == 0) {
        step = -1;
    } else {
        step = self->unk370.value - self->unk374.value;
    }
    object = Script_FindObject(self->script, 3, 0);
    angle = -self->unk374.value * 256;
    angle -= self->unk8 * (step * 256) / 8;
    angle = (u16)(angle * 256 / self->unk36c);
    ScriptObject_SetValue(object, 9, angle >> 8);
    ScriptObject_SetValue(object, 0, 0x11);
    for (i = 0; i < self->unk36c; i++) {
        object = Script_FindObject(self->script, 3, i + 2);
        angle = (i - self->unk374.value) * 256 - step * 256 * self->unk8 / 8;
        angle = angle * 256 / self->unk36c;
        while (angle < 0) {
            angle += 0x10000;
        }
        while (angle >= 0x10000) {
            angle -= 0x10000;
        }
        ScriptObject_SetValue(object, 3, gSinCosTable[(angle >> 4) * 2] * 0x98 >> 12);
        ScriptObject_SetValue(object, 4, 0x64);
        ScriptObject_SetValue(object, 5, gSinCosTable[(angle >> 4) * 2 + 1] * 0x98 >> 12);
        ScriptObject_SetValue(object, 0, 0x11);
    }
    return 1;
}
