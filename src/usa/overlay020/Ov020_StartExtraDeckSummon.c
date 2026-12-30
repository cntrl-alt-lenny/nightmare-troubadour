#include "../game/ov020_duel.h"
#include "../game/ov020_turn_view.h"

extern int Ov020_FindInExtraDeckByName(int player, int cardId);
extern int Ov020_StartSelectedSummon(int a, int b, int c);

int Ov020_StartExtraDeckSummon(int player, int cardId) {
    Ov020Player *state = &gOv020_Duel.players[player & 1];

    data_ov020_0227fc6c.selectedPlayer = player;
    data_ov020_0227fc6c.selectedCopy = state->extra[Ov020_FindInExtraDeckByName(player, cardId)].player
            + (state->extra[Ov020_FindInExtraDeckByName(player, cardId)].index << 1);
    Ov020_StartSelectedSummon(1, 1, 0);
    return 0;
}
