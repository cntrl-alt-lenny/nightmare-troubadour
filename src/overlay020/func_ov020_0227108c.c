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

typedef struct Script Script;

typedef struct {
    Script *main;
    char pad4[0xbbc - 0x4];
    int mode;
    int argument;
    int cardId;
    int step;
    int timer;
    Ov020BoardLocation selected;
    Ov020BoardLocation from;
    Ov020BoardLocation to;
    char padBD6[0xc24 - 0xbd6];
    int recovery;
} Ov020Animation;

typedef struct Ov020BoardEntries Ov020BoardEntries;
typedef struct SoundEntry SoundEntry;

extern Ov020BoardEntries data_ov020_02282ec4;
extern Ov020SpriteEffect data_ov020_02284280[16];

extern Ov020BoardCard *Ov020_FetchBoardCardEntry(Ov020BoardEntries *board, int player, int area, int index);
extern int func_ov020_022736c8(void *unused, int player, int area, int index, Ov020EffectPoint *out);
extern void *func_ov020_022761e8(Ov020SpriteEffect *effects, int effectId, int flags, Ov020EffectPoint *position, Ov020EffectPoint *target);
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

int func_ov020_0227108c(Ov020Animation *self) {
    switch (self->step) {
    case 0: {
        Ov020SpriteEffect *effects = data_ov020_02284280;
        Ov020BoardEntries *board = &data_ov020_02282ec4;
        Ov020BoardCard *card;
        Ov020EffectPoint start;
        Ov020EffectPoint end;
        void *object;

        if (self->timer < 15) {
            break;
        }
        card = Ov020_FetchBoardCardEntry(board, self->to.player, self->to.area, self->to.index);
        func_ov020_022736c8(self, self->from.player, self->from.area, self->from.index, &start);
        func_ov020_022736c8(self, self->to.player, self->to.area, self->to.index, &end);
        func_ov020_022761e8(effects, 12, card->location.battlePosition, &start, &end);
        object = Script_FindObject(self->main, 1, 0);
        ScriptObject_SetValue(object, 6, end.x);
        ScriptObject_SetValue(object, 7, end.y);
        ScriptObject_SetValue(object, 8, end.z - 0x40);
        ScriptObject_SetValue(object, 9, end.x);
        ScriptObject_SetValue(object, 10, 0x60);
        ScriptObject_SetValue(object, 11, end.z + 0x60);
        self->step = 1;
        self->timer = 0;
        break;
    }
    case 1: {
        Ov020SpriteEffect *effects = data_ov020_02284280;

        if (self->timer == 70) {
            Sound_PlayEffect(0x3c, -1, 0, 1);
        }
        if (!contains(effects, 12)) {
            self->step = 2;
            self->timer = 0;
        }
        break;
    }
    case 2:
        self->recovery = 12;
        self->mode = 0;
        return 0;
    }
    self->timer += 1;
    return 1;
}
