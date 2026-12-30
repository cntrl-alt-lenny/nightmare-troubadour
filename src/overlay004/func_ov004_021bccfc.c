#include "game/ov004_shared.h"
#include "game/save.h"

typedef struct {
    Script *script;
} Unk021bccfc;

extern char data_020911a0[];
extern int data_ov004_021be4e0[];

extern Script *func_0201f130(void *entry);

int func_ov004_021bccfc(Unk021bccfc *self) {
    int language;
    void *object;
    int i;
    int j;

    self->script = func_0201f130(data_020911a0);
    Script_Start(self->script);
    language = gSave.language;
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
