#include "../game/ov020_chain_state.h"
#include "../game/ov020_request_values.h"

extern void Ov020_RequestMonsterType(int player, int effectId);
extern void Ov020_QueueSetSlotCounter(int player, int slot, int value);
extern void Ov020_RequestCardPromptWithValue(int player, int effectId, int value);

int func_ov020_022199d4(Ov020Effect *effect, Ov020Effect *unusedPrevious) {
    switch (gOv020_Chain.choiceState) {
    case 0:
        effect->choiceCount = effect->targetCount = 0;
        Ov020_RequestMonsterType(effect->player, effect->id);
        gOv020_Chain.choiceState++;
        return 0;
    case 1:
        Ov020_QueueSetSlotCounter(effect->player, effect->slot, data_ov020_022803cc.replyValues[0] + 1);
        Ov020_AppendEffectChoice(effect, data_ov020_022803cc.replyValues[0] + 1);
        gOv020_Chain.choiceState++;
        return 0;
    case 2:
        Ov020_RequestCardPromptWithValue(1 - effect->player, 0x1357, data_ov020_022803cc.replyValues[0] + 1);
        gOv020_Chain.choiceState++;
        return 0;
    default:
        return 1;
    }
}
