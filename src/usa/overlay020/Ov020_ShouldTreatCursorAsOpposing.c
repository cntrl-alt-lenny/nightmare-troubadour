#include "../game/ov020_card_word.h"
#include "../game/ov020_duel_info.h"
#include "../game/ov020_markers.h"
#include "../game/ov020_slot_stats.h"

int Ov020_ShouldTreatCursorAsOpposing(Ov020BoardMarkers *self) {
    int opposing = (self->cursor.player == (gOv020_DuelInfo.localPlayer ^ 1));

    if (Ov020_GetRawCardIdAt(self->cursor.player, self->cursor.area, self->cursor.index) != 0) {
        if (self->cursor.player == gOv020_DuelInfo.localPlayer ||
                Ov020_IsCardVisible(self->cursor.player, self->cursor.area,
                self->cursor.index) != 0) {
            Ov020CardWord *card = Ov020_GetCardWord(self->cursor.player, self->cursor.area,
                    self->cursor.index);
            opposing = ((gOv020_DuelInfo.localPlayer ^ 1) == card->player);
        }
    }
    return opposing;
}
