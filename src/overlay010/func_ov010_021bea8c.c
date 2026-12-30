#include "game/main_shared.h"
#include "game/ov010_shared.h"
#include "game/script_player.h"

extern char data_0208fac0[];
extern Main_02096fa8 data_02096fa8;

extern Script *func_0201f130(void *entry);
extern int func_020202fc(int index, int value);

int func_ov010_021bea8c(Ov010_021bea8c *holder) {
    if (holder->script == 0) {
        holder->script = func_0201f130(data_0208fac0);
        Script_Start(holder->script);
    }
    ScriptObject_SetValue(Script_FindObject(holder->script, 4, 0), 0, 1);
    func_020202fc(2, data_02096fa8.language);
    return 1;
}
