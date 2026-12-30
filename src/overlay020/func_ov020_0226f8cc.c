typedef unsigned int u32;

typedef struct {
    int x, y, z;
} Ov020EffectPoint;

typedef struct {
    int script;
    int effectId;
} Ov020SpriteEffect;

typedef struct {
    int enabled;
    int visible;
} Ov020DuelStatus;

typedef struct {
    char pad0[0xbbc];
    int mode;
    int argument;
    int unkbc4;
    int step;
    int timer;
    char padbd0[0xc24 - 0xbd0];
    int recovery;
} Ov020Animation;

typedef struct SoundEntry SoundEntry;

extern Ov020DuelStatus data_ov020_02283560;
extern Ov020SpriteEffect data_ov020_02284280[16];

extern void *func_ov020_022761e8(Ov020SpriteEffect *effects, int effectId, int flags, Ov020EffectPoint *position, int arg4);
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

int func_ov020_0226f8cc(Ov020Animation *self) {
    switch (self->step) {
    case 0:
        data_ov020_02283560.visible = 0;
        self->step = 1;
        self->timer = 0;
        break;
    case 1:
        if (self->timer >= 45) {
            func_ov020_022761e8(data_ov020_02284280, 0x1a, self->argument, 0, 0);
            self->step = 2;
            self->timer = 0;
        }
        break;
    case 2: {
        Ov020SpriteEffect *array;
        int elapsed = self->timer - 30;
        int turnIndex = elapsed / 9;

        array = data_ov020_02284280;
        if (elapsed % 9 == 0 && turnIndex >= 0 && turnIndex < 20) {
            Sound_PlayEffect(0x64, -1, 0, 1);
        }
        if (self->timer == 228) {
            Sound_PlayEffect(0x65, -1, 0, 1);
        }
        if (!contains(array, 0x1a)) {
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
        data_ov020_02283560.visible = 1;
        self->recovery = 12;
        self->mode = 0;
        return 0;
    }
    self->timer += 1;
    return 1;
}
