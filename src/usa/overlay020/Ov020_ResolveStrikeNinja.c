#include "../game/ov020_slot_effects.h"
#include "../game/ov020_effect.h"
#include "../game/ov020_player.h"

extern int Ov020_RemoveSlotFromPlay(Ov020Effect *effect, int player, int slot, int flags);
extern int func_ov020_021be608(int player, int slot, int a);

int Ov020_ResolveStrikeNinja(Ov020Effect *effect, Ov020Effect *unusedPrevious) {
    if (effect->category == 3) {
        int position;
        int controller;

        if (effect->copy != Ov020_GetSlot(effect->player, effect->slot)->card.player
                        + Ov020_GetSlot(effect->player, effect->slot)->card.index * 2) {
            return 0;
        }
        if (Ov020_GetSlot(effect->player, effect->slot)->faceUp == 0) {
            return 0;
        }
        if (Ov020_RemoveSlotFromPlay(effect, effect->player, effect->slot, 0) != 0) {
            position = Ov020_GetSlot(effect->player, effect->slot)->battlePosition;
            controller = func_ov020_021be608(effect->player, effect->slot, 1);
            Ov020_QueueAddPlayerEffect(effect->player, effect->id, 1,
                    (u16)((u8)effect->copy | ((u8)(position + controller * 2) << 8)));
        }
    }
    return 0;
}
