#include "game/ov020_chain_state.h"
#include "game/ov020_list_actions.h"

extern void Ov020_ShowPrompt(int player, int text);
extern int func_ov020_021b9e3c(void);
extern void Ov020_QueueShowTargetCopy(int player, int area, int value);

int Ov020_ChooseListTarget(Ov020Effect *effect, Ov020Effect *unusedPrevious) {
    int player = effect->player ^ effect->swapPlayer;
    int filter = Ov020_GetCardListArgument(effect);

    switch (gOv020_Chain.choiceState) {
    case 0:
        effect->targetCount = 0;
        effect->choiceCount = effect->targetCount;
        if (Ov020_CountListableCards(player, effect->id, filter) == 0) {
            return 1;
        }
        Ov020_ShowPrompt(player, 0x5e);
        gOv020_Chain.choiceState++;
        return 0;
    case 1:
        Ov020_OpenCardList(player, 6, effect->id, filter);
        gOv020_Chain.choiceState++;
        return 0;
    case 2: {
        Ov020CardWord *chosen = Ov020_GetChosenListCard();
        int area = func_ov020_021b9e3c();
        Ov020CardWord *ownerWord = Ov020_GetChosenListCard();
        Ov020CardWord *indexWord = Ov020_GetChosenListCard();

        Ov020_QueueShowTargetCopy(chosen->player, area, ownerWord->player + indexWord->index * 2);
        ownerWord = Ov020_GetChosenListCard();
        indexWord = Ov020_GetChosenListCard();
        Ov020_AppendEffectChoice(effect, ownerWord->player + indexWord->index * 2);
        break;
    }
    }
    return 1;
}
