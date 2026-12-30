#include "game/ov020_chain_state.h"
#include "game/ov020_list_actions.h"

extern int func_ov020_021c9d34(int player);
extern int Ov020_CanActivateSpecialSummonFromList(Ov020Effect *effect, Ov020Effect *unusedContext);
extern void Ov020_ShowPrompt(int player, int text);
extern void func_ov020_021d4874(int player, Ov020CardWord *card, int opposing);

int Ov020_StartKingOfTheSkullServants(Ov020Effect *effect, Ov020Effect *unusedContext) {
    switch (gOv020_Chain.startState) {
    case 0:
        if (func_ov020_021c9d34(effect->player) == 0) {
            return -1;
        }
        if (Ov020_CanActivateSpecialSummonFromList(effect, unusedContext) == 0) {
            return -1;
        }
        Ov020_ShowPrompt(effect->player, 0x56);
        gOv020_Chain.startState++;
        return 0;
    case 1:
        Ov020_OpenCardList(effect->player, 6, effect->id, effect->copy);
        gOv020_Chain.startState++;
        return 0;
    case 2:
        func_ov020_021d4874(effect->player, Ov020_GetChosenListCard(), 0);
        gOv020_Chain.startState++;
        return 0;
    default:
        return 1;
    }
}
