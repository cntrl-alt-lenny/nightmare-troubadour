#include "../game/ov020_prompt.h"
#include "../game/ov020_chain.h"
#include "../game/ov020_chain_state.h"
#include "../game/ov020_player_types.h"
#include "../game/ov020_turn_view.h"

typedef int (*TargetFilter)(Ov020Effect *effect, int player, int slot);

extern int Ov020_CanActivateWithTargetsOnBothSides(Ov020Effect *effect, Ov020Effect *unusedContext);
extern int func_ov020_0224e3b8(Ov020Effect *effect, int player, int unk2, int unk3, int skipSlot);
extern int Ov020_FitsOpponentThenOwnSlot(Ov020Effect *effect, int player, int slot);

int Ov020_ChooseOneTargetEachSide(Ov020Effect *effect, Ov020Effect *previous) {
    int slot;

    switch (gOv020_Chain.choiceState) {
    case 0:
        effect->choiceCount = effect->targetCount = 0;
        if (Ov020_CanActivateWithTargetsOnBothSides(effect, previous) == 0) {
            return 1;
        }
        if (gOv020_PlayerTypes[effect->player] == 1) {
            slot = func_ov020_0224e3b8(effect, 1 - effect->player, 1, 1, -1);
            if (slot < 0) {
                for (slot = 0; slot <= 4; slot++) {
                    if (Ov020_EffectFitsSlot(effect, 1 - effect->player, slot) != 0) {
                        break;
                    }
                }
            }
            Ov020_AddTarget(effect, 1 - effect->player, slot);
            slot = func_ov020_0224e3b8(effect, effect->player, -1, -1, -1);
            if (slot < 0) {
                for (slot = 0; slot <= 4; slot++) {
                    if (Ov020_EffectFitsSlot(effect, effect->player, slot) != 0) {
                        break;
                    }
                }
            }
            Ov020_AddTarget(effect, effect->player, slot);
            return 1;
        }
        Ov020_ShowPrompt(effect->player, 0x94);
        func_ov020_0222a154(Ov020_FitsOpponentThenOwnSlot);
        gOv020_Chain.choiceState++;
        return 0;
    case 2:
        Ov020_ShowPrompt(effect->player, 0x95);
        func_ov020_0222a154(Ov020_FitsOpponentThenOwnSlot);
        gOv020_Chain.choiceState++;
        return 0;
    case 1:
    case 3:
        if (Ov020_IsTargetPicked() != 0) {
            Ov020_AddTarget(effect, data_ov020_0227f9cc.selectedPlayer, data_ov020_0227f9cc.selectedArea + data_ov020_0227f9cc.selectedIndex);
            gOv020_Chain.choiceState++;
            return 0;
        }
        gOv020_Chain.choiceState--;
        return 0;
    default:
        return 1;
    }
}
