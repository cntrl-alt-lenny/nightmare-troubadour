#include "game/ov020_effect.h"

typedef struct {
    u32 unk0;
    u8 pad4[0x7c8];
} Unk_Player;

extern Unk_Player data_ov020_02281068[];

int Ov020_CanActivateChaosEnd(Ov020Effect *effect) {
    return data_ov020_02281068[effect->player & 1].unk0 >= 7;
}
