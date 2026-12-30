#include "game/save.h"

typedef struct Script Script;

typedef struct {
    Script *script;
} ScriptHolder;

extern char data_0208c6f0[];

extern Script *func_0201f130(void *entry);
extern int Script_Start(Script *script);
extern void *Script_FindObject(Script *script, int type, int index);
extern void ScriptObject_SetValue(void *object, int index, int value);
extern int func_020202fc(int, int);

int func_ov008_021b6b60(ScriptHolder *holder) {
    int i;

    holder->script = func_0201f130(data_0208c6f0);
    Script_Start(holder->script);
    for (i = 0; i < 6; i++) {
        ScriptObject_SetValue(Script_FindObject(holder->script, 4, i), 0, 1);
    }
    func_020202fc(2, gSave.language);
    return 1;
}
