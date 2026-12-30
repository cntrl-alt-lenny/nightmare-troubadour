#include "../game/ov003_shared.h"
#include "../game/script_player.h"

extern const u32 data_0208ae20[];

int func_ov003_021b7428(Ov003_021bb3a8 *holder) {
    holder->script = func_0201ef40(data_0208ae20);
    Script_Start(holder->script);
    ScriptObject_SetValue(Script_FindObject(holder->script, 4, 0), 0, 1);
    ScriptObject_SetValue(Script_FindObject(holder->script, 4, 1), 0, 1);
    ScriptObject_SetValue(Script_FindObject(holder->script, 5, 0), 0, 1);
    return 1;
}
