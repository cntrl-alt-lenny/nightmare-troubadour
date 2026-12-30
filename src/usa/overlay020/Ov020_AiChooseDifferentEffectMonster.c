#include "../game/ov020_ai.h"
#include "../game/ov020_ai_targets.h"
#include "../game/ov020_field_counts.h"
#include "../game/ov020_list_actions.h"

extern int Card_IsEffectMonster(int id);

int Ov020_AiChooseDifferentEffectMonster(Ov020Effect *effect, Ov020Effect *unusedPrevious) {
    if (Ov020_CountMonsters(effect->player) < 2) {
        return 0;
    }
    if (Ov020_AiChooseOneListCard(effect->player, effect->id, 0) >= 0) {
        int id = Ov020_GetChosenListCard()->id;
        return Card_IsEffectMonster(id) != 0 && id != effect->id;
    }
    return 0;
}
