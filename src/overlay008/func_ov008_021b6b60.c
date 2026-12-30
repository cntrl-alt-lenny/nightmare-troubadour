#include "game/main_shared.h"
#include "game/ov008_shared.h"
#include "game/script_player.h"

extern char data_0208c6f0[];
extern Main_02096fa8 data_02096fa8;

extern Script *func_0201f130(void *entry);
extern int func_020202fc(int, int);

int func_ov008_021b6b60(Ov008_021b6980 *holder) {
    int i;

    holder->script = func_0201f130(data_0208c6f0);
    Script_Start(holder->script);
    for (i = 0; i < 6; i++) {
        ScriptObject_SetValue(Script_FindObject(holder->script, 4, i), 0, 1);
    }
    func_020202fc(2, data_02096fa8.language);
    return 1;
}
