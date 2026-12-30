#include "../game/ov020_prompt.h"
#include "../game/ov020_chain_state.h"
#include "../game/ov020_list_actions.h"
#include "../game/ov020_piles.h"

int Ov020_ResolveDarkScorpionMeanaeTheThorn(Ov020Effect *effect, Ov020Effect *unusedPrevious) {
    int option = effect->targets[2];

    switch (gOv020_Chain.resolveResult) {
    case 0x80:
        if (Ov020_CountListableCards(effect->player, effect->id, option) == 0) {
            if (option == 1) {
                Ov020_ShowPrompt(effect->player, 0x15);
            }
            return 0;
        }
        Ov020_OpenCardList(effect->player, 6, effect->id, option);
        return 0x7f;
    case 0x7f:
        if (option == 1) {
            func_ov020_021d243c(effect->player, Ov020_GetChosenListCard());
        } else {
            Ov020_ReturnGraveCardToHandOrExtra(effect, effect->player, Ov020_GetChosenListCard());
        }
        return 0;
    }
    return 0;
}
