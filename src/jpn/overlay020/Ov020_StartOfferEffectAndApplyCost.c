#include "../game/ov020_prompt.h"
#include "../game/ov020_chain_state.h"
#include "../game/ov020_player_types.h"
#include "../game/ov020_turn_view.h"

extern int Ov020_RunCanActivateTest(Ov020Effect *effect, Ov020Effect *context);
extern int Ov020_StartPayLifePoints(Ov020Effect *effect, Ov020Effect *unusedPrevious);
extern int Ov020_StartDiscardCost(Ov020Effect *effect, Ov020Effect *unusedPrevious);
extern int Ov020_StartMarkOncePerTurn(Ov020Effect *effect, Ov020Effect *unusedPrevious);

int Ov020_StartOfferEffectAndApplyCost(Ov020Effect *effect, Ov020Effect *previous) {
    switch (gOv020_Chain.startState) {
    case 0:
        if (effect->category == 0) {
            if (Ov020_RunCanActivateTest(effect, previous) == 2) {
                if (gOv020_PlayerTypes[effect->player] == 1) {
                    data_ov020_0227f9cc.dialogResult = 1;
                } else {
                    Ov020_AskYesNo(0x10e);
                }
                gOv020_Chain.startState++;
                return 0;
            } else {
                data_ov020_0227f9cc.dialogResult = 0;
            }
        } else {
            data_ov020_0227f9cc.dialogResult = 1;
        }
        gOv020_Chain.startState++;
        return 0;
    case 1:
        effect->targets[2] = data_ov020_0227f9cc.dialogResult;
        if (data_ov020_0227f9cc.dialogResult == 0) {
            return 1;
        }
        switch (effect->id) {
        case 0x12f3:
            return Ov020_StartPayLifePoints(effect, previous);
        case 0x14de:
            return Ov020_StartDiscardCost(effect, previous);
        case 0x1624:
            return Ov020_StartMarkOncePerTurn(effect, previous);
        default:
            return 1;
        }
    default:
        return 1;
    }
}
