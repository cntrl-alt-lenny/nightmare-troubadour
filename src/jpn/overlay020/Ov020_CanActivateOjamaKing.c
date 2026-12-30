#include "../game/ov020_effect.h"
#include "../game/ov020_slot_stats.h"

typedef unsigned short u16;
int Ov020_CanActivateOjamaKing(Ov020Effect *self, Ov020Effect *unusedContext) {
    int i;
    for (i = 0; i <= 4; i++) {
        if (Ov020_IsZoneFreeIncludingBattle(1 - self->player, i) != 0) return 1;
    }
    return 0;
}
