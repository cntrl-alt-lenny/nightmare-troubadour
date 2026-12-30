typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

typedef struct {
    char pad0[0xbbc];
    int unkbbc;
    u32 unkbc0;
    char padbc4[4];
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
extern void *func_ov020_022761e8(Ov020SpriteEffect *effects, int effectId, int flags, Ov020EffectPoint *position, int arg4);
extern SoundEntry *Sound_PlayEffect(u32 id, int slot, int value, int flags);

static inline int highHalf(u32 packed) {
    return (packed >> 16) & 0xffff;
}

static inline int coinPlaying(Ov020SpriteEffect *effect, int i) {
    for (; i < 16; i++, effect++) {
        if (effect->script && effect->effectId == 8) {
            return 1;
        }
    }
    return 0;
}

int func_ov020_0226f0c8(Ov020Animation *self) {
    switch (self->unkbc8) {
    case 0:
        data_ov020_02283560.unk4 = 0;
        self->unkbc8 = 1;
        self->unkbcc = 0;
        break;
    case 1: {
        u32 packed;
        int tossCount, calledSide, results;
        if (self->unkbcc < 15) {
            break;
        }
        packed = self->unkbc0;
        tossCount = (u16)packed;
        calledSide = (u8)(u16)highHalf(packed);
        results = (u8)((u16)highHalf(packed) >> 8);
        func_ov020_022761e8(data_ov020_02284280, 8,
                (u8)tossCount | ((calledSide & 15) << 8) | ((results & 15) << 12), 0, 0);
        self->unkbc8 = 2;
        self->unkbcc = 0;
        break;
    }
    case 2: {
        Ov020SpriteEffect *effects = data_ov020_02284280;
        u32 packed = self->unkbc0;
        int tossCount = (u16)packed;
        int calledSide = (u8)(u16)highHalf(packed);
        int results = (u8)((u16)highHalf(packed) >> 8);

        if (self->unkbcc == 45 || self->unkbcc == 99) {
            Sound_PlayEffect(0x37, -1, 0, 1);
        }
        if (tossCount != 1) {
            if (self->unkbcc == 35 || self->unkbcc == 55 || self->unkbcc == 89 || self->unkbcc == 109) {
                Sound_PlayEffect(0x37, -1, 0, 1);
            }
        }
        if (self->unkbcc == 165) {
            int matched = 0;
            int i;
            for (i = 0; i < tossCount; i++) {
                if ((calledSide & 1) == ((results >> i) & 1)) {
                    matched = 1;
                    break;
                }
            }
            if (matched) {
                Sound_PlayEffect(0x4e, -1, 0, 1);
            }
        }
        if (coinPlaying(effects, 0)) {
            break;
        }
        self->unkbc8 = 3;
        self->unkbcc = 0;
        break;
    }
    case 3:
        if (self->unkbcc >= 15) {
            self->unkbc8 = 4;
            self->unkbcc = 0;
        }
        break;
    case 4:
        data_ov020_02283560.unk4 = 1;
        self->unkc24 = 12;
        self->unkbbc = 0;
        return 0;
    }
    self->unkbcc++;
    return 1;
}
