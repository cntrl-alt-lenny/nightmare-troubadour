#include "../game/ov020_list_actions.h"

extern int Ov020_AiChooseOneListCard(int player, int card, int filter);
extern int Card_GetDefence(int id);
extern int Card_GetAttack(int id);
extern void Ov020_AiGetHighestAttackAndDefense(int player, int *attack, int *defence, int faceUpOnly);
extern int Card_GetFrame(int id);
extern int Card_GetFlipKind(int id);

int Ov020_AiChooseWorthwhileRevival(Ov020Effect *effect, Ov020Effect *unusedPrevious) {
    int score;
    int id;
    int attack, defence;

    if (Ov020_AiChooseOneListCard(effect->player, effect->id, 0) >= 0) {
        id = Ov020_GetChosenListCard()->id;
        switch (effect->id) {
        case 0x14f7:
        case 0x1880:
            score = Card_GetDefence(id);
            break;
        case 0x1536:
        case 0x1881:
            if (Card_GetAttack(id) > Card_GetDefence(id)) {
                score = Card_GetAttack(id);
            } else {
                score = Card_GetDefence(id);
            }
            break;
        default:
            score = Card_GetAttack(id);
            break;
        }
        Ov020_AiGetHighestAttackAndDefense(1 - effect->player, &attack, &defence, 1);
        if ((score > 1700 && score > (attack > defence ? attack : defence)) ||
                (Card_GetFrame(id) != 0 && Card_GetFlipKind(id) == 0)) {
            return 1;
        }
    }
    return 0;
}
