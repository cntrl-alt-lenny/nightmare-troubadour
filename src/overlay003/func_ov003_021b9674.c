#include "game/ov003_shared.h"
#include "game/script_player.h"

extern char data_0208c170[];

extern Script *func_0201f130(void *entry);

int func_ov003_021b9674(Ov003_021bb3a8 *holder) {
    holder->script = func_0201f130(data_0208c170);
    Script_Start(holder->script);
    ScriptObject_SetValue(Script_FindObject(holder->script, 4, 0), 0, 1);
    ScriptObject_SetValue(Script_FindObject(holder->script, 4, 1), 0, 1);
    ScriptObject_SetValue(Script_FindObject(holder->script, 5, 0), 0, 1);
    return 1;
}
