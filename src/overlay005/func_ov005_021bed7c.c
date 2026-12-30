#include "game/main_shared.h"
#include "game/ov005_shared.h"
#include "game/script_player.h"

extern char data_0208dbe0[];
extern Main_02096fa8 data_02096fa8;
extern int data_ov005_021c0730[];
extern int data_ov005_021c0748[];

extern Script *func_0201f130(void *entry);
extern int func_020202b8(int index, char *text);
extern int func_ov005_021beb4c(Ov005_021c0a94 *arg0, int show);
extern int func_ov005_021bea54(Ov005_021c0a94 *arg0);

int func_ov005_021bed7c(Ov005_021c0a94 *arg0) {
    int language;
    int i;
    void *object;

    if (arg0->script == 0) {
        arg0->script = func_0201f130(data_0208dbe0);
        Script_Start(arg0->script);
    }
    language = data_02096fa8.language;
    ScriptObject_SetValue(Script_FindObject(arg0->script, 5, 1), 0, 1);
    for (i = 0; i < 5; i++) {
        object = Script_FindObject(arg0->script, 5, i + 2);
        ScriptObject_SetValue(object, 2, i + 0x20);
        ScriptObject_SetValue(object, 3, 0x10);
        ScriptObject_SetValue(object, 4, i * 0x18 + 0x27);
        ScriptObject_SetValue(object, 15, 0);
        ScriptObject_SetValue(object, 16, 1);
        ScriptObject_SetValue(object, 0, 0xb0);
    }
    for (i = 0; i < 5; i++) {
        object = Script_FindObject(arg0->script, 5, i + 7);
        ScriptObject_SetValue(object, 2, i);
        ScriptObject_SetValue(object, 3, data_ov005_021c0748[language] + 0x20);
        ScriptObject_SetValue(object, 4, i * 0x18 + 0x1b);
        ScriptObject_SetValue(object, 15, 0);
        ScriptObject_SetValue(object, 16, 1);
        ScriptObject_SetValue(object, 12, data_ov005_021c0730[language]);
        ScriptObject_SetValue(object, 13, 0);
        ScriptObject_SetValue(object, 0, 0x70);
    }
    for (i = 0; i < 5; i++) {
        char *text = arg0->unkc[i];

        text[0] = 0;
        func_020202b8(i + 0x20, text);
    }
    func_ov005_021beb4c(arg0, 1);
    func_ov005_021bea54(arg0);
    return 1;
}
