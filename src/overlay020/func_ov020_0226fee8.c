enum { PATH_SIZE = 0x28 };

typedef struct {
    char pad0[0x924];
    char paths[4 * PATH_SIZE];
    char pad9C4[0x1f8];
    int mode;
    int argument;
    int cardId;
    int step;
    int timer;
    char padBD0[0x44];
    int cards[3];
    int cardCount;
    int recovery;
} Ov020Animation;

typedef struct {
    int unk0;
    int unk4;
} Unk_02283560;

typedef struct {
    int script;
    int effectId;
} Ov020SpriteEffect;

struct SoundEntry;

extern Unk_02283560 data_ov020_02283560;
extern Ov020SpriteEffect data_ov020_02284280[16];
extern const char data_ov020_0227f66c[];
extern void *func_ov020_022761e8(Ov020SpriteEffect *effects, int effectId, int flags, void *a, int b);
extern int sprintf(char *dst, const char *fmt, ...);
extern struct SoundEntry *Sound_PlayEffect(int sound, int slot, int value, int flags);

static inline int GetCard(Ov020Animation *self, int index) {
    while (index < 0) {
        index += 3;
    }
    return self->cards[index];
}

static inline char *GetPicturePath(Ov020Animation *self, int index) {
    return &self->paths[index * PATH_SIZE];
}

static inline int IsEffectActive(Ov020SpriteEffect *effect, int effectId) {
    int i;

    for (i = 0; i < 16; i++, effect++) {
        if (effect->script != 0 && effect->effectId == effectId) {
            return 1;
        }
    }
    return 0;
}

int func_ov020_0226fee8(Ov020Animation *self) {
    switch (self->step) {
    case 0:
        data_ov020_02283560.unk4 = 0;
        self->step = 1;
        self->timer = 0;
        break;
    case 1: {
        int count;
        int i;

        if (self->timer < 0x2d) {
            break;
        }
        func_ov020_022761e8(data_ov020_02284280, 0xa, self->argument, 0, 0);
        count = self->argument;
        sprintf(self->paths, data_ov020_0227f66c, self->cardId);
        for (i = 0; i < count; i++) {
            int card = GetCard(self, i + (self->cardCount - count));

            sprintf(GetPicturePath(self, i + 1), data_ov020_0227f66c, card);
        }
        self->step = 2;
        self->timer = 0;
        break;
    }
    case 2: {
        Ov020SpriteEffect *effects = data_ov020_02284280;

        if (self->timer == 0x46) {
            Sound_PlayEffect(0x3d, -1, 0, 1);
        } else if (self->timer == 0xaa) {
            Sound_PlayEffect(0x3e, -1, 0, 1);
        }
        if (!IsEffectActive(effects, 0xa)) {
            self->step = 3;
            self->timer = 0;
        }
        break;
    }
    case 3:
        if (self->timer >= 0xf) {
            self->step = 4;
            self->timer = 0;
        }
        break;
    case 4:
        data_ov020_02283560.unk4 = 1;
        self->recovery = 0xc;
        self->mode = 0;
        return 0;
    }
    self->timer++;
    return 1;
}
