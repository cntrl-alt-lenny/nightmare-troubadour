#include "../game/ov020_duel.h"
#include "../game/ov020_effect.h"

extern int data_ov020_0227414c[];
extern int Ov020_FindLastInGraveByName(int player, int card);
extern void Ov020_QueueShowTargetCopy(int player, int area, int value);

int func_ov020_02219228(Ov020Effect *effect, Ov020Effect *unusedPrevious) {
    int i;

    for (i = 0; i < 3; i++) {
        int index = Ov020_FindLastInGraveByName(effect->player, data_ov020_0227414c[i]);

        if (index >= 0) {
            Ov020CardWord *cards = gOv020_Duel.players[effect->player & 1].grave;
            int value = cards[index].index * 2 + cards[index].player;

            Ov020_QueueShowTargetCopy(effect->player, 14, value);
            Ov020_AppendEffectChoice(effect, value);
        } else {
            return -1;
        }
    }
    return 1;
}
