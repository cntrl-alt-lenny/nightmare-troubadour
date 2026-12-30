#include "../game/ov020_values.h"
#include "../game/ov020_field.h"
#include "../game/ov020_ai_targets.h"

int Ov020_AiFindExchangeCard(int opponentPlayer) {
    Ov020Player *opponent = &DUEL.players[opponentPlayer & 1];
    unsigned int priority = 0;
    unsigned int count = opponent->handCount;
    unsigned int index;

    for (; priority < 25; priority++) {
        for (index = 0; index < count; index++) {
            if (gOv020_AiExchangeCardPriority[priority] == opponent->hand[index].id) {
                return index;
            }
        }
    }
    return -1;
}
