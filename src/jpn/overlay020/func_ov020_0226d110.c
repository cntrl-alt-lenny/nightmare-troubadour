#include "../game/scene2d.h"
#include "../game/ov020_board.h"
#include "../game/ov020_status.h"

extern struct SoundEntry *func_0202d528(int sound, int slot, int value, int flags);

typedef struct {
    char pad0[0x924];
    char paths[16][0x28];
    char padba4[0xbbc - 0xba4];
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
} Ov020Animation;

extern const char data_ov020_0227cfe0[];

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

int func_ov020_0226d110(Ov020Animation *self) {
    switch (self->step) {
    case 0:
        data_ov020_02280edc.visible = 0;
        self->step = 1;
        self->timer = 0;
        break;
    case 1:
        if (self->timer < 15) {
            break;
        }
        func_ov020_02273bc4(data_ov020_02281bfc.slots, 0xb, self->selected.player, &self->position, 0);
        sprintf(self->paths[0], data_ov020_0227cfe0);
        self->step = 2;
        self->timer = 0;
        break;
    case 2: {
        Ov020SpriteEffect *array = data_ov020_02281bfc.slots;
        int frame = self->timer;

        if (frame == 15 || frame == 30 || frame == 45 || frame == 60 || frame == 65 || frame == 70) {
            func_0202d528(0x33, -1, 0, 1);
        }
        if (!contains(array, 0xb)) {
            self->step = 3;
            self->timer = 0;
        }
        break;
    }
    case 3:
        if (self->timer >= 15) {
            self->step = 4;
            self->timer = 0;
        }
        break;
    case 4:
        data_ov020_02280edc.visible = 1;
        self->recovery = 12;
        self->mode = 0;
        return 0;
    }
    self->timer += 1;
    return 1;
}
