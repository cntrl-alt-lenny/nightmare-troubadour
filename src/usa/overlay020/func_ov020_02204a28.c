#include "../game/ov020_prompt.h"
#include "../game/ov020_card_word.h"
#include "../game/ov020_chain_state.h"
#include "../game/ov020_list_actions.h"

extern int func_ov020_021d2604(int player, Ov020CardWord *card);
extern void Ov020_QueueDeckShuffle(int player);

int func_ov020_02204a28(Ov020Effect *effect, Ov020Effect *unusedPrevious) {
    int player = effect->player ^ effect->swapPlayer;

    switch (gOv020_Chain.resolveResult) {
    case 0x80:
        if (Ov020_CountListableCards(player, effect->id, Ov020_GetCardListArgument(effect)) == 0) {
            Ov020_ShowPrompt(player, 0x15);
            return 0;
        }
        Ov020_ShowPrompt(player, 0x33);
        return 0x7e;
    case 0x7e:
        Ov020_OpenCardList(player, 6, effect->id, Ov020_GetCardListArgument(effect));
        return 0x7d;
    case 0x7d:
        func_ov020_021d2604(player, Ov020_GetChosenListCard());
        return 0x7c;
    case 0x7c:
        Ov020_QueueDeckShuffle(player);
        return 0;
    }
    return 0;
}
