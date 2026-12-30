#include "../game/ov020_effect.h"
#include "../game/ov020_player.h"

extern int func_ov020_021be07c(int player, int slot);

int Ov020_CanActivateShadowOfEyes(Ov020Effect *effect, Ov020Effect *unusedContext) {
    if (effect->event == 8 || effect->event == 9) {
        Ov020SummonEvent *summon = &effect->detail.summon;
        int player = summon->player;
        int slot = summon->slot;

        if (!summon->position) {
            return 0;
        }
        if (summon->faceUp) {
            return 0;
        }
        if (player == effect->player) {
            return 0;
        }
        if (!Ov020_GetSlot(player, slot)->card.id) {
            return 0;
        }
        if (!Ov020_GetSlot(player, slot)->battlePosition) {
            return 0;
        }
        if (Ov020_GetSlot(player, slot)->faceUp) {
            return 0;
        }
        return func_ov020_021be07c(player, slot) ? 2 : 0;
    }
    return 0;
}
