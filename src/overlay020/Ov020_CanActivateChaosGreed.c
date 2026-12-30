#include "game/ov020_effect.h"

typedef struct {
    u32 unk0;
    u8 pad4[0x7c8];
} Unk_Player;

extern Unk_Player data_ov020_02281068[];
extern Unk_Player data_ov020_02281060[];
extern Unk_Player data_ov020_0228105c[];

int Ov020_CanActivateChaosGreed(Ov020Effect *effect) {
    int result = 0;
    int ready = 0;
    int player = effect->player & 1;

    if (data_ov020_02281068[player].unk0 >= 4 && data_ov020_02281060[player].unk0 == 0) {
        ready = 1;
    }
    if (ready && data_ov020_0228105c[player].unk0 >= 2) {
        result = 1;
    }
    return result;
}
