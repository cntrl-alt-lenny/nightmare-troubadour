#include "../game/ov020_markers.h"
#include "../game/ov020_shared.h"
#include "game/types.h"
#include "../game/ov020_duel_info.h"

extern int func_ov020_022688e4(unsigned short *active);

int func_ov020_02265408(Ov020BoardMarkers *self) {
    Ov020Cursor *cursor = &self->cursor;

    if (cursor->area <= 10) {
        return (self->selectable[cursor->player] >> cursor->area) & 1;
    }
    if (cursor->area == 11) {
        return (self->selectable[cursor->player] >>
                (cursor->index - self->entries.hands[cursor->player].first + 16)) & 1;
    }
    if (cursor->player == gOv020_DuelInfo.localPlayer && cursor->area == 13) {
        return func_ov020_022688e4(&data_ov020_022810c8.active);
    }
    return 0;
}
