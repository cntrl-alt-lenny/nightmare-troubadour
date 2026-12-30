#include "../game/ov020_field.h"
#include "game/ov020_areas.h"
#include "../game/ov020_card_search.h"
#include "../game/ov020_field_counts.h"
#include "../game/ov020_summon.h"
#include "../game/ov020_summon_rules.h"

int Ov020_ResolveReviveStoredCopy(Ov020Effect *effect, Ov020Effect *unusedPrevious) {
    if (Ov020_CanSpecialSummon(effect->player) == 0) {
        return 0;
    }
    if (Ov020_CountFreeMonsterZones(effect->player) == 0) {
        return 0;
    }
    if (effect->choiceCount == 1) {
        u32 location = Ov020_FindCard(effect->targets[0]);
        u8 gravePlayer = location;
        u8 area = (u16)location >> 8;
        u16 graveIndex = location >> 16;
        if (area == GRAVE) {
            if (Ov020_CanSpecialSummonFromGrave(effect->player, gravePlayer, graveIndex) != 0) {
                /* Keep the Graveyard offset after the player stride for this address. */
                Ov020_StartSpecialSummonAskPosition(effect->player,
                        (Ov020CardWord *)((gravePlayer & 1) * (int)sizeof(Ov020Player) +
                                (char *)&DUEL + 0x414 + (graveIndex << 2)), 1, 0x20);
            }
        }
    }
    return 0;
}
