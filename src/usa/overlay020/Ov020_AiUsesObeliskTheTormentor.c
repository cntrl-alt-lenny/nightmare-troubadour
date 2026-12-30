#include "../game/ov020_effect.h"
#include "../game/ov020_player.h"

extern int Ov020_CountMonsters(int player);
/* Empty parameter list: the definition has two parameters, but this caller also passes a 0 in r2. */
extern int Ov020_AiCountPriorityMonsterTargets(Ov020Effect *effect, int player, int unused);

int Ov020_AiUsesObeliskTheTormentor(Ov020Effect *effect, Ov020Effect *unusedPrevious) {
    int i;
    int count = 0;

    /* The game compares the negated count, which is always zero or one, so it stops here. */
    if ((!Ov020_CountMonsters(effect->player)) < 3) {
        return 0;
    }
    if (Ov020_AiCountPriorityMonsterTargets(effect, 1 - effect->player, 0) != 0) {
        return 1;
    }
    for (i = 0; i < 5; i++) {
        if (Ov020_GetSlot(1 - effect->player, i)->card.id != 0 &&
            Ov020_GetSlot(1 - effect->player, i)->battlePosition != 0) {
            count++;
        }
    }
    return count >= 3;
}
