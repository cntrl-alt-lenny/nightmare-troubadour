#include "game/scene2d.h"
#include "game/ov020_view.h"
#include "game/ov020_board.h"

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

extern int func_ov020_022736c8(void *unused, int player, int area, int index, Ov020EffectPoint *out);
extern void *Script_FindObject(Script *script, int type, int index);
extern void ScriptObject_SetValue(void *object, int index, int value);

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
        Ov020SpriteEffect *effects = data_ov020_02284280.slots;
        Ov020BoardEntries *board = &data_ov020_02282ec4.entries;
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
        Ov020SpriteEffect *effects = data_ov020_02284280.slots;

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
