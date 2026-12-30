#include "game/ov020_turn.h"
#include "game/ov020_battle.h"
#include "game/card_ids.h"
#include "game/ov020_display_commands.h"
#include "game/ov020_slot_effects.h"
#include "game/ov020_tables.h"

int Ov020_EndPhaseLastTurn(int player) {
    if (Ov020_SlotHasEffect(player, PLAYER_EFFECTS, LAST_TURN) == 0) {
        return 1;
    }
    Ov020_QueueShowCardEffect(player, LAST_TURN);
    Ov020_QueueAddPlayerEffect(player, LAST_TURN, 5, 0);
    return 0;
}
