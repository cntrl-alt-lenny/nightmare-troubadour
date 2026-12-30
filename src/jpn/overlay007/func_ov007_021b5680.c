#include "../game/script_player.h"
#include "../game/ov007_shared.h"

extern const u32 data_02069b00[];
extern const char data_ov007_021b6c3c[];

extern int Script_Start(Script *script);
extern void *Script_FindObject(Script *script, int type, int index);
extern void ScriptObject_SetValue(void *object, int index, int value);
extern int func_020200c8(int option, char *value);
extern int sprintf(char *dst, const char *fmt, ...);
extern int func_ov007_021b4d24(Ov007_021b8ecc *self);

int func_ov007_021b5680(Ov007_021b8ecc *self) {
    int i;
    void *object;
    char *path;

    if (self->script == 0) {
        self->script = func_0201ef40(data_02069b00);
        Script_Start(self->script);
    }
    for (i = 0; i < 10; i++) {
        self->unk68[i] = 0;
    }
    self->unk158 = 0;
    self->unk15C = 0;
    func_ov007_021b4f44(self);
    func_ov007_021b4e90(self);

    object = Script_FindObject(self->script, 3, 2);
    ScriptObject_SetValue(object, 3, (self->unk10 - 2) * 0x48);
    ScriptObject_SetValue(object, 4, self->unk14 == 0 ? 0x38 : -0x38);
    ScriptObject_SetValue(object, 5, 2);
    ScriptObject_SetValue(object, 0, 0x11);
    ScriptObject_SetValue(Script_FindObject(self->script, 3, 2), 0xb, 0);
    for (i = 0; i < 10; i++) {
        object = Script_FindObject(self->script, 3, i + 5);
        ScriptObject_SetValue(object, 2, self->unk40[i]);
        ScriptObject_SetValue(object, 3, (i % 5 - 2) * 0x48);
        ScriptObject_SetValue(object, 4, i / 5 == 0 ? 0x38 : -0x38);
        ScriptObject_SetValue(object, 5, 0);
        ScriptObject_SetValue(object, 0xc, i * 3);
        ScriptObject_SetValue(object, 0, 0x15);
        ScriptObject_SetValue(Script_FindObject(self->script, 3, i + 5), 0xb, 0x1f);
    }
    for (i = 0; i < 6; i++) {
        object = Script_FindObject(self->script, 3, i + 0xf);
        ScriptObject_SetValue(object, 2, i);
        ScriptObject_SetValue(object, 0, 0x101);
        ScriptObject_SetValue(Script_FindObject(self->script, 3, i + 0xf), 0xb, 0);
    }
    for (i = 0, path = self->unk90[0]; i < 6; i++, path += 0x20) {
        func_020200c8(i, path);
        path[0] = 0;
        sprintf(path, data_ov007_021b6c3c, i == 0 ? 0 : *(self->unk2C + i - 1));
    }
    self->unk1C = 0x3c;
    func_ov007_021b4dfc(self, 1);
    func_ov007_021b4d24(self);
    return 1;
}
