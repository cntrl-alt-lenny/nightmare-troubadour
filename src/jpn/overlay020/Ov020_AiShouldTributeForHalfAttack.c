#include "../game/ov020_field.h"
#include "game/ov020_areas.h"
#include "../game/ov020_ai_targets.h"
#include "../game/ov020_slot_stats.h"

int Ov020_AiShouldTributeForHalfAttack(Ov020Effect *effect, Ov020Effect *unusedPrevious) {
    int i;
    int sum = 0;
    int value;

    for (i = 0; i <= FIELD_SLOT; i++) {
        if (Ov020_GetSlot(effect->player, i)->card.id != 0) {
            sum += Ov020_GetSlotAttack(effect->player, i) / 2;
        }
    }
    if (DUEL.players[(1 - effect->player) & 1].lifePoints <= sum) {
        return 1;
    }
    value = Ov020_AiFindPreferredTribute(effect->player, 0);
    if (value >= 0) {
        if (Ov020_GetSlotAttack((unsigned char)value, (unsigned char)((u16)value >> 8)) >= 1000) {
            return 1;
        }
    }
    return 0;
}
