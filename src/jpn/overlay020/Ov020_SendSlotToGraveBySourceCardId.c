#include "game/ov020_areas.h"
#include "../game/ov020_effect.h"
#include "../game/ov020_leave_field.h"

int Ov020_SendSlotToGraveBySourceCardId(int player, int slot, int opposingEffect,
    unsigned short sourceCardId) {
    Ov020Effect r = {0};
    u32 mask = 1 << (slot + player * 16);
    r.id = sourceCardId;
    r.player = player ^ opposingEffect;
    return (Ov020_MoveSlotsByEffect(&r, mask, GRAVE, 0) & mask) != 0;
}
