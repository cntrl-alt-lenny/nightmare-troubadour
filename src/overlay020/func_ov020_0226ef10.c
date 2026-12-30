typedef struct Ov020Animation {
    char pad0[0xbbc];
    int unkbbc;
    char padbc0[8];
    int unkbc8;
    int unkbcc;
    char padbd0[0x54];
    int unkc24;
} Ov020Animation;

int func_ov020_0226ef10(Ov020Animation *self) {
    switch (self->unkbc8) {
    case 0:
        self->unkbc8 = 1;
        self->unkbcc = 0;
        break;
    case 1:
        if (self->unkbcc >= 0x96) {
            self->unkbc8 = 2;
            self->unkbcc = 0;
        }
        break;
    case 2:
        self->unkc24 = 0xc;
        self->unkbbc = 0;
        return 0;
    }
    self->unkbcc++;
    return 1;
}
