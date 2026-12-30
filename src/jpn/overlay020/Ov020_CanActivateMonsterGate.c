#include "../game/ov020_effect.h"
#include "../game/ov020_player_fields.h"

extern int Ov020_CountTributableMonstersExcept(int tributingPlayer, int excludeKey);

int Ov020_CanActivateMonsterGate(Ov020Effect *effect, Ov020Effect *unusedContext) {
    if (Ov020_CountTributableMonstersExcept(effect->player, -1) == 0) {
        return 0;
    }
    return gOv020_Duel_DeckCount[effect->player & 1].value != 0;
}
