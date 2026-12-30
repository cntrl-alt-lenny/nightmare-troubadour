#include "../game/scene2d.h"
#include "../game/ov020_board.h"
#include "../game/ov020_status.h"

extern struct SoundEntry *func_0202d568(int sound, int slot, int value, int flags);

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
    char padBD0[0xbe4 - 0xbd0];
    Ov020EffectPoint position;
    char padBF0[0xc24 - 0xbf0];
    int recovery;
    int unkC28;
    int unkC2C;
} Ov020Animation;

extern const char data_ov020_0227d294[];
extern const char data_ov020_0227d280[];

extern int sprintf(char *dst, const char *fmt, ...);
extern int func_ov020_02270920(Ov020Entries *view);

static inline int contains(Ov020SpriteEffect *p, int id) {
    int i;

    for (i = 0; i < 16; i++, p++) {
        if (p->script && p->effectId == id) {
            return 1;
        }
    }
    return 0;
}

int func_ov020_0226e6e0(Ov020Animation *self) {
    switch (self->step) {
    case 0:
        func_ov020_02273e58(data_ov020_02281e9c.slots, 4, 0, &self->position, 0);
        sprintf(self->paths[0], data_ov020_0227d294, self->unkBC4);
        sprintf(self->paths[1], data_ov020_0227d280);
        data_ov020_0228117c.visible = 0;
        self->step = 1;
        self->timer = 0;
        break;
    case 1: {
        Ov020SpriteEffect *effects = data_ov020_02281e9c.slots;

        if (self->timer == 0x23) {
            func_0202d568(0x34, -1, 0, 1);
        }
        if (!contains(effects, 4)) {
            func_ov020_02270920(&self->view);
            self->step = 2;
            self->timer = 0;
        }
        break;
    }
    case 2:
        data_ov020_0228117c.visible = 1;
        self->recovery = 0xc;
        self->unkC2C = 3;
        self->mode = 0;
        return 0;
    }
    self->timer++;
    return 1;
}
