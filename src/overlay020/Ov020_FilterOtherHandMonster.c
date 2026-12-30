#include "game/ov020_field.h"
#include "game/ov020_turn.h"
#include "game/ov020_battle.h"
#include "game/card_text.h"
#include "game/ov020_selection.h"

int Ov020_FilterOtherHandMonster(int player, int area, int index) {
    int cardId;
    if (player != DUEL.requestPlayer && area == HAND) {
        cardId = DUEL.players[player & 1].hand[index].id;
        if (Card_IsMonster(cardId)) {
            return PICK_TARGET_MASK;
        }
    }
    return 0;
}
