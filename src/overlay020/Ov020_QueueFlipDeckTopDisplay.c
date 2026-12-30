#include "game/ov020_queue.h"
#include "game/ov020_duel.h"
#include "game/ov020_command_ids.h"

#include "ov020_core.h"

/* Only queue the display if the deck contains a card. */
void Ov020_QueueFlipDeckTopDisplay(int player) {
    if (gOv020_Duel.players[player & 1].deckCount == 0)
        return;
    Ov020_QueueCommand((u16)((player ? DUEL_CMD_PLAYER_BIT : 0) | DUEL_CMD_FLIP_DECK_TOP_DISPLAY),
            0xD, 0, 0);
}
