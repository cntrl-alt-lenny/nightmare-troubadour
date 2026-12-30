#include "game/ov020_areas.h"
#include "../game/ov020_effect.h"
#include "../game/ov020_leave_field.h"

unsigned int Ov020_DestroySlotsBySourceCardId(int player, int sourceCardId, int mask) {
    Ov020Effect s = {0};
    s.id = (unsigned short)sourceCardId;
    s.player = (unsigned short)player;
    return Ov020_MoveSlotsByEffect(&s, mask, GRAVE, 2);
}
