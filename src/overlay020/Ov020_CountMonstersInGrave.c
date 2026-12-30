#include "game/ov020_field.h"
#include "game/card_text.h"
#include "game/ov020_card_search.h"

int Ov020_CountMonstersInGrave(int player) {
    u32 i = 0;
    int count = 0;

    for (; i < DUEL.players[player & 1].graveCount; i++) {
        if (Card_IsMonster(DUEL.players[player & 1].grave[i].id) != 0) {
            count++;
        }
    }
    return count;
}
