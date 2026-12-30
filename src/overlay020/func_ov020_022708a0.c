typedef signed char s8;
typedef unsigned short u16;
typedef unsigned int u32;

typedef struct {
    u16 player : 1;
    u16 area : 5;
    u16 index : 8;
    u16 faceUp : 1;
    u16 battlePosition : 1;
} Ov020BoardLocation;

typedef struct Ov020BoardCard {
    s8 active;
    s8 extraRotation;
    s8 angle;
    s8 flip;
    short moveTicks;
    short x, y;
    Ov020BoardLocation location;
    int cardId;
    int flashTicks;
} Ov020BoardCard;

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
    int unkBC4;
    int step;
    int timer;
    Ov020BoardLocation selected;
    char padBD2[0xbe4 - 0xbd2];
    Ov020EffectPoint position;
    char padBF0[0xc24 - 0xbf0];
    int recovery;
    char padC28[0xc7c - 0xc28];
    int revealed;
} Ov020Animation;

typedef struct {
    int enabled;
    int visible;
} Ov020DuelStatus;

typedef struct Ov020BoardEntries Ov020BoardEntries;
typedef struct SoundEntry SoundEntry;

extern Ov020BoardEntries data_ov020_02282ec4;
extern Ov020DuelStatus data_ov020_02283560;
extern Ov020SpriteEffect data_ov020_02284280[16];
extern const char data_ov020_0227f66c[];
extern const char data_ov020_0227f658[];

extern Ov020BoardCard *Ov020_FetchBoardCardEntry(Ov020BoardEntries *board, int player, int area, int index);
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

int func_ov020_022708a0(Ov020Animation *self) {
    switch (self->step) {
    case 0: {
        Ov020BoardLocation selection = self->selected;
        Ov020BoardCard *card = Ov020_FetchBoardCardEntry(&data_ov020_02282ec4, selection.player, selection.area, selection.index);

        func_ov020_022761e8(data_ov020_02284280, 0x26, 0, &self->position, 0);
        {
            char *path = self->paths[0];
            int shownId;

            if (card->active) {
                shownId = card->cardId;
            } else {
                shownId = 0xfe0;
            }
            sprintf(path, data_ov020_0227f66c, shownId);
        }
        sprintf(self->paths[1], data_ov020_0227f658);
        data_ov020_02283560.visible = 0;
        self->revealed = 0;
        self->step = 1;
        self->timer = 0;
        break;
    }
    case 1: {
        Ov020SpriteEffect *effects = data_ov020_02284280;

        if (self->timer == 0x30) {
            Sound_PlayEffect(0x33, -1, 0, 1);
        }
        if (self->timer == 0x4e) {
            self->revealed = 1;
        }
        if (!contains(effects, 0x26)) {
            self->step = 2;
            self->timer = 0;
        }
        break;
    }
    case 2:
        data_ov020_02283560.visible = 1;
        self->revealed = 0;
        self->recovery = 0xc;
        self->mode = 0;
        return 0;
    }
    self->timer++;
    return 1;
}
