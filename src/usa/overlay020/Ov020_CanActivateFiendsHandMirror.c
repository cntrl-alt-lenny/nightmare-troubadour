#include "../game/ov020_effect.h"
#include "../game/ov020_player.h"

extern int func_ov020_021bca90(Ov020Effect *effect);
extern u32 Card_GetType(int id);
extern int Ov020_IsTrapMonster(int player, int slot);
extern int func_ov020_021be1c0(int player, int slot);
extern int Ov020_IsAlternateEffectTarget(Ov020Effect *effect, int player, int slot);

int Ov020_CanActivateFiendsHandMirror(Ov020Effect *effect, Ov020Effect *previous) {
    int player;
    int slot;
    int saved;

    if (previous == 0) {
        return 0;
    }
    if (func_ov020_021bca90(previous) != 0 &&
            1 - effect->player == (previous->player ^ previous->swapPlayer) &&
            Card_GetType(previous->id) == 0x16 && previous->category == 0) {
        saved = Ov020_GetSlot(effect->player, effect->slot)->faceUp;
        Ov020_GetSlot(effect->player, effect->slot)->faceUp = 1;
        for (player = 0; player < 2; player++) {
            for (slot = 0; slot <= 10; slot++) {
                if (slot < 5 && Ov020_IsTrapMonster(player, slot) == 0) {
                    continue;
                }
                if (func_ov020_021be1c0(player, slot) != 0 &&
                        Ov020_IsAlternateEffectTarget(previous, player, slot) != 0) {
                    Ov020_GetSlot(effect->player, effect->slot)->faceUp = saved;
                    return 1;
                }
            }
        }
        Ov020_GetSlot(effect->player, effect->slot)->faceUp = saved;
    }
    return 0;
}
