#include "game/ov020_chain_state.h"
#include "game/ov020_turn_view.h"

typedef int (*TargetFilter)(Ov020Effect *effect, int player, int slot);
extern void Ov020_ShowPrompt(int player, int text);
extern void func_ov020_0222c53c(TargetFilter filter);
extern int Ov020_ReturnSlotToHand(Ov020Effect *effect, int player, int slot);
extern int Ov020_ResolveDestroyFittingSlots(Ov020Effect *effect, Ov020Effect *unusedPrevious);

int Ov020_ResolveAWingbeatOfGiantDragon(Ov020Effect *effect, Ov020Effect *previous) {
    switch (gOv020_Chain.resolveResult) {
    case 0x80:
        if (Ov020_CountFittingSlots(effect) == 0) {
            return 0;
        }
        Ov020_ShowPrompt(effect->player, 0x6e);
        func_ov020_0222c53c(Ov020_EffectStillFitsSlot);
        return 0x7f;
    case 0x7f:
        if (Ov020_IsTargetPicked() != 0) {
            if (Ov020_ReturnSlotToHand(effect, data_ov020_0228204c.selectedPlayer,
                                       data_ov020_0228204c.selectedArea + data_ov020_0228204c.selectedIndex) != 0) {
                return 0x7e;
            }
            return 0;
        }
        return 0x80;
    case 0x7e:
        effect->targets[1] = 1;
        Ov020_ResolveDestroyFittingSlots(effect, previous);
        return 0;
    }
    return 0;
}
