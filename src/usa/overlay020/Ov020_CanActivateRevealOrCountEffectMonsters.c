#include "game/ov020_areas.h"
#include "../game/ov020_effect.h"
#include "../game/ov020_chain.h"
#include "../game/ov020_player.h"
#include "../game/ov020_slot_stats.h"

/* Needs a face-down monster in defence position or a face-up effect monster, on either side. */
int Ov020_CanActivateRevealOrCountEffectMonsters(Ov020Effect *effect, Ov020Effect *unusedContext) {
    int player;
    int slot;

    for (player = 0; player < 2; player++) {
        for (slot = 0; slot < MONSTER_SLOTS; slot++) {
            if (Ov020_GetSlot(player, slot)->card.id != 0 && Ov020_GetSlot(player, slot)->faceUp == 0 &&
                    Ov020_GetSlot(player, slot)->battlePosition != 0) {
                return 1;
            }
        }
    }
    return Ov020_CountSlotsWhere(effect, Ov020_IsFaceUpEffectMonster) > 0;
}
