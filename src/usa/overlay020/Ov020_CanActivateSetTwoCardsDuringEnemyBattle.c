#include "../game/ov020_effect.h"
#include "../game/ov020_player_fields.h"
#include "../game/ov020_turn_view.h"

extern int Ov020_CountFreeMonsterZonesFor(const void *unusedEffect, int player);
extern int Ov020_CanSpecialSummon(int player);

int Ov020_CanActivateSetTwoCardsDuringEnemyBattle(Ov020Effect *effect, Ov020Effect *unusedPrevious) {
    if (data_ov020_0227fc6c.turnPlayer == effect->player) {
        return 0;
    }
    if (data_ov020_0227fc6c.phase != 3) {
        return 0;
    }
    if (Ov020_CountFreeMonsterZonesFor(effect, effect->player) < 2) {
        return 0;
    }
    if (gOv020_Duel_DeckCount[effect->player & 1].value < 2) {
        return 0;
    }
    return Ov020_CanSpecialSummon(effect->player) != 0;
}
