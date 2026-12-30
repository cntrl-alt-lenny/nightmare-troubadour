#include "game/ov020_effect.h"

typedef struct {
    int unk0;
    u8 pad4[0x7c8];
} Unk_Player;

extern Unk_Player data_ov020_0228105c[];

int Ov020_CanActivateCorpseOfYataGarasu(Ov020Effect *effect) {
    return data_ov020_0228105c[effect->player & 1].unk0 != 0 ? 2 : 0;
}
