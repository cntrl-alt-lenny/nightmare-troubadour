#include "../game/main_shared.h"
#include "../game/ov003_shared.h"
#include "../game/script_player.h"
#include "../game/scene2d.h"

extern struct SoundEntry *func_0202d528(int sound, int slot, int value, int flags);

extern const char data_ov003_021b786c[];
extern int sprintf(char *dst, const char *fmt, ...);
extern int func_ov003_021b4fb4(Ov003_021bb224 *self);
extern int func_ov003_021b5580(Ov003_021bb224 *self);
extern int func_ov003_021b567c(Ov003_021bb224 *self);

int func_ov003_021b58f8(Ov003_021bb224 *self, int card) {
    char *name;

    if (self->unk80 != card) {
        self->unk80 = card;
        name = self->entries[0].unk0;
        sprintf(name, data_ov003_021b786c, self->unk70 == 0 ? self->unk80 : 0);
        ScriptObject_SetValue(Script_FindObject(self->unk4, 3, 2), 0, 0x40);
        func_ov003_021b567c(self);
        func_ov003_021b5580(self);
        if (self->unk70 == 0) {
            if (self->unk64 != 0) {
                func_ov003_021b53d8(self, 0);
            }
            func_ov003_021b4fb4(self);
        } else {
            self->unk90 = 0;
        }
    } else if (self->unk90 != 0 && (data_02093340.unk44 & 0x300)) {
        func_0202d528(0x35, -1, 0, 1);
        if (self->unk70 == 0 && self->unk64 != 0) {
            func_ov003_021b53d8(self, 1);
        }
    }
    return 1;
}
