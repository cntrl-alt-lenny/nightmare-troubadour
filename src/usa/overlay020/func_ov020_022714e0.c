#include "../game/ov020_board.h"

typedef unsigned short u16;

typedef struct {
    char pad0[0xbd2];
    Ov020BoardLocation from;
    Ov020BoardLocation to;
    char padBD6[0x1a];
    Ov020EffectPoint start;
    Ov020EffectPoint end;
} Ov020Animation;

extern int func_ov020_02271354(void *unused, int player, int area, int index, Ov020EffectPoint *out);

int func_ov020_022714e0(Ov020Animation *self, Ov020BoardLocation from, Ov020BoardLocation to) {
    self->from = from;
    func_ov020_02271354(self, from.player, from.area, from.index, &self->start);
    self->to = to;
    func_ov020_02271354(self, to.player, to.area, to.index, &self->end);
    return 1;
}
