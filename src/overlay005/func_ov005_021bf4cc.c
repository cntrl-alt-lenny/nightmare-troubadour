#include "game/ov005_shared.h"
#include "game/script_player.h"

extern char data_0208dee0[];
extern const short gSinCosTable[];
extern Ov005_021c0ef4 data_ov005_021c0ef4;

extern Script *func_0201f130(void *entry);
extern int func_020202b8(int index, char *text);
extern int func_ov005_021bfd54(Ov005_021c0ef4 *self, int arg1, int arg2);

int func_ov005_021bf4cc(Ov005_021bf1e8 *self) {
    int i;
    void *object;

    self->script = func_0201f130(data_0208dee0);
    Script_Start(self->script);
    ScriptObject_SetValue(Script_FindObject(self->script, 4, 0), 0, 1);
    for (i = 0; i < self->unk36c; i++) {
        object = Script_FindObject(self->script, 3, i + 2);
        ScriptObject_SetValue(object, 2, i + 5);
        ScriptObject_SetValue(object, 3,
            gSinCosTable[((i * 0x10000 / self->unk36c) >> 4) * 2] * 0x98 >> 12);
        ScriptObject_SetValue(object, 4, 100);
        ScriptObject_SetValue(object, 5,
            gSinCosTable[((i * 0x10000 / self->unk36c) >> 4) * 2 + 1] * 0x98 >> 12);
        ScriptObject_SetValue(object, 14, i);
        ScriptObject_SetValue(object, 0, 1);
    }
    ScriptObject_SetValue(Script_FindObject(self->script, 3, 0x16), 2, 0x19);
    ScriptObject_SetValue(Script_FindObject(self->script, 3, 0x17), 2, 0x1a);
    for (i = 0; i < 20; i++) {
        func_020202b8(i + 5, self->unkc[i]);
    }
    for (i = 0; i < 6; i++) {
        char *text = self->unk2ac[i];

        text[0] = 0;
        func_020202b8(i + 0x1a, text);
    }
    self->unk28c[0] = 0;
    func_020202b8(0x19, self->unk28c);
    func_ov005_021bfd54(&data_ov005_021c0ef4, self->unk378, 0);
    return 1;
}
