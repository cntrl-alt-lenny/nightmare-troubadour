typedef unsigned short u16;
typedef unsigned int u32;

typedef struct {
    u16 player : 1;
    u16 area : 5;
    u16 index : 8;
    u16 faceUp : 1;
    u16 battlePosition : 1;
} Ov020BoardLocation;

typedef struct {
    int x, y, z;
} Ov020EffectPoint;

typedef struct {
    int script;
    int effectId;
} Ov020SpriteEffect;

typedef struct {
    char pad0[0x924];
    char paths[2][0x28];
    char pad974[0xbbc - 0x974];
    int mode;
    int argument;
    int cardId;
    int step;
    int timer;
    Ov020BoardLocation selected;
    char padBD2[0xbe4 - 0xbd2];
    Ov020EffectPoint position;
    char padBF0[0xc24 - 0xbf0];
    int recovery;
    char padC28[0xc4c - 0xc28];
    int outsideBoard;
} Ov020Animation;

typedef struct {
    int enabled;
    int visible;
} Ov020DuelStatus;

typedef struct SoundEntry SoundEntry;

extern Ov020DuelStatus data_ov020_02283560;
extern Ov020SpriteEffect data_ov020_02284280[16];
extern const char data_ov020_0227f66c[];

extern void *func_ov020_022761e8(Ov020SpriteEffect *effects, int effectId, int flags, Ov020EffectPoint *position, Ov020EffectPoint *target);
extern int sprintf(char *dst, const char *fmt, ...);
extern SoundEntry *Sound_PlayEffect(u32 id, int slot, int value, int flags);

static inline int contains(Ov020SpriteEffect *p, int id) {
    int i;

    for (i = 0; i < 16; i++, p++) {
        if (p->script && p->effectId == id) {
            return 1;
        }
    }
    return 0;
}

int func_ov020_022702d4(Ov020Animation *self) {
    switch (self->step) {
    case 0: {
        int id = self->cardId;
        int flags = self->argument;
        int onBoard;
        Ov020BoardLocation bits;

        if (id == 0x169c) {
            flags = 20 - flags;
            if (flags > 98) {
                flags = 98;
            } else if (flags < 0) {
                flags = 0;
            }
        } else {
            if (flags > 99) {
                flags = 99;
            } else if (flags < 1) {
                flags = 1;
            }
        }
        bits = self->selected;
        onBoard = bits.area < 16;
        if (!onBoard) {
            flags |= 0x100;
        } else if (bits.area < 4) {
            flags |= 0x200;
        }
        if (id == 0x169c) {
            flags |= 0x400;
        }
        func_ov020_022761e8(data_ov020_02284280, 14, flags, &self->position, 0);
        sprintf(self->paths[0], data_ov020_0227f66c, self->cardId);
        data_ov020_02283560.visible = 0;
        self->outsideBoard = !onBoard;
        self->step = 1;
        self->timer = 0;
        break;
    }
    case 1: {
        Ov020SpriteEffect *effects = data_ov020_02284280;

        if (self->cardId == 0x169c) {
            if (self->timer == 18) {
                Sound_PlayEffect(0x65, -1, 0, 1);
            }
        } else if (self->timer == 48) {
            Sound_PlayEffect(0x67, -1, 0, 1);
        }
        if (!contains(effects, 14)) {
            self->step = 2;
            self->timer = 0;
        }
        break;
    }
    case 2:
        data_ov020_02283560.visible = 1;
        self->outsideBoard = 0;
        self->recovery = 12;
        self->mode = 0;
        return 0;
    }
    self->timer += 1;
    return 1;
}
