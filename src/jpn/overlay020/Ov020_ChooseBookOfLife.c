#include "../game/ov020_prompt.h"
#include "../game/ov020_chain_state.h"
#include "../game/ov020_list_actions.h"

extern void Ov020_QueueShowTargetCopy(int player, int area, int value);

int Ov020_ChooseBookOfLife(Ov020Effect *effect, Ov020Effect *unusedPrevious) {
    Ov020CardWord *chosen;
    Ov020CardWord *low;

    switch (gOv020_Chain.choiceState) {
    case 0:
        effect->choiceCount = effect->targetCount = 0;
        if (Ov020_CountListableCards(effect->player, effect->id, 0) == 0) {
            return -1;
        }
        if (Ov020_CountListableCards(effect->player, effect->id, 1) == 0) {
            return -1;
        }
        Ov020_ShowPrompt(effect->player, 0x5e);
        gOv020_Chain.choiceState++;
        return 0;
    case 1:
        Ov020_OpenCardList(effect->player, 6, effect->id, 0);
        gOv020_Chain.choiceState++;
        return 0;
    case 2:
        chosen = Ov020_GetChosenListCard();
        low = Ov020_GetChosenListCard();
        Ov020_QueueShowTargetCopy(chosen->player, 0xe,
                low->player + Ov020_GetChosenListCard()->index * 2);
        Ov020_AppendEffectChoice(effect, Ov020_GetChosenListCard()->player +
                Ov020_GetChosenListCard()->index * 2);
        gOv020_Chain.choiceState++;
        return 0;
    case 3:
        Ov020_ShowPrompt(effect->player, 0x56);
        gOv020_Chain.choiceState++;
        return 0;
    case 4:
        Ov020_OpenCardList(effect->player, 6, effect->id, 1);
        gOv020_Chain.choiceState++;
        return 0;
    case 5:
        chosen = Ov020_GetChosenListCard();
        low = Ov020_GetChosenListCard();
        Ov020_QueueShowTargetCopy(chosen->player, 0xe,
                low->player + Ov020_GetChosenListCard()->index * 2);
        Ov020_AppendEffectChoice(effect, Ov020_GetChosenListCard()->player +
                Ov020_GetChosenListCard()->index * 2);
        gOv020_Chain.choiceState++;
        return 0;
    default:
        return 1;
    }
}
