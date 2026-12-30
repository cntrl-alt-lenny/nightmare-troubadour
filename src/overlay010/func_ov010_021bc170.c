#include "game/main_shared.h"
#include "game/ov010_shared.h"
#include "game/script_player.h"

extern Main_02096fa8 data_02096fa8;
extern int data_ov010_021bfa20[];

int func_ov010_021bc170(Ov010_021bbeb0 *arg0) {
    void *object;
    int value;
    int language = data_02096fa8.language;

    object = Script_FindObject(arg0->script, 5, 1);
    if (data_ov010_021bfa20[language] >= 0) {
        value = 0x321;
        ScriptObject_SetValue(object, 3, 0);
        ScriptObject_SetValue(object, 4, 0);
        ScriptObject_SetValue(object, 0x11, 2);
        ScriptObject_SetValue(object, 0x12, 0);
        ScriptObject_SetValue(object, 0xc, data_ov010_021bfa20[language]);
        ScriptObject_SetValue(object, 0xd, 0);
    } else {
        value = 0;
    }
    ScriptObject_SetValue(object, 0, value);
    return 1;
}
