#include "game/ov020_turn_view.h"
#include "game/ov020_field.h"
#include "game/ov020_steps.h"
#include "game/ov020_turn.h"
#include "game/card_ids.h"
#include "game/ov020_battle.h"
#include "game/ov020_slot_effects.h"

int Ov020_RunTurnStep(void) {
    Ov020Step step;

    if (Ov020_SlotHasEffect(data_ov020_0228204c.turnPlayer, PLAYER_EFFECTS, LAST_TURN) != 0) {
        if (func_ov020_02235b44() == 0) {
            return 0;
        }
    }
    step = gOv020_TurnSteps[data_ov020_0228204c.turnStep];
    if (step != 0) {
        if (step() != 0) {
            data_ov020_0228204c.stepState = 0;
            data_ov020_0228204c.turnStep++;
        }
        return 0;
    }
    return 1;
}
