#include "../game/ov020_turn_view.h"
#include "game/ov020_command_ids.h"
#include "../game/ov020_field.h"
#include "../game/ov020_turn.h"
#include "../game/ov020_battle.h"
#include "game/card_ids.h"
#include "../game/ov020_end_phase.h"
#include "../game/ov020_queue.h"
#include "../game/ov020_slot_effects.h"

int Ov020_EndPhaseFinalCountdown(int side) {
    int i;
    int startTurn;
    int elapsed;

    for (i = 0; i < 2; i++) {
        startTurn = Ov020_GetSlotEffectValue(side, PLAYER_EFFECTS, FINAL_COUNTDOWN);
        if (startTurn >= 0) {
            elapsed = data_ov020_0227f9cc.turnCount + 1 - startTurn;
            Ov020_QueueCommand((side != 0 ? DUEL_CMD_PLAYER_BIT : 0) | DUEL_CMD_UPDATE_COUNTER,
                    FINAL_COUNTDOWN, 1, elapsed);
            if (elapsed >= 20) {
                Ov020_QueueAddPlayerEffect(side, FINAL_COUNTDOWN, 1, 1);
            }
        }
        side ^= 1;
    }
    return 1;
}
