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
    int unk0;
    char pad4[0x24];
} Ov020Entry;

typedef struct Script Script;

typedef struct {
    Script *script;
    char pad4[0x30];
    Ov020Entry entries[8];
} Ov020Entries;

typedef struct {
    Ov020Entries view;
    char pad174[0x924 - 0x174];
    char paths[2][0x28];
    char pad974[0xbbc - 0x974];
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
    char padc28[0xc5c - 0xc28];
    int cardId;
    int unkc60;
    int unkc64;
    int unkc68;
    int unkc6c;
    int unkc70;
    int unkc74;
} Ov020Animation;

typedef struct {
    int unk0;
    int unk4;
} Unk_02283560;

typedef struct {
    short id;
    char pad2[6];
    short unk8;
    short unka;
    short unkc;
    short unke;
    short unk10;
    short unk12;
} Unk_0206bd90;

typedef struct {
    short id;
    char pad2[0x16];
} Unk_0206c0e0;

typedef struct Ov020BoardEntries Ov020BoardEntries;
struct SoundEntry;

extern Ov020BoardEntries data_ov020_02282ec4;
extern Unk_02283560 data_ov020_02283560;
extern Ov020SpriteEffect data_ov020_02284280[16];
extern const char data_ov020_0227f66c[];
extern const char data_ov020_0227f658[];

extern Ov020BoardCard *Ov020_FetchBoardCardEntry(Ov020BoardEntries *board, int player, int area, int index);
extern int Card_IsToon(int id);
extern Unk_0206bd90 *func_ov020_02272b98(void *unused, int cardId, int allowFallback);
extern Unk_0206c0e0 *func_ov020_02272bd4(void *unused, int id, int allowFallback);
extern void *func_ov020_022761e8(Ov020SpriteEffect *effects, int effectId, int flags, Ov020EffectPoint *position, int arg4);
extern int sprintf(char *dst, const char *fmt, ...);
extern struct SoundEntry *Sound_PlayEffect(int sound, int slot, int value, int flags);
extern int func_ov020_02256dcc(void);
extern int func_0202d1d0(int arg0, int arg1, int arg2);
extern void *Script_FindObject(Script *script, int type, int index);
extern void ScriptObject_SetValue(void *object, int index, int value);
extern int Script_GetSharedValue(int index);
extern int func_ov020_02272c94(Ov020Entries *view);

static inline int contains(Ov020SpriteEffect *p, int id) {
    int i;

    for (i = 0; i < 16; i++, p++) {
        if (p->script && p->effectId == id) {
            return 1;
        }
    }
    return 0;
}

static inline int isInRange(int id) {
    return (u32)(id - 0x1386) <= 2;
}

