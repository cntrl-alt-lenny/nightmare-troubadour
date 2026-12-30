#include "../game/ov020_prompt.h"
#include "../game/ov020_card_word.h"
#include "../game/ov020_chain_state.h"
#include "../game/ov020_list_actions.h"

extern int func_ov020_021d2604(int player, Ov020CardWord *card);
extern void Ov020_QueueDeckShuffle(int player);

int func_ov020_021fde04(Ov020Effect *effect, Ov020Effect *unusedPrevious) {
    if (effect->effectNegated) {
        return 0;
    }
    switch (gOv020_Chain.resolveResult) {
    case 0x80:
        if (Ov020_CountListableCards(effect->player, effect->id, 0) != 0) {
            return 0x7e;
        }
        Ov020_ShowPrompt(effect->player, 0x15);
        return 0;
    case 0x7e:
        Ov020_OpenCardList(effect->player, 6, effect->id, 0);
        return 0x7d;
    case 0x7d:
        func_ov020_021d2604(effect->player, Ov020_GetChosenListCard());
        return 0x7c;
    case 0x7c:
        Ov020_QueueDeckShuffle(effect->player);
        return 0;
    }
    return 0;
}
