#include "../game/ov020_effect.h"
#include "../game/ov020_chain_state.h"
#include "game/ov020_command_ids.h"
#include "../game/ov020_queue.h"
#include "../game/ov020_queue_moves.h"

typedef unsigned short u16;

int Ov020_ResolvePenguinKnight(Ov020Effect *self, Ov020Effect *unusedPrevious) {
    switch (gOv020_Chain.resolveResult) {
    case 0x80:
        return 0x7f;
    case 0x7f:
        Ov020_QueueCommand((self->player ? DUEL_CMD_PLAYER_BIT : 0) | DUEL_CMD_RETURN_GRAVE_TO_DECK,
                1, 0, 0);
        return 0x7e;
    case 0x7e:
        Ov020_QueueDeckShuffle(self->player);
        return 0;
    }
    return 0;
}
