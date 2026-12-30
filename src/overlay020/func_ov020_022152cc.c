#include "game/ov020_chain_state.h"
#include "game/ov020_list_actions.h"

extern int Ov020_RunCanActivateTest(Ov020Effect *effect, Ov020Effect *context);
extern void Ov020_ShowPrompt(int player, int text);
extern void func_ov020_021dbd6c(int player, u16 card, int arg2, int arg3);
extern void Ov020_DealEffectDamage(Ov020Effect *effect, int side, int amount);
extern void Ov020_RequestShowOtherDeck(int player);
extern void Ov020_QueueDeckShuffle(int player);

int func_ov020_022152cc(Ov020Effect *effect, Ov020Effect *previous) {
    switch (gOv020_Chain.resolveResult) {
    case 0x80:
        if (Ov020_RunCanActivateTest(effect, previous) == 0) {
            return 0;
        }
        if (Ov020_CountListableCards(effect->player, effect->id, 0) == 0) {
            Ov020_ShowPrompt(effect->player, 0xd);
            return 0x78;
        }
        Ov020_OpenCardList(effect->player, 6, effect->id, 0);
        return 0x7f;
    case 0x7f:
        func_ov020_021dbd6c(effect->player, Ov020_GetChosenListCard()->id, 0, 0);
        return 0x7e;
    case 0x7e:
        Ov020_DealEffectDamage(effect, 1 - effect->player, 500);
        return 0x64;
    case 0x78:
        Ov020_RequestShowOtherDeck(1 - effect->player);
        return 0x64;
    case 0x64:
        Ov020_QueueDeckShuffle(effect->player);
        return 0;
    }
    return 0;
}
