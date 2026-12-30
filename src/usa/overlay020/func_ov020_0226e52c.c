#include "../game/scene2d.h"
#include "../game/ov020_view.h"
#include "../game/ov020_board.h"
#include "../game/ov020_status.h"

extern struct SoundEntry *func_0202d568(int sound, int slot, int value, int flags);

typedef struct {
    char pad0[0x924];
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
    char padC28[0xc7c - 0xc28];
    int revealed;
} Ov020Animation;

extern const char data_ov020_0227d294[];
extern const char data_ov020_0227d280[];

extern int sprintf(char *dst, const char *fmt, ...);

static inline int contains(Ov020SpriteEffect *p, int id) {
    int i;

    for (i = 0; i < 16; i++, p++) {
        if (p->script && p->effectId == id) {
            return 1;
        }
    }
    return 0;
}

int func_ov020_0226e52c(Ov020Animation *self) {
    switch (self->step) {
    case 0: {
        Ov020BoardLocation selection = self->selected;
        Ov020BoardCard *card = Ov020_FetchBoardCardEntry(&data_ov020_02280ae0.entries, selection.player, selection.area, selection.index);

        func_ov020_02273e58(data_ov020_02281e9c.slots, 0x26, 0, &self->position, 0);
        {
            char *path = self->paths[0];
            int shownId;

            if (card->active) {
                shownId = card->cardId;
            } else {
                shownId = 0xfe0;
            }
            sprintf(path, data_ov020_0227d294, shownId);
        }
        sprintf(self->paths[1], data_ov020_0227d280);
        data_ov020_0228117c.visible = 0;
        self->revealed = 0;
        self->step = 1;
        self->timer = 0;
        break;
    }
    case 1: {
        Ov020SpriteEffect *effects = data_ov020_02281e9c.slots;

        if (self->timer == 0x30) {
            func_0202d568(0x33, -1, 0, 1);
        }
        if (self->timer == 0x4e) {
            self->revealed = 1;
        }
        if (!contains(effects, 0x26)) {
            self->step = 2;
            self->timer = 0;
        }
        break;
    }
    case 2:
        data_ov020_0228117c.visible = 1;
        self->revealed = 0;
        self->recovery = 0xc;
        self->mode = 0;
        return 0;
    }
    self->timer++;
    return 1;
}
