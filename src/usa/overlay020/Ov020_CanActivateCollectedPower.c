#include "../game/ov020_effect.h"
#include "../game/ov020_player.h"

extern int func_ov020_021bdd4c(int player, int slot, int cardId);

int Ov020_CanActivateCollectedPower(Ov020Effect *unusedEffect, Ov020Effect *unusedContext) {
    int player;
    int slot;

    for (player = 0; player < 2; player++) {
        for (slot = 5; slot < 10; slot++) {
            if (func_ov020_021bdd4c(player, slot, Ov020_GetSlot(player, slot)->card.id)) {
                return 1;
            }
        }
    }
    return 0;
}
