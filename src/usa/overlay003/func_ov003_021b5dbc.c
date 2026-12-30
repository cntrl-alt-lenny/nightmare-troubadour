#include <nitro/mi.h>
#include "../game/ov003_shared.h"
#include "../game/script_player.h"

extern const u32 data_02086bc0[];
extern const u32 data_020869d0[];
extern const char data_ov003_021b7a4c[];
extern const char data_ov003_021b7a60[];
extern int Script_Start(Script *script);
extern int func_02020110(int option, char *value);
extern int sprintf(char *dst, const char *fmt, ...);
extern void *Script_FindObject(Script *script, int type, int index);
extern void ScriptObject_SetValue(void *object, int index, int value);

int func_ov003_021b5dbc(Ov003_021bb224 *self, int mode) {
    int i;
    void *object;
    int flags;

    MI_CpuClear32(&data_ov003_021b9184, 0xe0);
    self->unk88 = 0x100;
    self->unkd8 = 0x1f;
    self->unk8 = 0;
    self->unk64 = 1;
    self->unk68 = 1;
    self->unk6C = 1;
    self->unk78 = 0;
    if (mode == 1) {
        self->unk60 = 0;
        self->unk74 = 1;
    } else {
        self->unk60 = 1;
        self->unk74 = 0;
    }
    if (self->unk74) {
        self->unk0 = func_0201ef88(data_02086bc0);
        Script_Start(self->unk0);
    }
    self->unk4 = func_0201ef88(data_020869d0);
    Script_Start(self->unk4);
    for (i = 0; i < 2; i++) {
        Ov003_021b6be8PartC *entry = &self->entries[i];
        entry->unk0[0] = 0;
        entry->unk20 = -1;
        entry->unk24 = 0;
        func_02020110(i, entry->unk0);
    }
    self->unk5C = -1;
    self->unk80 = 0;
    sprintf(self->entries[0].unk0, data_ov003_021b7a4c, self->unk80);
    sprintf(self->entries[1].unk0, data_ov003_021b7a60);

    object = Script_FindObject(self->unk4, 3, 0);
    flags = 1;
    if (self->unk60) {
        flags |= 8;
    }
    if (self->unk64) {
        flags |= 0x10;
    }
    ScriptObject_SetValue(object, 0xb, self->unkd8);
    ScriptObject_SetValue(object, 0, flags);

    object = Script_FindObject(self->unk4, 3, 1);
    flags = 1;
    if (self->unk60) {
        flags |= 8;
    }
    if (mode == 2) {
        flags |= 0x20;
    }
    ScriptObject_SetValue(object, 0xb, self->unkd8);
    ScriptObject_SetValue(object, 0, flags);

    object = Script_FindObject(self->unk4, 3, 2);
    ScriptObject_SetValue(object, 2, 0);
    object = Script_FindObject(self->unk4, 3, 3);
    ScriptObject_SetValue(object, 2, 1);
    return 1;
}
