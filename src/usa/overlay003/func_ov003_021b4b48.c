#include "../game/ov003_shared.h"
#include "../game/script_player.h"

extern const u32 data_02086e10[];
extern const char data_ov003_021b78f0[];

extern int func_02020110(int option, char *value);
extern u32 Card_GetId(int index);
extern int sprintf(char *dst, const char *fmt, ...);

int func_ov003_021b4b48(Ov003_021b6be8 *self) {
    int i;
    int j;
    int index;
    void *object;

    self->unk0 = func_0201ef88(data_02086e10);
    Script_Start(self->unk0);
    for (i = 0; i < 7; i++) {
        for (j = 0; j < 10; j++) {
            Ov003_021b6be8PartC *entry;

            index = i * 10 + j;
            entry = &self->unkC[index];
            entry->unk0[0] = 0;
            entry->unk20 = -1;
            entry->unk24 = 0;
            func_02020110(index + 1, entry->unk0);
            entry->unk20 = index + 1 < 0x434 ? Card_GetId(index + 1) : 0;
            sprintf(entry->unk0, data_ov003_021b78f0, entry->unk20);
        }
    }

    ScriptObject_SetValue(Script_FindObject(self->unk0, 4, 0), 0, 1);
    object = Script_FindObject(self->unk0, 5, 0);
    ScriptObject_SetValue(object, 3, self->unkAFC * 20 + 0x26);
    ScriptObject_SetValue(object, 4, self->unkB00 * 32 + 0x10);
    ScriptObject_SetValue(object, 0, 0x81);
    ScriptObject_SetValue(Script_FindObject(self->unk0, 5, 1), 0, 1);

    for (i = 0; i < 7; i++) {
        int flags = 0;

        if (i < 6) {
            flags |= 0xc1;
        }
        for (j = 0; j < 10; j++) {
            index = i * 10 + j;
            object = Script_FindObject(self->unk0, 5, index + 2);
            ScriptObject_SetValue(object, 2, index + 1);
            ScriptObject_SetValue(object, 3, j * 20 + 0x26);
            ScriptObject_SetValue(object, 4, i * 32 + 0x10);
            ScriptObject_SetValue(object, 0, flags);
        }
    }

    func_ov003_021b5a6c((Ov003_021bb224 *)&data_ov003_021b9184, self->unkC[(self->unkB04 + self->unkB00) * 10 + self->unkAFC].unk20);
    return 1;
}
