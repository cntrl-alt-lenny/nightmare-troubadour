#include "../game/ov020_chain.h"
#include "../game/ov020_battle.h"
#include "../game/ov020_chain_state.h"
#include "../game/ov020_player_types.h"
#include "../game/ov020_turn_view.h"

extern int func_ov020_0224c0f4(Ov020Effect *effect, Ov020Effect *previous, int card);
extern void func_ov020_0221bf70(Ov020Effect *effect, Ov020Effect *previous);

int Ov020_ChooseDarkSpiritOfTheSilent(Ov020Effect *effect, Ov020Effect *previous) {
    switch (gOv020_Chain.choiceState) {
    case 0:
        Ov020_AddTarget(effect, gOv020_Battle.player, gOv020_Battle.slot);
        if (gOv020_PlayerTypes[effect->player] == 1) {
            return func_ov020_0224c0f4(effect, previous, effect->id);
        }
        gOv020_Chain.choiceState++;
        return 0;
    case 1:
        if (Ov020_CountFittingSlots(effect) == 0) {
            return 1;
        }
        func_ov020_0221bf70(effect, previous);
        func_ov020_0222a154(Ov020_EffectFitsSlot);
        gOv020_Chain.choiceState++;
        return 0;
    case 2:
        if (Ov020_IsTargetPicked() != 0) {
            Ov020_AddTarget(effect, data_ov020_0227f9cc.selectedPlayer,
                    data_ov020_0227f9cc.selectedArea + data_ov020_0227f9cc.selectedIndex);
            gOv020_Chain.choiceState++;
            return 0;
        }
        gOv020_Chain.choiceState--;
        return 0;
    default:
        return 1;
    }
}
