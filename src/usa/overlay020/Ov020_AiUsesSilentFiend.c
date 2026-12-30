#include "../game/ov020_ai.h"
#include "../game/ov020_ai_targets.h"
#include "../game/ov020_list_actions.h"

extern int Card_GetDefence(int id);

int Ov020_AiUsesSilentFiend(Ov020Effect *effect, Ov020Effect *unusedPrevious) {
    Ov020CardWord *chosen;
    int id;

    if (Ov020_AiChooseOneListCard(effect->player, effect->id, 0) >= 0) {
        chosen = Ov020_GetChosenListCard();
        id = chosen->id;
        if (Card_GetDefence(id) > 1800) {
            return 1;
        }
    }
    return 0;
}
