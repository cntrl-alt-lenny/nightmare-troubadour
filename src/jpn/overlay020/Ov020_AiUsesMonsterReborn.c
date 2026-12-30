#include "../game/ov020_list_actions.h"

extern int Ov020_AiChooseOneListCard(int player, int card, int filter);
extern int Card_GetAttack(int id);
extern void Ov020_AiGetHighestAttackAndDefense(int player, int *attack, int *defence, int faceUpOnly);
extern int Card_GetFrame(int id);
extern int Card_GetFlipKind(int id);
extern int func_ov020_0224477c(int id);

int Ov020_AiUsesMonsterReborn(Ov020Effect *effect, Ov020Effect *unusedPrevious) {
    Ov020CardWord *chosen;
    int id;
    int attack, defence;

    if (Ov020_AiChooseOneListCard(effect->player, effect->id, 0) >= 0) {
        chosen = Ov020_GetChosenListCard();
        id = chosen->id;
        Ov020_AiGetHighestAttackAndDefense(1 - effect->player, &attack, &defence, 1);
        if ((Card_GetAttack(id) > 1700 &&
                Card_GetAttack(id) > (attack > defence ? attack : defence)) ||
                (Card_GetFrame(id) != 0 && Card_GetFlipKind(id) == 0)) {
            if (chosen->player != effect->player && func_ov020_0224477c(id) != 0) {
                return 0;
            }
            return 1;
        }
    }
    return 0;
}
