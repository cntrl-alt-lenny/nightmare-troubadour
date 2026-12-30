#include "game/ov020_areas.h"
#include "game/ov020_command.h"
#include "game/ov020_piles.h"
#include "game/ov020_queue_moves.h"

#include "game/ov020_screen_command.h"

void Ov020_CommandSwapDecksAndGraves(void) {
    int i;

    switch (COMMAND_QUEUE.step) {
    case 0:
        Ov020_SwapDeckAndGrave(0);
        Ov020_SwapDeckAndGrave(1);
        COMMAND_QUEUE.step++;
        break;
    case 1:
        for (i = 0; i < 2; i++) {
            Ov020_StartScreenCommand(0x14, i, DECK, 0);
            Ov020_StartScreenCommand(0x14, i, GRAVE, 0);
        }
        COMMAND_QUEUE.active = 0;
        break;
    default:
        break;
    }
}
