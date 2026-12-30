#include "../game/ov020_field.h"
#include "../game/ov020_field_counts.h"

int Ov020_AiUsesChaosEmperorDragonEnvoyOfTheEnd(Ov020Effect *effect, Ov020Effect *unusedPrevious) {
    int opponent;
    int cardCount;
    int firstFieldCount = Ov020_CountFieldCardsIncludingBattle(0);

    cardCount = Ov020_CountFieldCardsIncludingBattle(1);
    opponent = (1 - effect->player) & 1;
    cardCount = firstFieldCount + cardCount + DUEL.players[0].handCount + DUEL.players[1].handCount;
    return DUEL.players[opponent].lifePoints <= cardCount * 300;
}
