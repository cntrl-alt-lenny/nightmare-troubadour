#include "../game/ov020_summon.h"
#include "../game/ov020_field_counts.h"

/* The other player must have more monsters, and the event must be a Normal Summon by this effect's
 * player. */
int Ov020_CanActivatePineappleBlast(Ov020Effect *effect, Ov020Effect *unusedContext) {
    int opposingCount = Ov020_CountMonsters(1 - effect->player);
    int ownCount = Ov020_CountMonsters(effect->player);

    if (opposingCount <= ownCount) {
        return 0;
    }
    if (effect->event == EVENT_NORMAL_SUMMON) {
        Ov020SummonEvent *summon = &effect->detail.summon;

        return summon->player == effect->player;
    }
    return 0;
}
