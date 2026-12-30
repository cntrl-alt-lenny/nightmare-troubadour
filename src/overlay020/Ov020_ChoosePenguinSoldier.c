#include "game/ov020_chain_state.h"
#include "game/ov020_player.h"
#include "game/ov020_player_types.h"
#include "game/ov020_turn_view.h"

typedef int (*TargetFilter)(Ov020Effect *effect, int player, int slot);
extern int func_ov020_02245108(int player, int target, int slot, int a, int b);
extern int Ov020_FitsUnchosenSlot(Ov020Effect *effect, int player, int slot);
extern int Ov020_AskYesNo(int text);
extern void func_ov020_0222c53c(TargetFilter filter);

int Ov020_ChoosePenguinSoldier(Ov020Effect *effect) {
    if (gOv020_PlayerTypes[effect->player] == 1) {
        int count = 0;
        int previous = -1;

        effect->targetCount = 0;
        effect->choiceCount = effect->targetCount;
        if (Ov020_CountFittingSlotsOf(effect, 1 - effect->player) == 0) {
            return -1;
        }
        if (effect->id == Ov020_GetSlot(effect->player, effect->slot)->card.id) {
            Ov020_AddTarget(effect, effect->player, effect->slot);
            count++;
        }
        for (; count < 2; count++) {
            previous = func_ov020_02245108(effect->player, 1 - effect->player, previous, 1, 1);
            if (previous > -1 && Ov020_EffectFitsSlot(effect, 1 - effect->player, previous)) {
                Ov020_AddTarget(effect, 1 - effect->player, previous);
            }
        }
        return 1;
    }
    switch (gOv020_Chain.choiceState) {
    case 0:
        effect->targetCount = 0;
        effect->choiceCount = effect->targetCount;
        if (Ov020_CountFittingSlots(effect) == 0) {
            return -1;
        }
        Ov020_AskYesNo(0x73);
        gOv020_Chain.choiceState++;
        return 0;
    case 1:
        if (data_ov020_0228204c.dialogResult == 0) {
            return -1;
        }
        func_ov020_0222c53c(Ov020_FitsUnchosenSlot);
        gOv020_Chain.choiceState++;
        return 0;
    case 2:
        if (Ov020_IsTargetPicked()) {
            Ov020_AddTarget(effect, data_ov020_0228204c.selectedPlayer,
                    data_ov020_0228204c.selectedArea + data_ov020_0228204c.selectedIndex);
            if (Ov020_CountFittingSlots(effect) == 1) {
                return 1;
            }
            gOv020_Chain.choiceState++;
            return 0;
        }
        gOv020_Chain.choiceState -= 2;
        return 0;
    case 3:
        Ov020_AskYesNo(0x75);
        gOv020_Chain.choiceState++;
        return 0;
    case 4:
        if (data_ov020_0228204c.dialogResult == 0) {
            return 1;
        }
        func_ov020_0222c53c(Ov020_FitsUnchosenSlot);
        gOv020_Chain.choiceState++;
        return 0;
    case 5:
        if (Ov020_IsTargetPicked()) {
            Ov020_AddTarget(effect, data_ov020_0228204c.selectedPlayer,
                    data_ov020_0228204c.selectedArea + data_ov020_0228204c.selectedIndex);
            return 1;
        }
        gOv020_Chain.choiceState -= 2;
        return 0;
    }
    return 0;
}
