#include "game/ov020_areas.h"
#include "../game/ov020_effect.h"
#include "../game/ov020_leave_field.h"

int Ov020_ReturnSlotToHandBySourceCardId(int player, int slot, int opposingEffect, u16 sourceCardId) {
    Ov020Effect r = {0};
    u32 mask = 1 << (slot + player * 16);
    r.id = sourceCardId;
    r.player = (u16)(player ^ opposingEffect);
    return (Ov020_MoveSlotsByEffect(&r, mask, HAND, 0) & mask) != 0;
}
