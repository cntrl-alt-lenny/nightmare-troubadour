#include "../game/ov020_chain.h"
#include "game/ov020_effect_cards.h"
#include "../game/ov020_battle.h"
#include "../game/ov020_choose_targets.h"
#include "../game/ov020_field_counts.h"
#include "../game/ov020_slot_stats.h"
#include "../game/ov020_summon_rules.h"

extern int Card_HasSameName(int first, int second);

/* An own monster named Dark Magician that can be tributed and leaves a monster zone to use.
 * The first test makes the branches for an opposing slot unreachable. */
int Ov020_FitsDarkMagicianTribute(Ov020Effect *effect, int player, int slot) {
    if (effect->player != player) {
        return 0;
    }
    if (Card_HasSameName(Ov020_GetSlot(player, slot)->card.id, DARK_MAGICIAN) == 0) {
        return 0;
    }
    if (Ov020_CanTribute(effect->player, player, slot) == 0) {
        return 0;
    }

    if (player != effect->player) {
        if (Ov020_GetSlot(player, slot)->faceUp == 0) {
            return 0;
        }
    }

    if (Ov020_CountFreeMonsterZones(effect->player) == 0) {
        if (effect->player != player) {
            return 0;
        }
        if (Ov020_IsZoneUsable(player, slot) == 0) {
            return 0;
        }
    }

    return 1;
}
