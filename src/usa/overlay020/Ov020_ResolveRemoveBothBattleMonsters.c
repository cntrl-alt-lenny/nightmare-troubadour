#include "../game/ov020_battle.h"
#include "../game/ov020_effect.h"
#include "../game/ov020_player.h"
#include "../game/ov020_turn_view.h"

extern int func_ov020_021d4e5c(Ov020Effect *effect, int combatant, int flags);
extern int Ov020_RemoveSlotFromPlay(Ov020Effect *effect, int player, int slot, int flags);

int Ov020_ResolveRemoveBothBattleMonsters(Ov020Effect *effect, Ov020Effect *unusedPrevious) {
    int i;

    for (i = 0; i < 2; i++) {
        Ov020BattleCard *card = &data_ov020_0227d568[data_ov020_0227fc6c.turnPlayer ^ i];

        if (card->destroy != 0) {
            func_ov020_021d4e5c(effect, i, 0);
        } else if (card->packed == Ov020_GetSlot(card->player, card->slot)->card.player
                                 + (Ov020_GetSlot(card->player, card->slot)->card.index << 1)) {
            Ov020_RemoveSlotFromPlay(effect, card->player, card->slot, 0);
        }
    }
    return 0;
}
