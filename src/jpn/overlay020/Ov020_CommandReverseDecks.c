#include "game/ov020_areas.h"
#include "../game/ov020_duel.h"
#include "../game/ov020_command.h"
#include "../game/ov020_piles.h"
#include "../game/ov020_queue_moves.h"

#include "../game/ov020_screen_command.h"

extern int func_ov020_02255098(int command, int first, int second, int third);

void Ov020_CommandReverseDecks(void) {
    unsigned short reversed = COMMAND.a;

    if (COMMAND_QUEUE.step != 0) {
        return;
    }

    Ov020_SetDuelFlag(2, reversed);
    Ov020_ReverseDeck(0);
    Ov020_ReverseDeck(1);
    func_ov020_02255098(0x14, 0, DECK, 0);
    func_ov020_02255098(0x14, 1, DECK, 0);
    COMMAND_QUEUE.active = 0;
}
