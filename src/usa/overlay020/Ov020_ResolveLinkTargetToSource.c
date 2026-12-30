#include "../game/ov020_effect.h"
#include "../game/ov020_effect_steps.h"
#include "../game/ov020_player.h"

int Ov020_ResolveLinkTargetToSource(Ov020Effect *effect, Ov020Effect *unusedPrevious) {
    int location;

    if (effect->copy != Ov020_GetSlot(effect->player, effect->slot)->card.player
            + Ov020_GetSlot(effect->player, effect->slot)->card.index * 2) {
        return 0;
    }
    if (Ov020_IsTargetStillThere(effect, 0, &location) != 0) {
        int player = location & 0xff;
        int slot = ((u16)location >> 8) & 0xff;
        int mode = 6;

        if (effect->id == 0x1243 || effect->id == 0x16a2 || effect->id == 0x17ff) {
            mode = 7;
        }
        Ov020_QueueAddSlotEffect(player, slot, (u16)((u8)effect->player | ((u8)effect->slot << 8)),
                (u16)((u8)(mode & 0xf) | 0x10), 0);
        return 0;
    }
    return 0;
}
