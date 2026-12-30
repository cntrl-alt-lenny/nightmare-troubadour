#include "../game/ov005_shared.h"
#include "../game/script_player.h"
#include "../game/angle_tables.h"

extern const u32 data_0208c990[];

extern int func_02020110(int option, char *value);

int func_ov005_021bd3b0(Ov005_021bf1e8 *self) {
    int i;
    void *object;

    self->script = func_0201ef88(data_0208c990);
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
        func_02020110(i + 5, self->unkc[i]);
    }
    for (i = 0; i < 6; i++) {
        char *text = self->unk2ac[i];

        text[0] = 0;
        func_02020110(i + 0x1a, text);
    }
    self->unk28c[0] = 0;
    func_02020110(0x19, self->unk28c);
    func_ov005_021bdc08(&data_ov005_021bed54, self->unk378, 0);
    return 1;
}
