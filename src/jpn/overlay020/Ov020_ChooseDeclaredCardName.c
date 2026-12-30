#include "../game/ov020_prompt.h"
#include "../game/ov020_chain_state.h"
#include "../game/ov020_turn_view.h"

extern void Ov020_OpenCardList(int player, int mode, int card, int filter);
extern void Ov020_QueueSetSlotCounter(int player, int slot, int value);
extern void Ov020_RequestCardPromptWithValue(int player, int effectId, int value);

int Ov020_ChooseDeclaredCardName(Ov020Effect *effect, Ov020Effect *unusedPrevious) {
    switch (gOv020_Chain.choiceState) {
    case 0:
        effect->choiceCount = effect->targetCount = 0;
        Ov020_ShowPrompt(effect->player, 0x91);
        gOv020_Chain.choiceState++;
        return 0;
    case 1:
        switch (effect->id) {
        case 0x1368:
            Ov020_OpenCardList(effect->player, 0x4a, 0, 0);
            break;
        case 0x1568:
            Ov020_OpenCardList(effect->player, 0x4c, 0, 0);
            break;
        case 0x169d:
        case 0x16d3:
        case 0x1803:
            Ov020_OpenCardList(effect->player, 0x4b, 0, 0);
            break;
        }
        gOv020_Chain.choiceState++;
        return 0;
    case 2:
        Ov020_AppendEffectChoice(effect, (u16)data_ov020_0227f9cc.dialogResult);
        Ov020_QueueSetSlotCounter(effect->player, effect->slot, effect->targets[0]);
        gOv020_Chain.choiceState++;
        return 0;
    case 3:
        Ov020_RequestCardPromptWithValue(1 - effect->player, effect->id, effect->targets[0]);
        return 1;
    default:
        return 1;
    }
}
