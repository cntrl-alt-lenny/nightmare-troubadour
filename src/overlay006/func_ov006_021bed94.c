#include "game/ov006_shared.h"
#include "game/script_player.h"

extern int func_ov006_021be79c(Ov006_021c03f4 *self);

int func_ov006_021bed94(Ov006_021c03f4 *self, int arg1) {
    self->unk54 = arg1;
    if (self->script == 0) {
        return 0;
    }
    func_ov006_021be79c(self);
    if (self->unk54 != 0) {
        void *object = Script_FindObject(self->script, 5, 1);
        int flags = ScriptObject_GetValueThunk(object, 0) | 0x80;

        ScriptObject_SetValue(object, 0, flags);
    }
    return 1;
}
