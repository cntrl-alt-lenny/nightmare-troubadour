#include "game/ov020_areas.h"
#include "../game/ov020_player.h"
#include "game/ov020_effect_cards.h"
#include "game/ov020_display_cards.h"
#include "../game/ov020_field_counts.h"
#include "../game/ov020_summon_materials.h"
#include "../game/ov020_summon_rules.h"

int Ov020_HasTributesForCard5097(int player) {
    int side;
    int slot;
    int i;

    if (Ov020_CountTributableMonstersExcept(player, -1) < 2) {
        return 0;
    }
    for (i = 0; i < 2; i++) {
        side = player ^ i;
        for (slot = 0; slot <= LAST_MONSTER_SLOT; slot++) {
            if (Ov020_CanTribute(player, side, slot) != 0) {
                switch (Ov020_GetSlot(side, slot)->card.id) {
                case GRAND_TIKI_ELDER:
                case MELCHID_THE_FOUR_FACE_BEAST:
                    return 1;
                }
            }
        }
    }
    return 0;
}
