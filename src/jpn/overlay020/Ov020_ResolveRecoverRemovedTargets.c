#include "../game/ov020_effect.h"
#include "../game/ov020_duel.h"
#include "../game/ov020_card_search.h"

extern int func_ov020_021d2784(Ov020Effect *effect, int player, Ov020CardWord *card);

int Ov020_ResolveRecoverRemovedTargets(Ov020Effect *effect, Ov020Effect *unusedPrevious) {
    if (effect->choiceCount) {
        int index = Ov020_FindInRemoved(effect->player, effect->targets[effect->choiceCount - 1]);

        if (index >= 0) {
            func_ov020_021d2784(effect, effect->player,
                    &gOv020_Duel.players[effect->player & 1].removed[index]);
        }
        effect->choiceCount--;
        return 0x80;
    }
    return 0;
}
