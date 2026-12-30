#include "game/ov020_chain_state.h"
#include "game/ov020_turn_view.h"

typedef int (*TargetFilter)(Ov020Effect *effect, int player, int slot);
extern void func_ov020_0221e32c(Ov020Effect *effect, Ov020Effect *previous);
extern void func_ov020_0222c53c(TargetFilter filter);

int Ov020_ChoosePlayerFieldTarget(Ov020Effect *effect, Ov020Effect *previous) {
    switch (gOv020_Chain.choiceState) {
    case 0:
        if (Ov020_CountFittingSlots(effect) == 0) {
            return 1;
        }
        func_ov020_0221e32c(effect, previous);
        func_ov020_0222c53c(Ov020_EffectFitsSlot);
        gOv020_Chain.choiceState++;
        return 0;
    case 1:
        if (Ov020_IsTargetPicked() != 0) {
            Ov020_AddTarget(effect, data_ov020_0228204c.selectedPlayer,
                    data_ov020_0228204c.selectedArea + data_ov020_0228204c.selectedIndex);
            return 1;
        }
        gOv020_Chain.choiceState--;
        return 0;
    }
    return 1;
}