int func_ov020_0227253c(Ov020Animation *self) {
    switch (self->step) {
    case 0: {
        Ov020BoardLocation selection = self->selected;
        Ov020BoardCard *card = Ov020_FetchBoardCardEntry(&data_ov020_02282ec4, selection.player, selection.area, selection.index);

        data_ov020_02283560.unk4 = 0;
        self->cardId = card->active ? card->cardId : 0xfe0;
        self->unkc60 = 0;
        self->unkc64 = 0;
        self->unkc68 = 0;
        self->unkc6c = 0;
        self->unkc70 = 0;
        self->unkc74 = self->argument == 2 ? 1 : 0;
        self->step = 1;
        self->timer = 0;
        break;
    }
    case 1: {
        Ov020SpriteEffect *array = data_ov020_02284280;
        int flags;
        int effectId;

        if (self->timer < 15) {
            break;
        }
        flags = Card_IsToon(self->cardId) && func_ov020_02272b98(self, self->cardId, 0) ? 1 : 0;
        if (self->argument == 2) {
            effectId = 0x1f;
        } else if (isInRange(self->cardId)) {
            effectId = 0x1d;
        } else if (Card_IsToon(self->cardId)) {
            effectId = 0x10;
        } else {
            effectId = self->argument == 1 ? 0x12 : 0x1b;
        }
        func_ov020_022761e8(array, effectId, flags, &self->position, 0);
        if (self->argument != 2) {
            self->step = 2;
            self->timer = 0;
            break;
        }
        sprintf(self->paths[0], data_ov020_0227f66c, self->cardId);
        sprintf(self->paths[1], data_ov020_0227f658);
        self->step = 5;
        self->timer = 0;
        break;
    }
    case 2: {
        int wait;
        Unk_0206bd90 *view;

        if (isInRange(self->cardId)) {
            wait = 0x48;
        } else if (Card_IsToon(self->cardId)) {
            wait = 0x18;
        } else {
            wait = self->argument == 1 ? 0x45 : 0x18;
        }
        if (self->timer == 30 && func_ov020_02272b98(self, self->cardId, 0) && isInRange(self->cardId)) {
            Sound_PlayEffect(0x53, -1, 0, 1);
        }
        if (self->timer == wait - 16 && func_ov020_02272b98(self, self->cardId, 0) && self->cardId != 0x1386 && self->cardId != 0x1387 && self->cardId != 0x1388) {
            func_0202d1d0(func_ov020_02256dcc(), 0, 15);
        }
        if (self->timer < wait) {
            break;
        }
        view = func_ov020_02272b98(self, self->cardId, 0);
        if (view == 0) {
            func_ov020_02272bd4(self, self->cardId, 1);
        }
        if (view != 0) {
            void *object = Script_FindObject(self->view.script, 1, 0);
            int effectId;

            ScriptObject_SetValue(object, 6, view->unk8);
            ScriptObject_SetValue(object, 7, view->unka);
            ScriptObject_SetValue(object, 8, view->unkc);
            ScriptObject_SetValue(object, 9, view->unke);
            ScriptObject_SetValue(object, 10, view->unk10);
            ScriptObject_SetValue(object, 11, view->unk12);
            if (self->cardId != 0x1386 && self->cardId != 0x1387 && self->cardId != 0x1388) {
                Sound_PlayEffect(0x27, -1, 0, 1);
            }
            effectId = -1;
            switch (self->cardId) {
            case 0x129e:
                effectId = 0x1e;
                break;
            case 0x1386:
                effectId = 0x20;
                break;
            case 0x1387:
                effectId = 0x21;
                break;
            case 0x1388:
                effectId = 0x22;
                break;
            case 0x154b:
                effectId = 0x23;
                break;
            }
            if (effectId >= 0) {
                func_ov020_022761e8(data_ov020_02284280, effectId, 0, &self->position, 0);
            }
            self->unkc64 = 1;
            self->unkc60 = 1;
            self->step = 3;
            self->timer = 0;
        } else {
            Sound_PlayEffect(self->argument == 0 ? 0x50 : 0x51, -1, 0, 1);
            self->unkc68 = 1;
            self->unkc6c = 1;
            self->step = 4;
            self->timer = 0;
        }
        break;
    }
    case 3:
        if (isInRange(self->cardId)) {
            if (self->timer == 14) {
                func_0202d1d0(func_ov020_02256dcc(), 0, 15);
            } else if (self->timer == 30) {
                Sound_PlayEffect(0x28, -1, 0, 1);
            }
        }
        if (Script_GetSharedValue(1) & 2) {
            break;
        }
        func_0202d1d0(func_ov020_02256dcc(), 0x7f, 15);
        func_ov020_02272c94(&self->view);
        self->unkc60 = 0;
        self->step = 6;
        self->timer = 0;
        break;
    case 4:
        if (self->timer < 60) {
            break;
        }
        func_ov020_02272c94(&self->view);
        self->step = 6;
        self->timer = 0;
        break;
    case 5: {
        Ov020SpriteEffect *array = data_ov020_02284280;

        if (self->timer == 30) {
            self->unkc70 = 1;
            Sound_PlayEffect(0x51, -1, 0, 1);
        } else if (self->timer == 78) {
            self->unkc70 = 0;
        } else if (self->timer == 105) {
            self->unkc74 = 0;
            Sound_PlayEffect(0x33, -1, 0, 1);
        }
        if (!contains(array, 0x1f)) {
            self->step = 6;
            self->timer = 0;
        }
        break;
    }
    case 6:
        data_ov020_02283560.unk4 = 1;
        self->recovery = 12;
        self->mode = 0;
        self->unkc68 = 0;
        self->unkc6c = 0;
        self->unkc70 = 0;
        self->unkc74 = 0;
        return 0;
    }
    self->timer += 1;
    return 1;
}
