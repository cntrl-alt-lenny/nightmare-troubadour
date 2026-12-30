#include "game/ov020_chain_state.h"
#include "game/ov020_list_actions.h"

extern void Ov020_ShowPrompt(int player, int text);
extern void func_ov020_021dbd6c(int player, u16 card, int arg2, int arg3);
extern void Ov020_RequestShowOtherDeck(int player);
extern void Ov020_QueueDeckShuffle(int player);

int Ov020_ResolveFoolishBurial(Ov020Effect *effect) {
    switch (gOv020_Chain.resolveResult) {
    case 0x80:
        if (Ov020_CountListableCards(effect->player, effect->id, 0) == 0) {
            Ov020_ShowPrompt(effect->player, 0xd);
            return 0x7e;
        }
        Ov020_OpenCardList(effect->player, 6, effect->id, 0);
        return 0x7f;
    case 0x7f:
        func_ov020_021dbd6c(effect->player, Ov020_GetChosenListCard()->id, 0, 0);
        return 0x7d;
    case 0x7e:
        Ov020_RequestShowOtherDeck(1 - effect->player);
        return 0x7d;
    case 0x7d:
        Ov020_QueueDeckShuffle(effect->player);
        return 0;
    default:
        return 0;
    }
}
