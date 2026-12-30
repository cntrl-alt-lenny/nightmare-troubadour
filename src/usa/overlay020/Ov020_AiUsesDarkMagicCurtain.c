#include "../game/ov020_field.h"
#include "../game/ov020_list_actions.h"

int Ov020_AiUsesDarkMagicCurtain(Ov020Effect *effect, Ov020Effect *unusedPrevious) {
    int lifePoints = DUEL.players[effect->player & 1].lifePoints;

    if (lifePoints > 4000) {
        return 0;
    }
    return Ov020_CountListableCards(effect->player, effect->id, 0) > 0;
}
