#include "../game/ov020_markers.h"
#include "../game/ov020_board.h"

void func_ov020_02265614(Ov020BoardMarkers *self, int player, int area, int index, int fusion) {
    int i;
    u16 swap;

    func_ov020_022656f0(self, player, area, index, fusion);
    for (i = 0; i < self->markCount; i++) {
        if (self->marks[i].location.player == player && self->marks[i].location.area == area &&
                self->marks[i].location.index == index) {
            self->markCount--;
            self->markFade = 32;
            swap = self->marks[i].raw;
            self->marks[i].raw = self->marks[self->markCount].raw;
            self->marks[self->markCount].raw = swap;
            return;
        }
    }
}
