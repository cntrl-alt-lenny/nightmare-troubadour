typedef unsigned short u16;

typedef struct {
    int unk0;
    int unk4;
    int unk8;
    int unkC;
    int unk10;
    int unk14;
    int unk18;
} Ov020Button;

typedef struct {
    int palette;
    const char *name;
} Ov020ButtonStyle;

typedef struct {
    u16 tiles[32];
} MapRow;

extern const Ov020ButtonStyle data_ov020_0227d7c8[];

extern void *G2S_GetBG2ScrPtr(void);
extern void *G2S_GetBG3ScrPtr(void);

static inline int IsPressed(Ov020Button *button) {
    if (button->unk0 != 0 && button->unk18 != 0) {
        return 1;
    } else {
        return 0;
    }
}

void func_ov020_022625c8(Ov020Button *button) {
    int picture;
    int tile;
    int y;
    int x;

    if (button->unk0 == 0 || button->unk8 == 14) {
        return;
    }
    if (button->unk8 >= 15) {
        if (IsPressed(button)) {
            picture = !(button->unk18 & 4);
        } else {
            picture = button->unk4;
        }
        tile = (data_ov020_0227d7c8[button->unk8].palette << 12) | (button->unk14 / 64 + picture * 16);
        for (y = 0; y < 4; y++) {
            for (x = 0; x < 4; x++) {
                MapRow *rows = (MapRow *)G2S_GetBG2ScrPtr();

                rows[button->unk10 + y].tiles[button->unkC + x] = tile;
                tile++;
            }
        }
    } else {
        if (IsPressed(button)) {
            picture = !(button->unk18 & 4);
        } else {
            picture = button->unk4;
        }
        tile = (data_ov020_0227d7c8[button->unk8].palette << 12) | (picture * 24 + button->unk14 / 64);
        for (y = 0; y < 4; y++) {
            for (x = 0; x < 6; x++) {
                MapRow *rows = (MapRow *)G2S_GetBG3ScrPtr();

                rows[button->unk10 + y].tiles[button->unkC + x] = tile;
                tile++;
            }
        }
    }
}
