#include "game/types.h"
#include "../game/ov020_request.h"

enum { MONSTERS_ONLY = 0x1, OPPOSING_EFFECT = 0x2 };

void Ov020_RequestDiscard(s32 player, s32 count, s32 monstersOnly, s32 opposingEffect) {
    u16 flags = 0;

    if (count == 0) {
        return;
    }

    if (monstersOnly != 0) {
        flags |= MONSTERS_ONLY;
    }
    if (opposingEffect != 0) {
        flags |= OPPOSING_EFFECT;
    }

    Ov020_StartPlayerRequest(player, 1, (u16)count, flags);
}
