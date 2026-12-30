#include "../game/ov020_battle.h"
#include "game/card_ids.h"
#include "../game/ov020_display_commands.h"
#include "../game/ov020_field_counts.h"
#include "../game/ov020_slot_effects.h"

int Ov020_CheckLastTurnLoneSide(int player) {
    if (Ov020_SlotHasEffect(player, PLAYER_EFFECTS, LAST_TURN) != 0 &&
            func_ov020_021c1c68(player) != 0) {
        if (func_ov020_021c1c68(1 - player) == 0) {
            Ov020_QueueShowCardEffect(player, LAST_TURN);
            Ov020_QueueAddPlayerEffect(player, LAST_TURN, 5, 0);
            return 0;
        }
    }
    return 1;
}
