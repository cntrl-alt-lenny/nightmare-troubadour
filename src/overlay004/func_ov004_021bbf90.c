typedef unsigned short u16;

#define OBJ_PALETTE ((u16 *)0x05000600)

#define OBJ_PALETTE ((u16 *)0x05000600)

#define OBJ_PALETTE_ROW_1 ((u16 *)0x05000620)

typedef struct {
    char pad0[0x1c];
    int unk1C;
} Unk021bbf90;

extern const u16 data_ov004_021bdd14[];

int func_ov004_021bbf90(Unk021bbf90 *self) {
    u16 colors[16];
    int t;
    int i;

    t = self->unk1C;
    if (t > 30) {
        t = 60 - t;
    }
    for (i = 0; i < 16; i++) {
        int r = data_ov004_021bdd14[i] & 0x1f;
        int g = (data_ov004_021bdd14[i] >> 5) & 0x1f;
        int b = (data_ov004_021bdd14[i] >> 10) & 0x1f;

        int newR = (r * t + (r + 0x5d) / 4 * (30 - t)) / 30;
        int newG = (g * t + (g + 0x5d) / 4 * (30 - t)) / 30;
        int newB = (b * t + (b + 0x5d) / 4 * (30 - t)) / 30;

        colors[i] = (newR & 0x1f) | ((u16)((newB & 0x1f) << 10) | ((newG & 0x1f) << 5));
    }
    for (i = 0; i < 16; i++) {
        OBJ_PALETTE_ROW_1[i] = colors[i];
    }
    self->unk1C++;
    if (self->unk1C >= 60) {
        self->unk1C = 0;
    }
    return 1;
}
