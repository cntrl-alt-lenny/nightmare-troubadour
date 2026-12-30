#include "../game/ov020_prompt.h"
#include "../game/ov020_card_word.h"
#include "../game/ov020_chain_state.h"
#include "../game/ov020_list_actions.h"

extern int func_ov020_021d243c(int player, Ov020CardWord *card);
extern void Ov020_QueueDeckShuffle(int player);

int Ov020_ResolveSearchDeckWithAutoSelection(Ov020Effect *effect, Ov020Effect *unusedPrevious) {
    switch (gOv020_Chain.resolveResult) {
    case 0x80:
        if (Ov020_CountListableCards(effect->player, effect->id, 0) != 0) {
            return 0x7f;
        }
        Ov020_ShowPrompt(effect->player, 0x15);
        return 0;
    case 0x7f:
        if (effect->id == 0x139d) {
            Ov020_OpenCardList(effect->player, 6, effect->id, 0);
        } else {
            Ov020_SetChosenListIndex(0);
        }
        return 0x7e;
    case 0x7e:
        func_ov020_021d243c(effect->player, Ov020_GetChosenListCard());
        Ov020_QueueDeckShuffle(effect->player);
        return 0;
    }
    return 0;
}
