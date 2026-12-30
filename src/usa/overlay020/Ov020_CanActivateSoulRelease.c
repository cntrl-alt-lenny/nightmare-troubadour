#include "../game/ov020_duel.h"
#include "../game/ov020_effect.h"

extern int func_ov020_021c7c78(int player);
extern int Ov020_SlotHasEffect(int player, int slot, int effectId);
extern int Ov020_CountMonsters(int player);

int Ov020_CanActivateSoulRelease(Ov020Effect *effect, Ov020Effect *unusedContext) {
    if (func_ov020_021c7c78(effect->player) == 0) {
        return 0;
    }
    if (Ov020_SlotHasEffect(effect->player, 11, 0x14a0) != 0) {
        return Ov020_CountMonsters(effect->player) > 0;
    }
    if (gOv020_Duel.players[0].graveCount != 0) {
        return 1;
    }
    return gOv020_Duel.players[1].graveCount != 0;
}
