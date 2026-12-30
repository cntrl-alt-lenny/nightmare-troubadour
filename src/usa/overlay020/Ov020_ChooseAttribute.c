#include "../game/ov020_chain_state.h"
#include "../game/ov020_request_values.h"

extern void func_ov020_02236be4(int player, int low, int high);
extern void Ov020_QueueSetSlotCounter(int player, int slot, int value);
extern void Ov020_RequestCardPromptWithValue(int player, int effectId, int value);

int Ov020_ChooseAttribute(Ov020Effect *effect, Ov020Effect *unusedPrevious) {
    int value;

    switch (gOv020_Chain.choiceState) {
    case 0:
        effect->targetCount = 0;
        effect->choiceCount = effect->targetCount;
        func_ov020_02236be4(effect->player, 1, 0xff);
        gOv020_Chain.choiceState++;
        return 0;
    case 1:
        value = data_ov020_0228066c.replyValues[1];
        Ov020_QueueSetSlotCounter(effect->player, effect->slot, value);
        Ov020_AppendEffectChoice(effect, value);
        Ov020_RequestCardPromptWithValue(1 - effect->player, 0x171f, value);
        gOv020_Chain.choiceState++;
        return 0;
    }
    return 1;
}
