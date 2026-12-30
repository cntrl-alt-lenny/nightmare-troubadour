#include "game/ov020_effect.h"

typedef struct {
    u32 unk0;
    u8 pad4[0x7c8];
} Unk_Player;

extern Unk_Player gOv020_Duel_GraveCount[];
extern int Ov020_CanActivateSpecialSummonFromList(Ov020Effect *effect, Ov020Effect *unusedContext);

int Ov020_CanActivateDimensionDistortion(Ov020Effect *effect, Ov020Effect *previous) {
    if (gOv020_Duel_GraveCount[effect->player & 1].unk0 != 0) {
        return 0;
    }
    return Ov020_CanActivateSpecialSummonFromList(effect, previous);
}
