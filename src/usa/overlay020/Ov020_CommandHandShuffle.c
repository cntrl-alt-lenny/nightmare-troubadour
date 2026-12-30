#include "../game/ov020_turn_view.h"
#include "../game/ov020_field.h"
#include "../game/ov020_player_fields.h"
#include "game/ov020_areas.h"
#include "../game/ov020_command.h"
#include "../game/ov020_piles.h"
#include "../game/ov020_queue_moves.h"
#include "../game/ov020_screen.h"

#include "../game/ov020_screen_command.h"

extern int func_ov020_02255320(int command, int first, int second, int third);

void Ov020_CommandHandShuffle(void) {
    int player = COMMAND_PLAYER;
    u32 seed = COMMAND.a | (COMMAND.b << 16);

    switch (COMMAND_QUEUE.step) {
    case 0:
        if (Ov020_IsScreenCommandBusy(-1) != 0) {
            return;
        }
        data_ov020_0227fc6c.randomSeed = seed;
        if (Ov020_ShuffleClosedHand(player) != 0) {
            func_ov020_02255320(0x10, player, 0, 0);
        }
        Ov020_GetSlot(player, PLAYER_EFFECTS)->flags &= ~4;
        COMMAND_QUEUE.step++;
        break;
    case 1:
        if (Ov020_IsScreenCommandBusy(0x10) != 0) {
            return;
        }
        COMMAND_QUEUE.active = 0;
        return;
    default:
        break;
    }
}
