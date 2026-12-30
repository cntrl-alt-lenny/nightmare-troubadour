#include "game/ov020_battle.h"
#include "game/ov020_chain_state.h"
#include "game/ov020_player_types.h"
#include "game/ov020_turn_view.h"

typedef int (*TargetFilter)(Ov020Effect *effect, int player, int slot);
extern int func_ov020_0224e4dc(Ov020Effect *effect, Ov020Effect *previous, int card);
extern void func_ov020_0221e32c(Ov020Effect *effect, Ov020Effect *previous);
extern void func_ov020_0222c53c(TargetFilter filter);

int Ov020_ChooseDarkSpiritOfTheSilent(Ov020Effect *effect, Ov020Effect *previous) {
    switch (gOv020_Chain.choiceState) {
    case 0:
        Ov020_AddTarget(effect, gOv020_Battle.player, gOv020_Battle.slot);
        if (gOv020_PlayerTypes[effect->player] == 1) {
            return func_ov020_0224e4dc(effect, previous, effect->id);
        }
        gOv020_Chain.choiceState++;
        return 0;
    case 1:
        if (Ov020_CountFittingSlots(effect) == 0) {
            return 1;
        }
        func_ov020_0221e32c(effect, previous);
        func_ov020_0222c53c(Ov020_EffectFitsSlot);
        gOv020_Chain.choiceState++;
        return 0;
    case 2:
        if (Ov020_IsTargetPicked() != 0) {
            Ov020_AddTarget(effect, data_ov020_0228204c.selectedPlayer,
                    data_ov020_0228204c.selectedArea + data_ov020_0228204c.selectedIndex);
            gOv020_Chain.choiceState++;
            return 0;
        }
        gOv020_Chain.choiceState--;
        return 0;
    default:
        return 1;
    }
}
