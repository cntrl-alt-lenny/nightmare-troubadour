#include "game/ov004_shared.h"
#include "game/script_player.h"

extern char data_02091c70[];

extern Script *func_0201f130(void *entry);
extern int func_ov004_021bd990(Ov004_021bd310 *self, int index);

int func_ov004_021bd7c8(Ov004_021bd310 *self) {
    int i;
    void *object;

    self->script = func_0201f130(data_02091c70);
    Script_Start(self->script);
    ScriptObject_SetValue(Script_FindObject(self->script, 4, 0), 0, 1);
    ScriptObject_SetValue(Script_FindObject(self->script, 4, 1), 0, 1);
    ScriptObject_SetValue(Script_FindObject(self->script, 5, 0), 0, 1);
    ScriptObject_SetValue(Script_FindObject(self->script, 5, 1), 0, 1);
    for (i = 0; i < 8; i++) {
        object = Script_FindObject(self->script, 5, i + 2);
        ScriptObject_SetValue(object, 2, i);
        ScriptObject_SetValue(object, 3, i * 0x1b + 0x15);
        ScriptObject_SetValue(object, 4, 0x68);
        ScriptObject_SetValue(object, 0, 1);
    }
    for (i = 0; i < 8; i++) {
        object = Script_FindObject(self->script, 5, i + 10);
        ScriptObject_SetValue(object, 2, i);
        ScriptObject_SetValue(object, 3, i * 0x1b + 0x16);
        ScriptObject_SetValue(object, 4, 0x76);
        ScriptObject_SetValue(object, 0, 1);
    }
    func_ov004_021bd990(self, self->unkC);
    return 1;
}
