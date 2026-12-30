#include "game/ov020_chain_state.h"
#include "game/ov020_player.h"
#include "game/ov020_player_types.h"
#include "game/ov020_turn_view.h"

typedef int (*TargetFilter)(Ov020Effect *effect, int player, int slot);
extern int Ov020_DestroySlot(Ov020Effect *effect, int player, int slot);
extern void Ov020_ShowPrompt(int player, int text);
extern void func_ov020_0222c53c(TargetFilter filter);

int Ov020_ResolveSkullLair(Ov020Effect *effect) {
    int j;
    int i;

    if (effect->effectNegated) {
        return 0;
    }
    if (effect->copy != Ov020_GetSlot(effect->player, effect->slot)->card.player
            + Ov020_GetSlot(effect->player, effect->slot)->card.index * 2) {
        return 0;
    }
    if (effect->targets[0] == 0) {
        return 0;
    }
    switch (gOv020_Chain.resolveResult) {
    case 0x80:
        if (Ov020_CountFittingSlots(effect) == 0) {
            return 0;
        }
        if (gOv020_PlayerTypes[effect->player] == 1) {
            for (i = 0; i < 2; i++) {
                int player = effect->player ^ (i == 0 ? 1 : 0);

                for (j = 0; j <= 4; j++) {
                    if (Ov020_EffectStillFitsSlot(effect, player, j)) {
                        Ov020_DestroySlot(effect, player, j);
                        return 0;
                    }
                }
            }
            return 0;
        }
        Ov020_ShowPrompt(effect->player, 0x6d);
        func_ov020_0222c53c(Ov020_EffectStillFitsSlot);
        return 0x7f;
    case 0x7f:
        if (Ov020_IsTargetPicked() == 0) {
            return 0x80;
        }
        Ov020_DestroySlot(effect, data_ov020_0228204c.selectedPlayer,
                data_ov020_0228204c.selectedArea + data_ov020_0228204c.selectedIndex);
        return 0;
    default:
        return 0;
    }
}
