typedef unsigned short u16;
typedef unsigned int u32;

typedef struct {
    int x, y, z;
} Ov020EffectPoint;

typedef struct {
    int script;
    int effectId;
} Ov020SpriteEffect;

typedef struct {
    int unk0;
    int localPlayer;
} Ov020DuelInfo;

typedef struct {
    char pad0[0x924];
    char paths[16][0x28];
    char padba4[0xbbc - 0xba4];
    int mode;
    u32 argument;
    int unkbc4;
    int step;
    int timer;
    char padbd0[0xbe4 - 0xbd0];
    Ov020EffectPoint position;
    char padbf0[0xc24 - 0xbf0];
    int recovery;
    char padc28[0xc40 - 0xc28];
    int unkc40;
    int unkc44;
    int unkc48;
} Ov020Animation;

typedef struct SoundEntry SoundEntry;

extern Ov020DuelInfo gOv020_DuelInfo;
extern Ov020SpriteEffect data_ov020_02284280[16];
extern const char data_ov020_0227f644[];

extern void *func_ov020_022761e8(Ov020SpriteEffect *effects, int effectId, int flags, Ov020EffectPoint *position, int arg4);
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

int func_ov020_0226f4b0(Ov020Animation *self) {
    switch (self->step) {
    case 0: {
        Ov020SpriteEffect *array = data_ov020_02284280;

        self->unkc44 = (u16)self->argument;
        self->unkc40 = (u16)(self->argument >> 16);
        func_ov020_022761e8(array, 0x25,
                (self->unkc40 & 0xff) | (self->unkc44 == gOv020_DuelInfo.localPlayer ? 0 : 0x100),
                &self->position, 0);
        sprintf(self->paths[6], data_ov020_0227f644);
        self->unkc48 = 1;
        self->step = 1;
        self->timer = 0;
        break;
    }
    case 1: {
        Ov020SpriteEffect *array = data_ov020_02284280;

        if (self->timer == 60) {
            self->unkc48 = 0;
            Sound_PlayEffect(0x33, -1, 0, 1);
        }
        if (!contains(array, 0x25)) {
            self->step = 2;
            self->timer = 0;
        }
        break;
    }
    case 2:
        self->unkc48 = 1;
        self->recovery = 12;
        self->mode = 0;
        return 0;
    }
    self->timer += 1;
    return 1;
}
