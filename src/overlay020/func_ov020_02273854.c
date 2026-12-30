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
    char pad0[0xbd2];
    Ov020BoardLocation from;
    Ov020BoardLocation to;
    char padBD6[0x1a];
    Ov020EffectPoint start;
    Ov020EffectPoint end;
} Ov020Animation;

extern int func_ov020_022736c8(void *unused, int player, int area, int index, Ov020EffectPoint *out);

int func_ov020_02273854(Ov020Animation *self, Ov020BoardLocation from, Ov020BoardLocation to) {
    self->from = from;
    func_ov020_022736c8(self, from.player, from.area, from.index, &self->start);
    self->to = to;
    func_ov020_022736c8(self, to.player, to.area, to.index, &self->end);
    return 1;
}
