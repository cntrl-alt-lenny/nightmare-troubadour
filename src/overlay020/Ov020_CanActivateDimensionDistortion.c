#include "game/ov020_effect.h"

typedef struct {
    u32 unk0;
    u8 pad4[0x7c8];
} Unk_Player;

extern Unk_Player data_ov020_02281060[];
extern int Ov020_CanActivateSpecialSummonFromList(Ov020Effect *effect, Ov020Effect *unusedContext);

int Ov020_CanActivateDimensionDistortion(Ov020Effect *effect, Ov020Effect *previous) {
    if (data_ov020_02281060[effect->player & 1].unk0 != 0) {
        return 0;
    }
    return Ov020_CanActivateSpecialSummonFromList(effect, previous);
}
