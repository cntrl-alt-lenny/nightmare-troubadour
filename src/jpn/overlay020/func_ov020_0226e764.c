#include "../game/ov020_view.h"
#include "../game/ov020_board.h"

typedef struct {
    char pad0[0xbbc];
    int mode;
    int argument;
    int unkbc4;
    int step;
    int timer;
    Ov020BoardLocation selected;
    char padbd2[0xbe4 - 0xbd2];
    Ov020EffectPoint position;
    char padbf0[0xc24 - 0xbf0];
    int recovery;
    char padc28[0xc54 - 0xc28];
    int sameZone;
} Ov020Animation;

static inline int contains(int i) {
    Ov020SpriteEffect *p = data_ov020_02281bfc.slots;

    for (; i < 16; i++, p++) {
        if (p->script && p->effectId == 6) {
            return 1;
        }
    }
    return 0;
}

int func_ov020_0226e764(Ov020Animation *self) {
    switch (self->step) {
    case 0: {
        Ov020SpriteEffect *array = data_ov020_02281bfc.slots;
        Ov020BoardLocation selection = self->selected;
        Ov020BoardCard *card = Ov020_FetchBoardCardEntry(&data_ov020_02280840.entries, selection.player, selection.area, selection.index);
        int rotated = card->location.battlePosition ? 1 : 0;
        int zoneFlag = self->sameZone != 0 ? 2 : 0;

        func_ov020_02273bc4(array, 6, zoneFlag | rotated, &self->position, 0);
        self->step = 1;
        self->timer = 0;
        break;
    }
    case 1:
        if (!contains(0)) {
            self->step = 2;
            self->timer = 0;
        }
        break;
    case 2:
        self->recovery = 12;
        self->mode = 0;
        return 0;
    }
    self->timer += 1;
    return 1;
}
