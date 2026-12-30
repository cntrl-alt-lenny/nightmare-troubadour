#include "../game/ov020_slot_stats.h"
#include "../game/ov020_duel.h"
#include "../game/ov020_effect.h"
#include "../game/ov020_player.h"

extern int Ov020_CanTribute(int tributingPlayer, int player, int slot);
extern int func_ov020_021c43b8(int player, int slot);

int Ov020_CanActivateElementalBurst(Ov020Effect *effect, Ov020Effect *unusedContext) {
    int player;
    int slot;
    int mask = 0;
    int count = 0;

    for (player = 0; player < 2; player++) {
        for (slot = 0; slot <= 4; slot++) {
            if (Ov020_CanTribute(effect->player, player, slot) != 0) {
                if (effect->player == player || Ov020_GetSlot(player, slot)->faceUp != 0) {
                    if (Ov020_IsCardActiveAt(player, slot, 0x18c7) != 0) {
                        count++;
                    } else {
                        mask |= 1 << func_ov020_021c43b8(player, slot);
                    }
                }
            }
        }
    }
    return count + (int)Ov020_CountSetBits(mask & 0x78) >= 4;
}
