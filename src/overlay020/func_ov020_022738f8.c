typedef unsigned short u16;

typedef struct {
    u16 player : 1;
    u16 area : 5;
    u16 index : 8;
    u16 faceUp : 1;
    u16 battlePosition : 1;
} Ov020BoardLocation;

typedef union {
    u16 raw;
    Ov020BoardLocation location;
} Ov020Selection;

typedef struct {
    int x, y, z;
} Ov020EffectPoint;

typedef struct {
    char pad0[0xbbc];
    int mode;
    int argument;
    char padBC4[4];
    int unkBC8;
    int unkBCC;
    Ov020Selection selected;
    Ov020Selection from;
    Ov020BoardLocation to;
    char padBD6[4];
    Ov020BoardLocation current[2];
    Ov020BoardLocation last[2];
    char padBE2[2];
    Ov020EffectPoint position;
    Ov020EffectPoint start;
    Ov020EffectPoint end;
    char padC08[0x28];
    int unkC30;
    char padC34[0x20];
    int unkC54;
    char padC58[0x1c];
    int unkC74;
    char padC78[8];
    int unkC80;
    char padC84[0x10];
    void *unkC94[2];
} Ov020Animation;

typedef struct {
    char pad0[0x90];
    Ov020Selection unk90;
    Ov020Selection unk92;
} Unk_022833c4;

extern Unk_022833c4 data_ov020_022833c4;
extern int func_ov020_022736c8(void *unused, int player, int area, int index, Ov020EffectPoint *out);
extern int func_0201efbc(void *ptr);

#define SAME_ZONE(a, b) ((a).player == (b).player && (a).area == (b).area)

int func_ov020_022738f8(Ov020Animation *self, int mode, int argument) {
    self->mode = mode;
    self->argument = argument;
    self->unkBC8 = 0;
    self->unkBCC = 0;
    switch (mode) {
    case 1:
    case 2:
    case 3:
    case 4:
    case 6:
    case 7:
    case 8:
    case 9:
    case 11:
    case 13:
    case 20:
    case 21:
    case 22: {
        Ov020Selection selection;

        selection.raw = data_ov020_022833c4.unk90.raw;
        self->selected.raw = selection.raw;
        func_ov020_022736c8(self, selection.location.player, selection.location.area,
                selection.location.index, &self->position);
        break;
    }
    case 5:
    case 10:
    case 14: {
        Ov020Selection selection;

        selection.raw = data_ov020_022833c4.unk92.raw;
        self->selected.raw = selection.raw;
        func_ov020_022736c8(self, selection.location.player, selection.location.area,
                selection.location.index, &self->position);
        break;
    }
    case 12: {
        Ov020Selection selection;

        selection.raw = self->from.raw;
        self->selected.raw = selection.raw;
        func_ov020_022736c8(self, selection.location.player, selection.location.area,
                selection.location.index, &self->position);
        break;
    }
    }
    if (mode == 1) {
        self->unkC74 = self->argument == 2;
    }
    if (mode == 8) {
        self->unkC54 = SAME_ZONE(self->selected.location, self->current[0]) ||
                SAME_ZONE(self->selected.location, self->current[1]);
    } else if (mode != 3) {
        self->unkC54 = 0;
    }
    if (mode == 12) {
        self->unkC30 = 10;
    }
    if ((mode == 10 || mode == 9 || mode == 12) &&
            SAME_ZONE(self->from.location, self->current[self->from.location.player])) {
        if (self->unkC94[self->from.location.player] != 0) {
            if (self->unkC94[self->from.location.player] != (void *)-1) {
                func_0201efbc(self->unkC94[self->from.location.player]);
                self->unkC94[self->from.location.player] = (void *)-1;
            }
            self->current[self->from.location.player].player = self->from.location.player;
            self->current[self->from.location.player].area = 31;
            self->last[self->from.location.player].player = self->from.location.player;
            self->last[self->from.location.player].area = self->from.location.area;
        }
    }
    self->unkC80 = 0;
    return 1;
}
