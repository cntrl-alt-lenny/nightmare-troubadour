#include "game/script_player.h"
#include "game/ov010_shared.h"

typedef struct {
    Script *unk0;
    char pad4[0x10];
    int unk14;
    char pad18[0x4];
    int unk1c;
    char pad20[0x50];
    int unk70;
    int unk74;
    char pad78[0x8];
    int unk80;
} Unk021bf370;

extern int func_ov010_021bf118(Unk021bf370 *self);
extern int func_ov010_021beff4(Unk021bf370 *self);
extern int func_ov010_021bec68(Unk021bf370 *self);
extern int func_ov010_021beeac(Unk021bf370 *self, int value);

int func_ov010_021bf370(Ov010_021bf204 *record, int value) {
    Unk021bf370 *self = (Unk021bf370 *)record;
    void *object;
    int flags;

    if (self->unk1c != value || self->unk80 == 0) {
        self->unk1c = value;
        if (self->unk80 == 0) {
            func_ov010_021bf118(self);
            self->unk80 = 1;
        }
        func_ov010_021beff4(self);
        func_ov010_021bec68(self);
        if (self->unk74 != 0) {
            func_ov010_021beeac(self, 0);
        }
    }
    if (self->unk0 == 0) {
        return 1;
    }

    object = Script_FindObject(self->unk0, 3, 0);
    flags = 1;
    if (self->unk70 != 0) {
        flags |= 8;
    }
    if (self->unk74 != 0) {
        flags |= 0x10;
    }
    ScriptObject_SetValue(object, 0xb, self->unk14);
    ScriptObject_SetValue(object, 0, flags);

    object = Script_FindObject(self->unk0, 3, 1);
    flags = value > 0 ? 1 : 0;
    if (self->unk70 != 0) {
        flags |= 8;
    }
    ScriptObject_SetValue(object, 0xb, self->unk14);
    ScriptObject_SetValue(object, 0, flags);

    object = Script_FindObject(self->unk0, 3, 2);
    flags = value > 0 ? 0x401 : 0;
    ScriptObject_SetValue(object, 2, 0);
    ScriptObject_SetValue(object, 0, flags);
    return 1;
}
