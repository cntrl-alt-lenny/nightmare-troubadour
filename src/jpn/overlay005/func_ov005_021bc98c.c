#include "../game/ov005_shared.h"
#include "../game/script_player.h"

extern int func_ov005_021bc6cc(Ov005_021c0a94 *arg0);

extern int data_ov005_021be6b0[];
extern const char data_ov005_021be458[];
extern int func_020272d8(int cardId);
extern int sprintf(char *dst, const char *fmt, ...);

int func_ov005_021bc98c(Ov005_021c0a94 *self) {
    void *object;
    int rest;
    int index;

    if (self->unk8 >= 0x120) {
        index = (self->unk8 - 0x120) / 50;
        rest = (self->unk8 - 0x120) % 50;
        if (index >= 0 && index < 5 && rest == 0) {
            object = Script_FindObject(self->script, 5, index + 2);
            ScriptObject_SetValue(object, 0, ScriptObject_GetValueThunk(object, 0) | 1);
            self->unkb0 = index;
            self->unkb4 = data_ov005_021be6b0[self->unkb0];
            if (func_020272d8(self->unkb4) == 0) {
                object = Script_FindObject(self->script, 5, index + 7);
                ScriptObject_SetValue(object, 0, ScriptObject_GetValueThunk(object, 0) | 1);
            }
            sprintf(self->unkc[index], data_ov005_021be458, self->unkb4);
            func_ov005_021bc6cc(self);
            func_ov005_021bc330(self);
        }
    }
    return 1;
}
