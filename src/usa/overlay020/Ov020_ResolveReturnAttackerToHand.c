#include "../game/ov020_battle.h"
#include "../game/ov020_effect.h"
#include "../game/ov020_player.h"
#include "../game/ov020_turn_view.h"

extern int Ov020_ReturnSlotToHand(Ov020Effect *effect, int player, int slot);

int Ov020_ResolveReturnAttackerToHand(Ov020Effect *effect, Ov020Effect *unusedPrevious) {
    Ov020BattleCard *entry = &data_ov020_0227d568[data_ov020_0227fc6c.turnPlayer];

    if (entry->destroy == 0) {
        if (entry->packed == Ov020_GetSlot(entry->player, entry->slot)->card.index * 2
                + Ov020_GetSlot(entry->player, entry->slot)->card.player) {
            Ov020_ReturnSlotToHand(effect, entry->player, entry->slot);
        }
    }
    return 0;
}
