#include "../game/ov020_effect.h"
#include "../game/ov020_player_fields.h"
#include "../game/ov020_duel.h"

int func_ov020_0224a278(Ov020Effect *effect, Ov020Effect *unusedPrevious) {
    int opponent = 1 - effect->player;
    int count = gOv020_Duel_GraveCount[opponent & 1].value;

    if (count >= 10) {
        return 1;
    }
    return gOv020_Duel.players[opponent & 1].lifePoints <= count * 100;
}
