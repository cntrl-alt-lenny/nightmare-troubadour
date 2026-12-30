#include "game/main_shared.h"
#include "game/ov009_shared.h"

struct SoundEntry;

extern Main_02094c60 data_02094c60;

extern struct SoundEntry *Sound_PlayEffect(int sound, int slot, int value, int flags);
extern int func_020202fc(int, int);

int func_ov009_021b66ac(Ov009_021b6954 *self) {
    int keys = data_02094c60.unk44;
    int value = Script_GetSharedValue(0);

    if (self->unkC == 0 && !(value & 1)) {
        if (keys & 8) {
            Sound_PlayEffect(0x3a, -1, 0, 1);
            self->unk10 = 0;
            func_020202fc(0, value | 1);
        } else if (keys & 2) {
            Sound_PlayEffect(0x42, -1, 0, 1);
            self->unk10 = 1;
            func_020202fc(0, value | 1);
        }
    }
    if (self->unkC > 0) {
        self->unkC--;
    }
    return 1;
}
