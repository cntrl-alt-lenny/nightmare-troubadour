#include "game/ov005_shared.h"
#include "game/script_player.h"

extern int func_ov005_021bfbec(Ov005_021c0ef4 *self);
extern int func_ov005_021bfae4(Ov005_021c0ef4 *self);
extern int func_ov005_021bf8ac(Ov005_021c0ef4 *self);
extern int func_ov005_021bf9ac(Ov005_021c0ef4 *self, int arg1);

int func_ov005_021bfd54(Ov005_021c0ef4 *self, int arg1, int arg2) {
    void *object;

    if (self->unk20 != arg1 || arg2 != 0) {
        self->unk20 = arg1;
        func_ov005_021bfbec(self);
        func_ov005_021bfae4(self);
        func_ov005_021bf8ac(self);
        if (self->unk6c != 0) {
            func_ov005_021bf9ac(self, 0);
        }
    }
    if (self->script == 0) {
        return 1;
    }
    ScriptObject_SetValue(Script_FindObject(self->script, 3, 1), 0, 1);
    object = Script_FindObject(self->script, 3, 2);
    ScriptObject_SetValue(object, 2, 0x19);
    ScriptObject_SetValue(object, 0, 0x81);
    return 1;
}
