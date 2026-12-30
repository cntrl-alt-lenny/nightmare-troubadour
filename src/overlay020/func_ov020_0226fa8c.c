typedef unsigned int u32;

typedef struct Script Script;
typedef struct SoundEntry SoundEntry;

typedef struct {
    int x, y, z;
} Ov020EffectPoint;

typedef struct {
    Script *script;
    int effectId;
} Ov020SpriteEffect;

typedef struct {
    int unk0;
    int unk4;
} Unk_02283560;

typedef struct {
    char pad0[0xbbc];
    int mode;
    int argument;
    int unkBC4;
    int step;
    int timer;
    char padBD0[0x54];
    int recovery;
} Ov020Animation;

extern Unk_02283560 data_ov020_02283560;
extern Ov020SpriteEffect data_ov020_02284280[16];

extern void *func_ov020_022761e8(Ov020SpriteEffect *effects, int effectId, int flags, Ov020EffectPoint *start, Ov020EffectPoint *end);
extern void *Script_FindObject(Script *script, int type, int index);
extern void ScriptObject_SetValue(void *object, int index, int value);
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

int func_ov020_0226fa8c(Ov020Animation *self) {
    switch (self->step) {
    case 0:
        data_ov020_02283560.unk4 = 0;
        self->step = 1;
        self->timer = 0;
        break;
    case 1: {
        void *object;

        if (self->timer < 45) {
            break;
        }
        object = Script_FindObject(func_ov020_022761e8(data_ov020_02284280,0x18, self->argument, 0, 0), 6, 0);
        ScriptObject_SetValue(object, 13, self->argument);
        self->step = 2;
        self->timer = 0;
        break;
    }
    case 2: {
        Ov020SpriteEffect *array = data_ov020_02284280;

        if (self->argument == 5) {
            if (self->timer == 9 || self->timer == 24 || self->timer == 39 || self->timer == 54 ||
                    self->timer == 69) {
                Sound_PlayEffect(0x65, -1, 0, 1);
            }
            if (self->timer == 180) {
                Sound_PlayEffect(0x66, -1, 0, 1);
            }
        } else if (self->timer == 24) {
            Sound_PlayEffect(0x6b, -1, 0, 1);
        }
        if (!contains(array, 0x18)) {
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
        data_ov020_02283560.unk4 = 1;
        self->recovery = 12;
        self->mode = 0;
        return 0;
    }
    self->timer++;
    return 1;
}
