#include "../game/ov020_chain.h"
#include "../game/ov020_prompt.h"
#include "../game/ov020_chain_state.h"
#include "../game/ov020_player_types.h"
#include "../game/ov020_turn_view.h"

extern int Ov020_FitsUnchosenSlot(Ov020Effect *effect, int player, int slot);

int func_ov020_0221b618(Ov020Effect *effect, Ov020Effect *unusedPrevious) {
    switch (gOv020_Chain.choiceState) {
    case 0:
        if (Ov020_CountFittingSlots(effect) < 2) {
            return 1;
        }
        gOv020_Chain.choiceState++;
        return 0;
    case 1:
        Ov020_ShowPrompt(effect->player, 0x69);
        if (gOv020_PlayerTypes[effect->player] == 1) {
            func_ov020_0224bde0(effect->player, effect->id, Ov020_FitsUnchosenSlot);
        } else {
            func_ov020_0222a154(Ov020_FitsUnchosenSlot);
        }
        gOv020_Chain.choiceState++;
        return 0;
    case 3:
        Ov020_ShowPrompt(effect->player, 0x6a);
        func_ov020_0222a154(Ov020_FitsUnchosenSlot);
        gOv020_Chain.choiceState++;
        return 0;
    case 2:
    case 4:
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
