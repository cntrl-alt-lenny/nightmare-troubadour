#include "../game/ov020_player_fields.h"
#include "../game/ov020_list_actions.h"
#include "game/ov020_choice_ids.h"
#include "../game/ov020_prompt.h"
#include "../game/ov020_turn.h"
#include "../game/ov020_field.h"
#include "game/ov020_effect_choices.h"
#include "../game/ov020_chain.h"
#include "game/ov020_effect_cards.h"
#include "../game/ov020_effect_steps.h"
#include "../game/ov020_queue_moves.h"
#include "../game/ov020_resolve_moves.h"

int Ov020_ResolveReorderDeckTop(Ov020Effect *effect, Ov020Effect *unusedPrevious) {
    int count = 0;

    switch (effect->id) {
    case BIG_EYE:
        count = 5;
        break;
    case PIGEONHOLING_BOOKS_OF_SPELL:
        count = 3;
        break;
    case FRUITS_OF_KOZAKYS_STUDIES:
        count = 3;
        break;
    }
    switch (EFFECTS.resolveResult) {
    case RESOLVE_BEGIN:
        if (gOv020_Duel_DeckCount[effect->player & 1].value == 0) {
            return 0;
        }
        if (PLAYER_TYPE[effect->player] == COMPUTER_PLAYER) {
            return 0;
        }
        Ov020_ShowPrompt(effect->player, MSG_REORDER);
        return 0x7f;
    case 0x7f:
        if (count >= 0x20) {
            count = 0x20;
        }
        Ov020_OpenCardList(effect->player, count + LIST_CHOOSE_ONE, effect->id, 0);
        return 0x7e;
    case 0x7e:
        Ov020_QueueReorderDeckCardFromList(effect->player);
        return 0;
    }
    return 0;
}
