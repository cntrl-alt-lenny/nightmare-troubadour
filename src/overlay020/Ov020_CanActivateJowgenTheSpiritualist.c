#include "game/ov020_effect.h"

typedef struct {
    u32 unk0;
    u8 pad4[0x7c8];
} UnkCount;

extern UnkCount data_ov020_02281058[];
extern int Ov020_CountActiveCards(int id);

int Ov020_CanActivateJowgenTheSpiritualist(Ov020Effect *effect) {
    if (data_ov020_02281058[effect->player & 1].unk0 == 0) {
        return 0;
    }
    return Ov020_CountActiveCards(0x1332) <= 0;
}
