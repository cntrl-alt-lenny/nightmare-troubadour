#include "../game/ov020_prompt.h"
#include "../game/ov020_card_word.h"
#include "../game/ov020_chain_state.h"
#include "../game/ov020_list_actions.h"

extern int func_ov020_021d243c(int player, Ov020CardWord *card);
extern void Ov020_RequestShowOtherDeck(int player);
extern void Ov020_QueueDeckShuffle(int player);

int func_ov020_021f90b8(Ov020Effect *effect, Ov020Effect *unusedPrevious) {
    if (effect->effectNegated) {
        return 0;
    }
    switch (gOv020_Chain.resolveResult) {
    case 0x80:
        if (Ov020_CountListableCards(effect->player, effect->id, 0) == 0) {
            Ov020_ShowPrompt(effect->player, 0x15);
            return 0x78;
        }
        Ov020_ShowPrompt(effect->player, 0x16);
        return 0x7f;
    case 0x7f:
        Ov020_OpenCardList(effect->player, 6, effect->id, 0);
        return 0x7e;
    case 0x7e:
        func_ov020_021d243c(effect->player, Ov020_GetChosenListCard());
        return 0x64;
    case 0x78:
        Ov020_RequestShowOtherDeck(1 - effect->player);
        return 0x64;
    case 0x64:
        Ov020_QueueDeckShuffle(effect->player);
        return 1;
    }
    return 0;
}
