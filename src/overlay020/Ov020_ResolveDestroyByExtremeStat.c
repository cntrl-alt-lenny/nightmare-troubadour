#include "game/ov020_chain_state.h"
#include "game/ov020_player_types.h"
#include "game/ov020_turn_view.h"

typedef int (*TargetFilter)(Ov020Effect *effect, int player, int slot);
extern int Ov020_GetSlotAttack(int player, int slot);
extern int Ov020_GetSlotDefense(int player, int slot);
extern void Ov020_ShowPrompt(int player, int text);
extern void func_ov020_0224e1c8(int player, int id, TargetFilter filter);
extern void func_ov020_0222c53c(TargetFilter filter);
extern int Ov020_DestroySlots(Ov020Effect *effect, int mask);
extern int Ov020_DestroySlot(Ov020Effect *effect, int player, int slot);

int Ov020_ResolveDestroyByExtremeStat(Ov020Effect *effect, Ov020Effect *unusedPrevious) {
    int player;
    int slot;
    int best;
    int stat;

    if (effect->effectNegated) {
        return 0;
    }
    switch (gOv020_Chain.resolveResult) {
    case 0x80:
        best = -1;
        for (player = 0; player < 2; player++) {
            for (slot = 0; slot < 5; slot++) {
                if (Ov020_EffectStillFitsSlot(effect, player, slot)) {
                    switch (effect->id) {
                    case 0x1254:
                    case 0x17f2:
                        stat = Ov020_GetSlotAttack(player, slot);
                        if (best < 0 || stat > best) {
                            best = stat;
                        }
                        break;
                    case 0x12e3:
                        stat = Ov020_GetSlotAttack(player, slot);
                        if (best < 0 || stat < best) {
                            best = stat;
                        }
                        break;
                    case 0x1711:
                        stat = Ov020_GetSlotDefense(player, slot);
                        if (best < 0 || stat > best) {
                            best = stat;
                        }
                        break;
                    }
                }
            }
        }
        if (best < 0) {
            return 0;
        }
        effect->choiceCount = 1;
        effect->targets[0] = best;
        return 0x7f;
    case 0x7f:
        if (Ov020_CountFittingSlots(effect) > 1) {
            if (effect->id == 0x17f2) {
                Ov020_ShowPrompt(effect->player, 0x6d);
            } else {
                Ov020_ShowPrompt(effect->player, 0x62);
            }
            if (gOv020_PlayerTypes[effect->player] == 1) {
                func_ov020_0224e1c8(effect->player, effect->id, Ov020_EffectStillFitsSlot);
            } else {
                func_ov020_0222c53c(Ov020_EffectStillFitsSlot);
            }
            return 0x7e;
        }
        Ov020_DestroySlots(effect, Ov020_GetFittingSlots(effect));
        return 0;
    case 0x7e:
        if (Ov020_IsTargetPicked() == 0) {
            return 0x7f;
        }
        Ov020_DestroySlot(effect, data_ov020_0228204c.selectedPlayer,
                data_ov020_0228204c.selectedArea + data_ov020_0228204c.selectedIndex);
        return 0;
    }
    return 0;
}
