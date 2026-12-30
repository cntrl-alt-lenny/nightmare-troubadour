#include "../game/ov020_list_actions.h"

extern int Ov020_AiChooseOneListCard(int player, int card, int filter);
extern int Card_GetAttack(int id);
extern int Card_GetDefence(int id);
extern void Ov020_AiGetHighestAttackAndDefense(int player, int *attack, int *defence, int faceUpOnly);
extern int Card_GetFrame(int id);

int Ov020_AiUsesTheShallowGrave(Ov020Effect *effect, Ov020Effect *unusedPrevious) {
    int threshold = 0;
    int attack, defence;

    if (Ov020_AiChooseOneListCard(1 - effect->player, effect->id, 0) >= 0) {
        int id = Ov020_GetChosenListCard()->id;

        if (Card_GetAttack(id) > Card_GetDefence(id)) {
            threshold = Card_GetAttack(id);
        } else {
            threshold = Card_GetDefence(id);
        }
    }
    if (Ov020_AiChooseOneListCard(effect->player, effect->id, 0) >= 0) {
        int id = Ov020_GetChosenListCard()->id;

        Ov020_AiGetHighestAttackAndDefense(1 - effect->player, &attack, &defence, 1);
        if (threshold <= (attack > defence ? attack : defence)) {
            threshold = attack > defence ? attack : defence;
        }
        if ((Card_GetAttack(id) > 1700 && Card_GetDefence(id) >= threshold) ||
            Card_GetFrame(id) == 1) {
            return 1;
        }
    }
    return 0;
}
