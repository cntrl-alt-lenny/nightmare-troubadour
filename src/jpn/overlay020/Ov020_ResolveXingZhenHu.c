#include "../game/ov020_effect.h"
#include "../game/ov020_player.h"

extern int Ov020_TryAddSlotEffect(Ov020Effect *effect, int player, int slot, u16 keyOrSource,
        u16 kindAndParameter, u16 value);

int Ov020_ResolveXingZhenHu(Ov020Effect *effect, Ov020Effect *unusedPrevious) {
    int location;
    int i;

    if (effect->copy != Ov020_GetSlot(effect->player, effect->slot)->card.player
            + Ov020_GetSlot(effect->player, effect->slot)->card.index * 2) {
        return 0;
    }
    for (i = 0; i < effect->choiceCount; i++) {
        if (Ov020_IsTargetStillThere(effect, i, &location) != 0) {
            int player = location & 0xff;
            int slot = ((u16)location >> 8) & 0xff;

            if (Ov020_EffectStillFitsSlot(effect, player, slot) != 0) {
                Ov020_TryAddSlotEffect(effect, player, slot,
                        (u16)((u8)effect->player | ((u8)effect->slot << 8)), 0x16, 0);
            }
        }
    }
    return 0;
}
