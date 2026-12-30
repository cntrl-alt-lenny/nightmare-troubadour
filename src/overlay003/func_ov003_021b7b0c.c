#include "game/main_shared.h"
#include "game/ov003_shared.h"
#include "game/script_player.h"

extern const char data_ov003_021b9aec[];
extern Main_02094c60 data_02094c60;
extern int sprintf(char *dst, const char *fmt, ...);
extern struct SoundEntry *Sound_PlayEffect(int sound, int slot, int value, int flags);
extern int func_ov003_021b7154(Ov003_021bb224 *self);
extern int func_ov003_021b7570(Ov003_021bb224 *self, int);
extern int func_ov003_021b7794(Ov003_021bb224 *self);
extern int func_ov003_021b7890(Ov003_021bb224 *self);

int func_ov003_021b7b0c(Ov003_021bb224 *self, int card) {
    char *name;

    if (self->unk80 != card) {
        self->unk80 = card;
        name = self->unkC;
        sprintf(name, data_ov003_021b9aec, self->unk70 == 0 ? self->unk80 : 0);
        ScriptObject_SetValue(Script_FindObject(self->unk4, 3, 2), 0, 0x40);
        func_ov003_021b7890(self);
        func_ov003_021b7794(self);
        if (self->unk70 == 0) {
            if (self->unk64 != 0) {
                func_ov003_021b7570(self, 0);
            }
            func_ov003_021b7154(self);
        } else {
            self->unk90 = 0;
        }
    } else if (self->unk90 != 0 && (data_02094c60.unk44 & 0x300)) {
        Sound_PlayEffect(0x35, -1, 0, 1);
        if (self->unk70 == 0 && self->unk64 != 0) {
            func_ov003_021b7570(self, 1);
        }
    }
    return 1;
}
