#include "../game/script_player.h"
#include "../game/ov010_shared.h"

extern int func_ov010_021bcab0(Ov010_021bf204 *arg0, int arg1);

extern int func_ov010_021bccec(Ov010_021bf204 *self);
extern int func_ov010_021bcbc8(Ov010_021bf204 *self);
extern int func_ov010_021bc86c(Ov010_021bf204 *self);

int func_ov010_021bcf44(Ov010_021bf204 *record, int value) {
    Ov010_021bf204 *self = (Ov010_021bf204 *)record;
    void *object;
    int flags;

    if (self->unk1c != value || self->unk80 == 0) {
        self->unk1c = value;
        if (self->unk80 == 0) {
            func_ov010_021bccec(self);
            self->unk80 = 1;
        }
        func_ov010_021bcbc8(self);
        func_ov010_021bc86c(self);
        if (self->unk74 != 0) {
            func_ov010_021bcab0(self, 0);
        }
    }
    if (self->script == 0) {
        return 1;
    }

    object = Script_FindObject(self->script, 3, 0);
    flags = 1;
    if (self->unk70 != 0) {
        flags |= 8;
    }
    if (self->unk74 != 0) {
        flags |= 0x10;
    }
    ScriptObject_SetValue(object, 0xb, self->unk14);
    ScriptObject_SetValue(object, 0, flags);

    object = Script_FindObject(self->script, 3, 1);
    flags = value > 0 ? 1 : 0;
    if (self->unk70 != 0) {
        flags |= 8;
    }
    ScriptObject_SetValue(object, 0xb, self->unk14);
    ScriptObject_SetValue(object, 0, flags);

    object = Script_FindObject(self->script, 3, 2);
    flags = value > 0 ? 0x401 : 0;
    ScriptObject_SetValue(object, 2, 0);
    ScriptObject_SetValue(object, 0, flags);
    return 1;
}
