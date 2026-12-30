#include "game/ov020_player_fields.h"
#include "game/ov020_turn_view.h"
#include "game/ov020_areas.h"
#include "game/ov020_field.h"
#include "game/ov020_command.h"
#include "game/ov020_screen.h"
#include "game/ov020_piles.h"
#include "game/ov020_queue_moves.h"

#include "game/ov020_screen_command.h"

/* A and B of the command are the two halves of the random seed for the shuffle. */
void Ov020_CommandDeckShuffle(void) {
    int player;
    int step;
    unsigned int seedLow;
    unsigned int seedHigh;
    unsigned int seed;

    player = COMMAND_PLAYER;
    seedLow = COMMAND.a;
    seedHigh = COMMAND.b;
    step = COMMAND_QUEUE.step;
    seed = seedLow | (seedHigh << 16);

    switch (step) {
    case 0:
        if (gOv020_Duel_DeckCount[player & 1].value < 2) {
            COMMAND_QUEUE.active = 0;
            return;
        }
        Ov020_StartScreenCommand(SCREEN_SHUFFLE_DECK, player, 0, 0);
        COMMAND_QUEUE.step++;
        break;
    case 1:
        if (Ov020_IsScreenCommandBusy(SCREEN_SHUFFLE_DECK) != 0) {
            return;
        }
        data_ov020_0228204c.randomSeed = seed;
        Ov020_ShuffleDeck(player);
        Ov020_StartScreenCommand(SCREEN_PILE_COUNT, player, DECK, 0);
        COMMAND_QUEUE.active = 0;
        break;
    }
}
