#include "../game/ov020_player_fields.h"
#include "../game/ov020_list_actions.h"
#include "../game/ov020_effect.h"
#include "../game/ov020_field.h"
#include "../game/ov020_effect_steps.h"
#include "../game/ov020_activation_summon.h"

int Ov020_CanActivateWithDeckOrListEntry(Ov020Effect *effect, Ov020Effect *unusedContext) {
    if (gOv020_Duel_DeckCount[effect->player & 1].value == 0) {
        int filter = Ov020_GetCardListArgument(effect);
        if (Ov020_CountListableCards(effect->player, effect->id, filter) == 0) {
            return 0;
        }
    }
    return 1;
}
