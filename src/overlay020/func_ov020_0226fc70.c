typedef unsigned int u32;

typedef struct {
    char pad0[0x924];
    char unk924[5][0x28];
    char pad9ec[0x1d0];
    int unkbbc;
    char padbc0[8];
    int unkbc8;
    int unkbcc;
    char padbd0[0x54];
    int unkc24;
} Ov020Animation;

typedef struct {
    int unk0;
    int unk4;
} Unk_02283560;

typedef struct {
    int script;
    int effectId;
} Ov020SpriteEffect;

typedef struct Ov020EffectPoint Ov020EffectPoint;
typedef struct SoundEntry SoundEntry;

extern Unk_02283560 data_ov020_02283560;
extern Ov020SpriteEffect data_ov020_02284280[16];
extern const char data_ov020_0227f66c[];
extern const int data_ov020_0227f590[5];
extern int func_ov020_02256dcc(void);
extern int func_0202d1d0(u32 id, int volume, int frames);
extern int sprintf(char *dst, const char *fmt, ...);
extern void *func_ov020_022761e8(Ov020SpriteEffect *effects, int effectId, int flags, Ov020EffectPoint *position, int arg4);
extern SoundEntry *Sound_PlayEffect(u32 id, int slot, int value, int flags);

static inline int isEffectRunning(int i, Ov020SpriteEffect *effect) {
    for (; i < 16; i++, effect++) {
        if (effect->script && effect->effectId == 0x15) {
            return 1;
        }
    }
    return 0;
}

int func_ov020_0226fc70(Ov020Animation *self) {
    switch (self->unkbc8) {
    case 0:
        data_ov020_02283560.unk4 = 0;
        self->unkbc8 = 1;
        self->unkbcc = 0;
        break;
    case 1:
        if (self->unkbcc == 8) {
            func_0202d1d0(func_ov020_02256dcc(), 0, 30);
        }
        if (self->unkbcc == 39) {
            Sound_PlayEffect(0x2c, -1, 0, 1);
        }
        if (self->unkbcc >= 45) {
            int i;

            func_ov020_022761e8(data_ov020_02284280, 0x15, 0, 0, 0);
            for (i = 0; i < 5; i++) {
                sprintf(self->unk924[i], data_ov020_0227f66c, data_ov020_0227f590[i]);
            }
            self->unkbc8 = 2;
            self->unkbcc = 0;
        }
        break;
    case 2: {
        Ov020SpriteEffect *effects = data_ov020_02284280;

        if (self->unkbcc == 55 || self->unkbcc == 70 || self->unkbcc == 85 || self->unkbcc == 100 ||
                self->unkbcc == 115) {
            Sound_PlayEffect(0x56, -1, 0, 1);
        }
        if (self->unkbcc == 190) {
            Sound_PlayEffect(0x54, -1, 0, 1);
        }
        if (isEffectRunning(0, effects)) {
            break;
        }
        func_ov020_022761e8(effects, 0x16, 0, 0, 0);
        self->unkbc8 = 3;
        self->unkbcc = 0;
        break;
    }
    case 3:
        if (self->unkbcc == 225) {
            Sound_PlayEffect(0x55, -1, 0, 1);
        }
        if (self->unkbcc >= 300) {
            self->unkbc8 = 4;
            self->unkbcc = 0;
        }
        break;
    case 4:
        if (self->unkbcc >= 15) {
            self->unkbc8 = 5;
            self->unkbcc = 0;
        }
        break;
    case 5:
        data_ov020_02283560.unk4 = 1;
        self->unkc24 = 12;
        self->unkbbc = 0;
        return 0;
    }
    self->unkbcc++;
    return 1;
}
