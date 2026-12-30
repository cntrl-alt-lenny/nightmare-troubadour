#include "../game/ov007_shared.h"

typedef struct Script Script;

extern void *Script_FindObject(Script *script, int type, int index);
extern int ScriptObject_GetValueThunk(void *object, int index);
extern void ScriptObject_SetValue(void *object, int index, int value);

int func_ov007_021b50d8(Ov007_021b8ecc *arg0) {
    void *object;
    int flags;

    object = Script_FindObject(arg0->script, 3, (arg0->unk14 + 1) * 5 + arg0->unk10);
    flags = ScriptObject_GetValueThunk(object, 0) | 0x82;
    ScriptObject_SetValue(object, 0, flags);
    return 1;
}
