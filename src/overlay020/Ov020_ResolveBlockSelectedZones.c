#include "game/ov020_effect.h"
#include "game/ov020_player.h"

extern void Ov020_QueueSetSlotCounter(int player, int slot, int value);
extern void Ov020_QueueAddPlayerEffect(int player, int effectKey, int kindAndParameter, int value);

int Ov020_ResolveBlockSelectedZones(Ov020Effect *effect) {
    int mask, i;

    if (effect->copy != Ov020_GetSlot(effect->player, effect->slot)->card.player +
                            Ov020_GetSlot(effect->player, effect->slot)->card.index * 2) {
        return 0;
    }
    mask = 0;
    for (i = 0; i < effect->choiceCount; i++) {
        u16 target = effect->targets[i];
        u8 zone = target >> 8;
        u8 side = target & 0xff;

        mask |= 1 << (zone + (side << 3));
    }
    Ov020_QueueSetSlotCounter(effect->player, effect->slot, mask);
    Ov020_QueueAddPlayerEffect(effect->player, (u16)((u8)effect->player | ((u8)effect->slot << 8)), 6, 0);
    return 0;
}
