#include "../game/ov020_player.h"

typedef struct Ov020Effect Ov020Effect;
extern u16 Ov020_GetTargetSlot(Ov020Effect *effect, int index);
extern int Ov020_EffectFitsSlot(Ov020Effect *effect, int player, int slot);

int Ov020_IsAlternateEffectTarget(Ov020Effect *effect, int player, int slot) {
    if (effect == 0) {
        return 0;
    }
    if (Ov020_GetSlot(player, slot)->card.id == 0) {
        return 0;
    }
    if ((u16)((u8)player | ((u8)slot << 8)) == Ov020_GetTargetSlot(effect, 0)) {
        return 0;
    }
    return Ov020_EffectFitsSlot(effect, player, slot);
}
