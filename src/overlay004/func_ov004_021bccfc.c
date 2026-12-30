#include "game/main_shared.h"
#include "game/ov004_shared.h"
#include "game/script_player.h"

extern char data_020911a0[];
extern Main_02096fa8 data_02096fa8;
extern int data_ov004_021be4e0[];
extern Ov004_021be730 data_ov004_021be730[][5];

extern Script *func_0201f130(void *entry);

int func_ov004_021bccfc(Ov004_021bb7d0 *self) {
    int language;
    void *object;
    int i;
    int j;

    self->script = func_0201f130(data_020911a0);
    Script_Start(self->script);
    language = data_02096fa8.language;
    ScriptObject_SetValue(Script_FindObject(self->script, 4, 0), 0, 1);
    object = Script_FindObject(self->script, 5, 0);
    ScriptObject_SetValue(object, 3, 200);
    ScriptObject_SetValue(object, 4, 128);
    ScriptObject_SetValue(object, 12, data_ov004_021be4e0[language]);
    ScriptObject_SetValue(object, 0, 7);
    for (i = 0; i < 4; i++) {
        for (j = 0; j < 5; j++) {
            if (data_ov004_021be730[i][j].unk4 >= 0) {
                object = Script_FindObject(self->script, 5, data_ov004_021be730[i][j].unk4 + 2);
                ScriptObject_SetValue(object, 3, data_ov004_021be730[i][j].unk0);
                ScriptObject_SetValue(object, 4, data_ov004_021be730[i][j].unk2 + 1);
                ScriptObject_SetValue(object, 12,
                    data_ov004_021be730[i][j].unk10 == 10 ? 13 : data_ov004_021be730[i][j].unk8);
                ScriptObject_SetValue(object, 0, 7);
            }
        }
    }
    return 1;
}
