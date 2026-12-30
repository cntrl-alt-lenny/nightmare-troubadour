#include "game/scene2d.h"
#include "game/ov020_view.h"
#include "game/ov020_board.h"
#include "game/ov020_status.h"

typedef struct {
    int unk0;
    char pad4[0x24];
} Ov020Entry;

typedef struct {
    char pad0[0x34];
    Ov020Entry entries[8];
} Ov020Entries;

typedef struct {
    Ov020Entries view;
    char pad174[0x924 - 0x174];
    char paths[2][0x28];
    char pad974[0xbbc - 0x974];
    int mode;
    int argument;
    int unkBC4;
    int step;
    int timer;
    Ov020BoardLocation selected;
    char padBD2[0xbe4 - 0xbd2];
    Ov020EffectPoint position;
    char padBF0[0xc24 - 0xbf0];
    int recovery;
    int unkC28;
    int unkC2C;
} Ov020Animation;

extern const char data_ov020_0227f66c[];

extern int sprintf(char *dst, const char *fmt, ...);
extern int func_ov020_02272c94(Ov020Entries *view);

static inline int contains(Ov020SpriteEffect *p, int id) {
    int i;

    for (i = 0; i < 16; i++, p++) {
        if (p->script && p->effectId == id) {
            return 1;
        }
    }
    return 0;
}

int func_ov020_02270bc0(Ov020Animation *self) {
    switch (self->step) {
    case 0: {
        Ov020BoardLocation selection = self->selected;
        Ov020BoardCard *card = Ov020_FetchBoardCardEntry(&data_ov020_02282ec4.entries, selection.player, selection.area, selection.index);

        func_ov020_022761e8(data_ov020_02284280.slots, 5, 0, &self->position, 0);
        {
            char *path = self->paths[0];
            int shownId;

            if (card->active && !card->location.faceUp) {
                shownId = 0;
            } else {
                shownId = self->unkBC4;
            }
            sprintf(path, data_ov020_0227f66c, shownId);
        }
        data_ov020_02283560.visible = 0;
        self->step = 1;
        self->timer = 0;
        break;
    }
    case 1: {
        Ov020SpriteEffect *effects = data_ov020_02284280.slots;

        if (self->timer == 0x3c) {
            Sound_PlayEffect(0x52, -1, 0, 1);
        }
        if (!contains(effects, 5)) {
            func_ov020_02272c94(&self->view);
            self->step = 2;
            self->timer = 0;
        }
        break;
    }
    case 2:
        data_ov020_02283560.visible = 1;
        self->recovery = 0xc;
        self->unkC2C = 3;
        self->mode = 0;
        return 0;
    }
    self->timer++;
    return 1;
}
