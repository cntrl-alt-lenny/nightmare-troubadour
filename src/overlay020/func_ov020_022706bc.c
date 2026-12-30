typedef unsigned short u16;

typedef struct Script Script;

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
    Script *script;
    int effectId;
} Ov020SpriteEffect;

typedef struct {
    char pad0[0xa14];
    char paths[2][0x28];
    char padA64[0xbbc - 0xa64];
    int mode;
    int argument;
    int cardId;
    int step;
    int timer;
    char padBD0[2];
    Ov020BoardLocation from;
    Ov020BoardLocation to;
    char padBD6[0xbf0 - 0xbd6];
    Ov020EffectPoint start;
    Ov020EffectPoint end;
    char padC08[0xc24 - 0xc08];
    int recovery;
} Ov020Animation;

extern Ov020SpriteEffect data_ov020_02284280[16];
extern const char data_ov020_0227f680[];
extern const char data_ov020_0227f644[];

extern int func_ov020_022736c8(void *unused, int player, int area, int index, Ov020EffectPoint *out);
extern void *func_ov020_022761e8(Ov020SpriteEffect *effects, int effectId, int flags, Ov020EffectPoint *start, Ov020EffectPoint *end);
extern int sprintf(char *dst, const char *fmt, ...);

int func_ov020_022706bc(Ov020Animation *self) {
    switch (self->step) {
    case 0: {
        Ov020SpriteEffect *array = data_ov020_02284280;
        int flags = (self->from.battlePosition ? 1 : 0) | (self->from.faceUp ? 2 : 0) |
                (self->from.area == 11 ? 4 : 0) | (self->to.battlePosition ? 0x10 : 0) |
                (self->to.faceUp ? 0x20 : 0) | (self->to.area == 11 ? 0x40 : 0);

        if (self->from.area == 11) {
            self->start.y += 29;
        }
        func_ov020_022736c8(self, self->to.player, self->to.area, self->to.index, &self->end);
        if (self->to.area == 11) {
            self->end.y += 29;
        }
        func_ov020_022761e8(array, 0x24, flags, &self->start, &self->end);
        sprintf(self->paths[0], data_ov020_0227f680, self->cardId);
        sprintf(self->paths[1], data_ov020_0227f644);
        self->step = 1;
        self->timer = 0;
    }
    /* fall through */
    case 1:
    case 2:
        self->recovery = 12;
        self->mode = 0;
        return 0;
    }
    self->timer++;
    return 1;
}
