#include "game/ov020_areas.h"
#include "game/ov020_field.h"
#include "game/ov020_turn.h"
#include "game/ov020_list_actions.h"
#include "game/ov020_prompt.h"

int Ov020_RunShowOtherDeckRequest(int player) {
    int opponent;

    if (PLAYER_TYPE[player] == COMPUTER_PLAYER) {
        return 1;
    }
    opponent = 1 - player;
    if (DUEL.players[opponent & 1].deckCount == 0) {
        return 1;
    }
    switch (DUEL.requestState) {
    case 0:
        Ov020_ShowPrompt(player, 0xf9);
        DUEL.requestState++;
        return 0;
    case 1:
        Ov020_OpenCardList(opponent, 2, -1, DECK);
        DUEL.requestState++;
        return 0;
    }
    return 1;
}
