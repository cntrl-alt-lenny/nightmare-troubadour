#include "../game/ov020_chain_state.h"
#include "../game/ov020_request_values.h"

extern void func_ov020_0223695c(int player, int low, int high);
extern void Ov020_RequestCardPromptWithValue(int player, int effectId, int value);
extern void Ov020_RequestMonsterType(int player, int effectId);

int Ov020_ChooseAbyssalDesignator(Ov020Effect *effect, Ov020Effect *unusedPrevious) {
    switch (gOv020_Chain.choiceState) {
    case 0:
        func_ov020_0223695c(effect->player, 1, 0xff);
        gOv020_Chain.choiceState++;
        return 0;
    case 1:
        Ov020_AppendEffectChoice(effect, data_ov020_022803cc.replyValues[1]);
        Ov020_RequestCardPromptWithValue(1 - effect->player, 0x171f, data_ov020_022803cc.replyValues[1]);
        gOv020_Chain.choiceState++;
        return 0;
    case 2:
        Ov020_RequestMonsterType(effect->player, effect->id);
        gOv020_Chain.choiceState++;
        return 0;
    case 3:
        Ov020_AppendEffectChoice(effect, data_ov020_022803cc.replyValues[0] + 1);
        Ov020_RequestCardPromptWithValue(1 - effect->player, 0x1357,
                data_ov020_022803cc.replyValues[0] + 1);
        gOv020_Chain.choiceState++;
        return 0;
    }
    return 1;
}
