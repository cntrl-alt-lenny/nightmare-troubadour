#include "game/save.h"

typedef struct Script Script;

typedef struct {
    Script *script;
} ScriptHolder;

extern char data_0208fac0[];

extern Script *func_0201f130(void *entry);
extern int Script_Start(Script *script);
extern void *Script_FindObject(Script *script, int type, int index);
extern void ScriptObject_SetValue(void *object, int index, int value);
extern int func_020202fc(int index, int value);

int func_ov010_021bea8c(ScriptHolder *holder) {
    if (holder->script == 0) {
        holder->script = func_0201f130(data_0208fac0);
        Script_Start(holder->script);
    }
    ScriptObject_SetValue(Script_FindObject(holder->script, 4, 0), 0, 1);
    func_020202fc(2, gSave.language);
    return 1;
}
