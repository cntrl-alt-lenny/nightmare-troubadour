typedef signed char s8;
typedef unsigned short u16;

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
    char pad0[0xbbc];
    int mode;
    int argument;
    int cardId;
    int step;
    int timer;
    Ov020BoardLocation selected;
    char padBD2[0xbe4 - 0xbd2];
    Ov020EffectPoint position;
    char padBF0[0xc14 - 0xbf0];
    int materialIds[3];
    int nextMaterial;
    int recovery;
    int unkC28;
    int hideCardTicks;
    char padC30[0xc78 - 0xc30];
    int signalMaterial;
} Ov020Animation;

typedef struct Ov020BoardEntries Ov020BoardEntries;
struct SoundEntry;

extern Ov020BoardEntries data_ov020_02282ec4;
extern Ov020SpriteEffect data_ov020_02284280[16];
extern Ov020BoardCard *Ov020_FetchBoardCardEntry(Ov020BoardEntries *board, int player, int area, int index);
extern void *func_ov020_022761e8(Ov020SpriteEffect *effects, int effectId, int flags, Ov020EffectPoint *position, int arg4);
extern struct SoundEntry *Sound_PlayEffect(int sound, int slot, int value, int flags);

static inline int contains(Ov020SpriteEffect *p, int id) {
    int i;

    for (i = 0; i < 16; i++, p++) {
        if (p->script && p->effectId == id) {
            return 1;
        }
    }
    return 0;
}

int func_ov020_02270eb8(Ov020Animation *self) {
    switch (self->step) {
    case 0: {
        Ov020BoardLocation selection = self->selected;
        Ov020SpriteEffect *array = data_ov020_02284280;
        Ov020BoardCard *entry = Ov020_FetchBoardCardEntry(&data_ov020_02282ec4,
                selection.player, selection.area, selection.index);
        int flags;

        if (self->timer < 15) {
            break;
        }
        flags = entry->location.battlePosition;
        func_ov020_022761e8(array, self->argument == 0 ? 0xd : 9, flags, &self->position, 0);
        self->materialIds[self->nextMaterial] = entry->active ? entry->cardId : 0xfe0;
        self->nextMaterial++;
        if (self->nextMaterial >= 3) {
            self->nextMaterial = 0;
        }
        self->signalMaterial = 0;
        self->step = 1;
        self->timer = 0;
        break;
    }
    case 1: {
        Ov020SpriteEffect *array = data_ov020_02284280;

        if (self->timer == 3) {
            Sound_PlayEffect(0x3f, -1, 0, 1);
        } else if (self->timer == 45) {
            self->signalMaterial = 1;
        }
        if (contains(array, self->argument == 0 ? 0xd : 9)) {
            break;
        }
        self->step = 2;
        self->timer = 0;
        break;
    }
    case 2:
        self->signalMaterial = 0;
        self->recovery = 12;
        self->hideCardTicks = 3;
        self->mode = 0;
        return 0;
    }
    self->timer += 1;
    return 1;
}
