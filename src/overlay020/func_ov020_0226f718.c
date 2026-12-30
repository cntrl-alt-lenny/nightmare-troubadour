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
    int enabled;
    int visible;
} Ov020DuelStatus;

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

typedef struct SoundEntry SoundEntry;

extern Ov020DuelStatus data_ov020_02283560;
extern Ov020SpriteEffect data_ov020_02284280[16];
extern const char data_ov020_0227f658[];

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

int func_ov020_0226f718(Ov020Animation *self) {
    switch (self->step) {
    case 0:
        data_ov020_02283560.visible = 0;
        self->step = 1;
        self->timer = 0;
        break;
    case 1:
        if (self->timer < 15) {
            break;
        }
        func_ov020_022761e8(data_ov020_02284280, 0xb, self->selected.player, &self->position, 0);
        sprintf(self->paths[0], data_ov020_0227f658);
        self->step = 2;
        self->timer = 0;
        break;
    case 2: {
        Ov020SpriteEffect *array = data_ov020_02284280;
        int frame = self->timer;

        if (frame == 15 || frame == 30 || frame == 45 || frame == 60 || frame == 65 || frame == 70) {
            Sound_PlayEffect(0x33, -1, 0, 1);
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
        data_ov020_02283560.visible = 1;
        self->recovery = 12;
        self->mode = 0;
        return 0;
    }
    self->timer += 1;
    return 1;
}
