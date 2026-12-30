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
    int unkbc4;
    int step;
    int timer;
    Ov020BoardLocation selected;
    char padbd2[0xbe4 - 0xbd2];
    Ov020EffectPoint position;
    char padbf0[0xc24 - 0xbf0];
    int recovery;
    char padc28[0xc54 - 0xc28];
    int sameZone;
} Ov020Animation;

typedef struct Ov020BoardEntries Ov020BoardEntries;

extern Ov020BoardEntries data_ov020_02282ec4;
extern Ov020SpriteEffect data_ov020_02284280[16];

extern Ov020BoardCard *Ov020_FetchBoardCardEntry(Ov020BoardEntries *board, int player, int area, int index);
extern void *func_ov020_022761e8(Ov020SpriteEffect *effects, int effectId, int flags, Ov020EffectPoint *position, int arg4);

static inline int contains(int i) {
    Ov020SpriteEffect *p = data_ov020_02284280;

    for (; i < 16; i++, p++) {
        if (p->script && p->effectId == 6) {
            return 1;
        }
    }
    return 0;
}

int func_ov020_02270d6c(Ov020Animation *self) {
    switch (self->step) {
    case 0: {
        Ov020SpriteEffect *array = data_ov020_02284280;
        Ov020BoardLocation selection = self->selected;
        Ov020BoardCard *card = Ov020_FetchBoardCardEntry(&data_ov020_02282ec4, selection.player, selection.area, selection.index);
        int rotated = card->location.battlePosition ? 1 : 0;
        int zoneFlag = self->sameZone != 0 ? 2 : 0;

        func_ov020_022761e8(array, 6, zoneFlag | rotated, &self->position, 0);
        self->step = 1;
        self->timer = 0;
        break;
    }
    case 1:
        if (!contains(0)) {
            self->step = 2;
            self->timer = 0;
        }
        break;
    case 2:
        self->recovery = 12;
        self->mode = 0;
        return 0;
    }
    self->timer += 1;
    return 1;
}
