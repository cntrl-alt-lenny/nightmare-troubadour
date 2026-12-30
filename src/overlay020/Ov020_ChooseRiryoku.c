#include "game/ov020_chain_state.h"
#include "game/ov020_player_types.h"
#include "game/ov020_turn_view.h"

typedef int (*TargetFilter)(Ov020Effect *effect, int player, int slot);
extern void Ov020_ShowPrompt(int player, int text);
extern int func_ov020_0224e4dc(Ov020Effect *effect, Ov020Effect *previous, int card);
extern void func_ov020_0222c53c(TargetFilter filter);
extern void func_ov020_0224e1c8(int player, int id, TargetFilter test);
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
            func_ov020_0224e4dc(effect, previous, effect->id);
            gOv020_Chain.choiceState += 2;
            return 0;
        }
        func_ov020_0222c53c(Ov020_FitsUnchosenSlot);
        gOv020_Chain.choiceState++;
        return 0;
    case 2:
        Ov020_ShowPrompt(effect->player, 0x93);
        if (gOv020_PlayerTypes[effect->player] == 1) {
            func_ov020_0224e1c8(effect->player, effect->id, Ov020_FitsUnchosenSlot);
        } else {
            func_ov020_0222c53c(Ov020_FitsUnchosenSlot);
        }
        gOv020_Chain.choiceState++;
        return 0;
    case 1:
    case 3:
        if (Ov020_IsTargetPicked() != 0) {
            Ov020_AddTarget(effect, data_ov020_0228204c.selectedPlayer,
                data_ov020_0228204c.selectedArea + data_ov020_0228204c.selectedIndex);
            gOv020_Chain.choiceState++;
            return 0;
        }
        gOv020_Chain.choiceState--;
        return 0;
    }
    return 1;
}
