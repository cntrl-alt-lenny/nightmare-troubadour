typedef unsigned short u16;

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
    int unk0;
    char pad4[0x24];
} Ov020Entry;

typedef struct {
    char pad0[0x34];
    Ov020Entry entries[8];
} Ov020Entries;

typedef struct {
    Ov020Entries view;
    char pad174[0x924 - 0x174];
    char paths[2][0x28];
    char pad974[0xbbc - 0x974];
    int mode;
    int argument;
    int cardId;
    int step;
    int timer;
    Ov020BoardLocation selected;
    char padBD2[0xbe4 - 0xbd2];
    Ov020EffectPoint position;
    char padBF0[0xc24 - 0xbf0];
    int recovery;
} Ov020Animation;

typedef struct {
    int unk0;
    int unk4;
} Unk_02283560;

struct SoundEntry;

extern Ov020SpriteEffect data_ov020_02284280[16];
extern const char data_ov020_0227f66c[];
extern const char data_ov020_0227f658[];
extern Unk_02283560 data_ov020_02283560;
extern int sprintf(char *dst, const char *fmt, ...);
extern int func_ov020_02272c94(Ov020Entries *view);
extern void *func_ov020_022761e8(Ov020SpriteEffect *effects, int effectId, int flags, Ov020EffectPoint *position, int arg4);
extern struct SoundEntry *Sound_PlayEffect(int sound, int slot, int value, int flags);

static inline int contains(Ov020SpriteEffect *p, int onBoard) {
    int i;
    int id = onBoard ? 1 : 2;

    for (i = 0; i < 16; i++, p++) {
        if (p->script && p->effectId == id) {
            return 1;
        }
    }
    return 0;
}

int func_ov020_022712b4(Ov020Animation *self) {
    switch (self->step) {
    case 0: {
        Ov020BoardLocation selection = self->selected;
        Ov020SpriteEffect *array = data_ov020_02284280;
        int onBoard = selection.area < 16 ? 1 : 0;
        int flags = selection.area == 14 ? 1 : 0;

        func_ov020_022761e8(array, onBoard ? 1 : 2, flags, &self->position, 0);
        sprintf(self->paths[0], data_ov020_0227f66c, self->cardId);
        sprintf(self->paths[1], data_ov020_0227f658);
        Sound_PlayEffect(0x41, -1, 0, 1);
        data_ov020_02283560.unk4 = 0;
        self->step = 1;
        self->timer = 0;
        break;
    }
    case 1: {
        Ov020BoardLocation selection = self->selected;
        Ov020SpriteEffect *array = data_ov020_02284280;
        int onBoard = selection.area < 16 ? 1 : 0;

        if (contains(array, onBoard)) {
            break;
        }
        func_ov020_02272c94(&self->view);
        self->step = 2;
        self->timer = 0;
        break;
    }
    case 2:
        data_ov020_02283560.unk4 = 1;
        self->recovery = 12;
        self->mode = 0;
        return 0;
    }
    self->timer += 1;
    return 1;
}
