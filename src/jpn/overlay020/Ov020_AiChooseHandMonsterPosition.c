#include "../game/ov020_ai.h"
#include "../game/ov020_prediction.h"

extern int Card_GetAttack(int id);
extern int Card_GetDefence(int id);

int Ov020_AiChooseHandMonsterPosition(int player, int cardId, int faceUp, int defaultPosition) {
    int position = func_ov020_022451d4(player, cardId, faceUp, 0);

    if (position != AI_UNDECIDED) {
        return position;
    }
    {
        int attack = Card_GetAttack(cardId);
        int defence = Card_GetDefence(cardId);
        position = func_ov020_02245b64(player, attack, defence);
        if (position != AI_UNDECIDED) {
            return position;
        }
        return defaultPosition;
    }
}
