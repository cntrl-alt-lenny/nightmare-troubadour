#include "game/ov020_duel_link.h"
#include "game/ov020_turn_view.h"
#include "game/ov020_duel_info.h"
#include "game/ov020_effect.h"

/* Both player bits come from locationFlags at offset 2. */

int Ov020_IsRemoteEffect(Ov020Effect *self) {
    if (data_ov020_0228204c.linked == 0)
        return 0;
    return gOv020_DuelInfo.localPlayer != (self->player ^ self->swapPlayer);
}
