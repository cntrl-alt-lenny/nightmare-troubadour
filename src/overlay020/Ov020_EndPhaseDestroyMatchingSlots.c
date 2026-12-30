#include "game/ov020_areas.h"
#include "game/ov020_values.h"
#include "game/ov020_turn.h"
#include "game/ov020_battle.h"
#include "game/ov020_display_commands.h"
#include "game/ov020_end_phase.h"
#include "game/ov020_leave_field.h"
#include "game/ov020_slot_effects.h"

int Ov020_EndPhaseDestroyMatchingSlots(int turnPlayer) {
    while (TURN.scanIndex < 2) {
        int id = gOv020_EndPhaseDestroyCardIds[TURN.scanIndex];
        if (Ov020_SlotHasEffect(turnPlayer, PLAYER_EFFECTS, id)) {
            Ov020Effect effect = {0};
            int slotMask;
            effect.id = (u16)id;
            effect.player = (u16)turnPlayer;
            effect.category = 0;
            slotMask = Ov020_GetFittingSlotsInCurrentMode(&effect);
            if (slotMask) {
                Ov020_QueueShowCardEffect(turnPlayer, effect.id);
                Ov020_DestroySlotsBySourceCardId(turnPlayer, effect.id, slotMask);
                TURN.scanIndex++;
                return 0;
            }
        }
        TURN.scanIndex++;
    }
    return 1;
}
