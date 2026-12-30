#include "../game/ov020_effect.h"
#include "../game/ov020_card_search.h"
#include "../game/ov020_slot_stats.h"

typedef unsigned short u16;

int Ov020_CanActivateDarkNecrofear(Ov020Effect *self, Ov020Effect *unusedContext) {
    if (self->category != 2) return 0;
    if (Ov020_FindFreeSpellZone(self->player) < 0) return 0;
    return Ov020_FindInGrave(self->player, self->copy) >= 0;
}
