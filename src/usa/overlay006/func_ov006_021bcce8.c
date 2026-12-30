#include "../game/ov006_shared.h"
#include "../game/script_player.h"

extern int func_ov006_021bcbd0(Ov006_021c03f4 *self);
extern int func_ov006_021bca78(Ov006_021c03f4 *self, int show);
extern int func_ov006_021bc9dc(Ov006_021c03f4 *self);
extern int func_ov006_021bcbc8(void *self);
extern int func_ov006_021bcc78(Ov006_021c03f4 *self, int arg1);
extern int func_ov006_021bc79c(Ov006_021c03f4 *self, int arg1);
extern int func_ov006_021bcadc(Ov006_021c03f4 *self);

int func_ov006_021bcce8(Ov006_021c03f4 *self) {
    int shared = Script_GetSharedValue(0);

    switch (self->unk4) {
    case 0:
        if (self->unk8 == 3) {
            func_ov006_021bcbd0(self);
            func_ov006_021bca78(self, 0);
            func_ov006_021bc9dc(self);
            self->unk4 = 1;
            self->unk8 = 0;
        }
        break;
    case 1:
        func_ov006_021bcbc8(self);
        if (self->unk8 == 2) {
            func_ov006_021bcc78(self, self->unk54);
        } else if (self->unk8 == 3) {
            func_ov006_021bca78(self, 1);
        }
        if (shared & 2) {
            func_ov006_021bca78(self, 0);
            func_ov006_021bc79c(self, 0);
            self->unk4 = 2;
            self->unk8 = 0;
        }
        break;
    case 2:
        func_ov006_021bcadc(self);
        if (self->unk8 == 3) {
            func_ov006_021bca78(self, 1);
        }
        if (self->unk8 >= 30) {
            int value = self->unk10 != 0 ? 1 : 0;

            ScriptObject_SetValue(Script_FindObject(self->script, 5, 0), 0, value);
            self->unk14 = 0;
            self->unk4 = 3;
            self->unk8 = 0;
        }
        break;
    case 3:
        func_ov006_021bcadc(self);
        if (!(shared & 2)) {
            ScriptObject_SetValue(Script_FindObject(self->script, 5, 0), 0, 0);
            self->unk4 = 4;
            self->unk8 = 0;
        }
        break;
    case 4:
        func_ov006_021bcadc(self);
        if (self->unk8 >= 30) {
            func_ov006_021bca78(self, 0);
            self->unk4 = 1;
            self->unk8 = 0;
        }
        break;
    case 5:
        return 0;
    }
    self->unk8++;
    return 1;
}
