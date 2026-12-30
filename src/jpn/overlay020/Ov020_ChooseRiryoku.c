#include "../game/ov020_chain.h"
#include "../game/ov020_prompt.h"
#include "../game/ov020_chain_state.h"
#include "../game/ov020_player_types.h"
#include "../game/ov020_turn_view.h"

extern int func_ov020_0224c0f4(Ov020Effect *effect, Ov020Effect *previous, int card);
extern int Ov020_FitsUnchosenSlot(Ov020Effect *effect, int player, int slot);

int Ov020_ChooseRiryoku(Ov020Effect *effect, Ov020Effect *previous) {
    switch (gOv020_Chain.choiceState) {
    case 0:
        effect->choiceCount = effect->targetCount = 0;
        if (Ov020_CountFittingSlots(effect) < 2) {
            return 1;
        }
        Ov020_ShowPrompt(effect->player, 0x92);
        if (gOv020_PlayerTypes[effect->player] == 1) {
            func_ov020_0224c0f4(effect, previous, effect->id);
            gOv020_Chain.choiceState += 2;
            return 0;
        }
        func_ov020_0222a154(Ov020_FitsUnchosenSlot);
        gOv020_Chain.choiceState++;
        return 0;
    case 2:
        Ov020_ShowPrompt(effect->player, 0x93);
        if (gOv020_PlayerTypes[effect->player] == 1) {
            func_ov020_0224bde0(effect->player, effect->id, Ov020_FitsUnchosenSlot);
        } else {
            func_ov020_0222a154(Ov020_FitsUnchosenSlot);
        }
        gOv020_Chain.choiceState++;
        return 0;
    case 1:
    case 3:
        if (Ov020_IsTargetPicked() != 0) {
            Ov020_AddTarget(effect, data_ov020_0227f9cc.selectedPlayer,
                data_ov020_0227f9cc.selectedArea + data_ov020_0227f9cc.selectedIndex);
            gOv020_Chain.choiceState++;
            return 0;
        }
        gOv020_Chain.choiceState--;
        return 0;
    }
    return 1;
}
