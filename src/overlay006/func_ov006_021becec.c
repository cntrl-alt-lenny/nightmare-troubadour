#include "game/ov006_shared.h"
#include "game/script_player.h"

extern char data_020933c0[];

extern Script *func_0201f130(void *entry);

int func_ov006_021becec(Ov006_021c03f4 *self) {
    if (self->script == 0) {
        self->script = func_0201f130(data_020933c0);
        Script_Start(self->script);
    }
    ScriptObject_SetValue(Script_FindObject(self->script, 4, 0), 0, 1);
    ScriptObject_SetValue(Script_FindObject(self->script, 4, 2), 0, 1);
    ScriptObject_SetValue(Script_FindObject(self->script, 4, 1), 0, 1);
    ScriptObject_SetValue(Script_FindObject(self->script, 5, 1), 0, 1);
    return 1;
}
